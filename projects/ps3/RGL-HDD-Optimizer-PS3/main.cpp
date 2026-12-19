// SPDX-License-Identifier: MIT
// RGL HDD Optimizer PS3 - experimental APM control.
// ATA transport based on public PS3 Health and Linux ps3disk documentation.
#include <ppu-lv2.h>
#include <sys/file.h>
#include <sys/process.h>
#include <sysutil/sysutil.h>
#include <sysutil/msg.h>
#include <rsx/rsx.h>
#include <sysutil/video.h>
#include <malloc.h>
#include <unistd.h>
#include <cstdio>
#include <cstring>
#include <cstdint>
#include <cstddef>
#include <chrono>
SYS_PROCESS_PARAM(1001, 0x100000);
using Clock=std::chrono::steady_clock;
static constexpr const char* logpath="/dev_hdd0/game/RGLHD0001/USRDIR/optimizer.log";
static constexpr const char* pending="/dev_hdd0/game/RGLHD0001/USRDIR/pending.lock";
static constexpr const char* original="/dev_hdd0/game/RGLHD0001/USRDIR/original.bin";
static constexpr u64 disk=0x0101000000000007ULL;
struct __attribute__((packed)) Ata {
 uint16_t features,count,low,mid,high; uint8_t device,command;
 uint32_t ext,proto,direction,size,pad;
};
static_assert(sizeof(Ata)==32);
alignas(128) static uint8_t data[512];
static bool running=true;
static gcmContextData* ctx=nullptr;
static void* io=nullptr;
static void* pixels=nullptr;
static bool display_ready=false;
static void quit(u64 event,u64,void*) { if(event==SYSUTIL_EXIT_GAME) running=false; }
static unsigned dialog_gen=0, dialog_active=0;
static int dialog_answer=-1;
static void answer(msgButton button,void* arg){
 if(dialog_active && reinterpret_cast<uintptr_t>(arg)==dialog_active)dialog_answer=int(button);
}
static bool put(const char* path,const void* bytes,size_t size,int flags) {
 s32 fd=-1; u64 count=0;
 if(sysLv2FsOpen(path,SYS_O_WRONLY|SYS_O_CREAT|flags,&fd,0666,nullptr,0)) return false;
 bool ok=sysLv2FsWrite(fd,bytes,size,&count)==0 && count==size && sysLv2FsFsync(fd)==0;
 return sysLv2FsClose(fd)==0 && ok;
}
static bool log(const char* s){return put(logpath,s,strlen(s),SYS_O_APPEND);}
static bool read_exact(const char* path,void* dst,size_t n) {
 s32 fd=-1; u64 got=0; sysFSStat st={};
 if(sysLv2FsOpen(path,SYS_O_RDONLY,&fd,0,nullptr,0)) return false;
 bool ok=!sysLv2FsFStat(fd,&st) && st.st_size==n && !sysLv2FsRead(fd,dst,n,&got) && got==n;
 return sysLv2FsClose(fd)==0 && ok;
}
static bool lock(const char* stage) {return put(pending,stage,strlen(stage),SYS_O_EXCL);}
static bool unlock(){return sysLv2FsUnlink(pending)==0;}
static bool show_screen() {
 io=memalign(1<<20,1<<20);
 if(!io || rsxInit(&ctx,64*1024,1<<20,io)) return false;
 videoState state={}; videoResolution res={}; videoConfiguration cfg={};
 if(videoGetState(0,0,&state)||videoGetResolution(state.displayMode.resolution,&res))return false;
 if(!res.width||!res.height||res.width>1920||res.height>1080)return false;
 cfg.resolution=state.displayMode.resolution;
 cfg.format=VIDEO_BUFFER_FORMAT_XRGB; cfg.pitch=(res.width*4u+63u)&~63u;
 if(videoConfigure(0,&cfg,nullptr,1))return false;
 gcmSetFlipMode(GCM_FLIP_VSYNC);
 pixels=rsxMemalign(64,cfg.pitch*res.height);
 if(!pixels)return false;
 volatile u32* p=static_cast<volatile u32*>(pixels);
 for(unsigned i=0;i<cfg.pitch/4*res.height;i++)p[i]=0xff18273a;
 __sync_synchronize();
 u32 off=0;
 if(rsxAddressToOffset(pixels,&off)||gcmSetDisplayBuffer(0,off,cfg.pitch,res.width,res.height))return false;
 gcmResetFlipStatus();
 if(gcmSetFlip(ctx,0))return false;
 rsxFlushBuffer(ctx);
 auto end=Clock::now()+std::chrono::seconds(3);
 while(gcmGetFlipStatus()!=0){if(Clock::now()>=end||!running)return false;sysUtilCheckCallback();usleep(1000);}
 return true;
}
static int dialog(const char* text,bool yn=false) {
 if(!display_ready||!running)return -1;
 dialog_answer=-1;dialog_active=++dialog_gen;
 auto type=msgType(MSG_DIALOG_NORMAL|(yn?(MSG_DIALOG_BTN_TYPE_YESNO|MSG_DIALOG_DEFAULT_CURSOR_NO):MSG_DIALOG_BTN_TYPE_OK));
 if(msgDialogOpen2(type,text,answer,reinterpret_cast<void*>(uintptr_t(dialog_active)),nullptr)){dialog_active=0;return -1;}
 auto end=Clock::now()+std::chrono::seconds(180);
 while(dialog_answer==-1 && running && Clock::now()<end){sysUtilCheckCallback();usleep(16000);}
 const int result=running?dialog_answer:-1;dialog_active=0;
 msgDialogAbort(); for(int i=0;i<10&&running;i++){sysUtilCheckCallback();usleep(16000);}
 return result;
}
static s32 open_disk(u32* h){lv2syscall4(600,disk,0,(u64)h,0);return_to_user_prog(s32);}
static s32 close_disk(u32 h){lv2syscall1(601,h);return_to_user_prog(s32);}
static s32 command(u32 h,Ata& a,u64& status){
 memset(data,0,sizeof data); status=0;
 lv2syscall7(616,h,2,(u64)&a,sizeof a,(u64)data,a.size,(u64)&status);
 return_to_user_prog(s32);
}
static uint16_t word(unsigned n){return uint16_t(data[2*n])|uint16_t(data[2*n+1])<<8;}
static bool checksum(bool identify){
 unsigned sum=0; for(auto c:data)sum+=c;
 return (sum&255)==0 && (!identify||data[510]==0xa5);
}
static void model(char (&out)[41]) {
 for(int i=0;i<20;i++){uint16_t w=word(27+i);out[2*i]=char(w>>8);out[2*i+1]=char(w);}
 out[40]=0; for(int i=39;i>=0&&out[i]==' ';i--)out[i]=0;
}
static uint64_t identity(){
 uint64_t h=14695981039346656037ULL;
 for(unsigned i=20;i<40;i++){h^=data[i];h*=1099511628211ULL;}
 for(unsigned i=54;i<94;i++){h^=data[i];h*=1099511628211ULL;}
 return h;
}
struct Info {unsigned level;uint64_t id;char name[41];};
static bool identify(u32 h,Info& out){
 Ata a={};a.count=1;a.command=0xec;a.proto=1;a.direction=1;a.size=512;u64 status;
 s32 rc=command(h,a,status);
 if(rc||!checksum(true))return false;
 if((word(83)&0xc000)!=0x4000||!(word(83)&8)||!(word(86)&8)||word(217)<=1||word(217)>=0xffff)return false;
 out.level=word(91)&255;out.id=identity();model(out.name);
 for(const char* c=out.name;*c;c++)if(*c<32||*c>126)return false;
 return out.name[0]&&out.level>=1&&out.level<=254;
}
static bool smart(u32 h,char* out,size_t len) {
 Ata a={};a.features=0xd0;a.count=1;a.mid=0x4f;a.high=0xc2;a.command=0xb0;a.proto=1;a.direction=1;a.size=512;u64 status;
 if(command(h,a,status)||!checksum(false))return false;
 uint64_t hours=0,loads=0,crc=0,bad=0,pending_count=0,unc=0,temp=0; unsigned seen=0;
 for(unsigned i=0;i<30;i++){
  const auto* p=data+2+i*12; uint64_t v=0; for(unsigned j=0;j<6;j++)v|=uint64_t(p[5+j])<<(8*j);
  switch(p[0]){case 9:hours=v;seen|=1;break;case 193:loads=v;seen|=2;break;case 199:crc=v;seen|=4;break;case 5:bad=v;seen|=8;break;case 197:pending_count=v;seen|=16;break;case 198:unc=v;seen|=32;break;case 194:temp=v&255;seen|=64;break;}
 }
 if(seen!=127)return false;
 snprintf(out,len,"Hours=%llu LCC=%llu CRC=%llu 05=%llu C5=%llu C6=%llu Temp=%llu C\n",(unsigned long long)hours,(unsigned long long)loads,(unsigned long long)crc,(unsigned long long)bad,(unsigned long long)pending_count,(unsigned long long)unc,(unsigned long long)temp);
 return log(out);
}
struct Saved {uint64_t id;uint32_t level;uint32_t magic;};
static int work(){
 if(!log("BEGIN RGL HDD Optimizer 0.1.0\n"))return 1;
 sysFSStat st={};
 if(sysLv2FsStat(pending,&st)==0){dialog("Previous ATA operation is unresolved. No ATA calls will be issued. See pending.lock and optimizer.log.");return 1;}
 if(dialog("RGL HDD Optimizer - EXPERIMENTAL\nRead internal HDD IDENTIFY and SMART?\nNo data sectors are written. Raw ATA access can freeze a PS3.\nYES = read; NO = exit.",true)!=MSG_DIALOG_BTN_YES)return 0;
 if(!lock("probe pending\n")){dialog("Cannot create durable journal. No ATA operation.");return 1;}
 u32 h=0;
 if(open_disk(&h)){log("OPEN refused; locked\n");dialog("Drive access refused. No change.");return 1;}
 Info before={}; char report[256]={};
 if(!log("PROBE IDENTIFY begin\n")||!identify(h,before)||!log("PROBE SMART begin\n")||!smart(h,report,sizeof report)){
  close_disk(h);log("PROBE invalid or unsupported; locked\n");dialog("Unsupported or invalid HDD data. No change.");return 1;
 }
 char line[512];snprintf(line,sizeof line,"%s\nAPM=%u\n%s",before.name,before.level,report);
 if(!log(line)||close_disk(h)||!unlock())return 1;
 Saved saved={};bool exists=sysLv2FsStat(original,&st)==0;
 if(exists&&(!read_exact(original,&saved,sizeof saved)||saved.magic!=0x52474c31||saved.id!=before.id||saved.level<1||saved.level>254)){
  dialog("Saved original profile belongs to another HDD or is invalid. No change.");return 1;
 }
 unsigned target=254;
 if(before.level==254){
  if(!exists||saved.level==254){dialog(line);return 0;}
  target=saved.level;
 }
 char prompt[700];snprintf(prompt,sizeof prompt,"%s\n%s APM %u -> %u?\nExperimental SET FEATURES. No automatic retry.\nBackup important data first. NO = read-only exit.",line,target==254?"Optimize":"Restore saved",before.level,target);
 if(dialog(prompt,true)!=MSG_DIALOG_BTN_YES)return 0;
 if(dialog("Confirm one ATA SET FEATURES operation?\nA system freeze is possible.\nYES = apply once; NO = exit.",true)!=MSG_DIALOG_BTN_YES)return 0;
 if(!exists){saved={before.id,before.level,0x52474c31};if(!put(original,&saved,sizeof saved,SYS_O_EXCL)){dialog("Cannot save original profile. No change.");return 1;}}
 if(!lock("SET FEATURES pending; do not retry\n"))return 1;
 if(open_disk(&h)){log("APPLY open refused; locked\n");return 1;}
 Info check={};
 if(!identify(h,check)||check.id!=before.id||check.level!=before.level){close_disk(h);log("Preflight changed; locked\n");return 1;}
 snprintf(line,sizeof line,"SET FEATURES attempt %u -> %u\n",before.level,target);
 if(!log(line)){close_disk(h);return 1;}
 Ata a={};a.features=0x05;a.count=uint16_t(target);a.command=0xef;a.proto=0;a.direction=1;a.size=0;u64 status=0;
 s32 rc=command(h,a,status);
 snprintf(line,sizeof line,"SET FEATURES rc=0x%08x status=0x%llx\n",unsigned(rc),(unsigned long long)status);log(line);
 Info after={};bool verified=rc==0 && identify(h,after) && after.id==before.id && after.level==target;
 s32 closed=close_disk(h);
 if(!verified||closed){log("UNVERIFIED; locked; do not retry\n");dialog("APM not verified. Further ATA operations blocked. See optimizer.log.");return 1;}
 snprintf(line,sizeof line,"VERIFIED APM=%u\n",after.level);
 if(!log(line)||!unlock())return 1;
 snprintf(prompt,sizeof prompt,"APM verified: %u -> %u.\nChanges may reset on reboot. Re-read SMART after normal use.\nRestart app to restore saved profile if still 254.",before.level,after.level);
 dialog(prompt);return 0;
}
int main(){
 if(sysUtilRegisterCallback(SYSUTIL_EVENT_SLOT0,quit,nullptr))return 1;
 if(!log("START display initialization\n")){sysUtilUnregisterCallback(SYSUTIL_EVENT_SLOT0);return 1;}
 display_ready=show_screen();
 int result=display_ready?work():1;
 log(display_ready?"EXIT\n":"DISPLAY FAILED: no ATA commands\n");
 sysUtilUnregisterCallback(SYSUTIL_EVENT_SLOT0);
 return result;
}

