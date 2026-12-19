from pathlib import Path
from PIL import Image
p = Path(__file__).resolve().parent
im = Image.open(p / "icon-source.jpg").convert("RGBA").resize((176,176), Image.Resampling.LANCZOS)
out = Image.new("RGBA", (320,176), (0,0,0,0))
out.paste(im, (72,0))
out.save(p / "ICON0.PNG")
