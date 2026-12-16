import glob
import numpy as np
from PIL import Image, ImageDraw, ImageFont, ImageFilter
W, H, N = 1280, 384, 384
def font(names, size):
    for n in names:
        g = glob.glob(f'/usr/share/fonts/**/{n}', recursive=True)
        if g: return ImageFont.truetype(g[0], size)
    raise SystemExit('font not found')
f1 = font(['InterDisplay-SemiBold.otf', 'Inter-SemiBold.otf'], 73)
f2 = font(['Inter-Regular.otf'], 25)
def mask(a, b):
    m = Image.new('L', (W, H)); d = ImageDraw.Draw(m)
    d.text((69, 198), 'Vo Hoang Anh', font=f1, fill=a, anchor='ls')
    d.text((71, 243), 'QA/Testing · AI & RAG @ HUFLIT', font=f2, fill=b, anchor='ls')
    return m
sh = mask(190, 190).filter(ImageFilter.GaussianBlur(9))
m1, m2 = mask(255, 0), mask(0, 255)
out = []
for a in np.fromfile('/tmp/raw', np.uint8).reshape(N, H, W, 3):
    im = Image.fromarray(a)
    im.paste((2, 4, 9), mask=sh)
    im.paste((246, 249, 252), mask=m1)
    im.paste((176, 196, 206), mask=m2)
    out.append(im)
out[0].save('banner.webp', save_all=True, append_images=out[1:], duration=[42, 42, 41] * 128, loop=0, quality=72, method=4)
