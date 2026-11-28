"""shorts_thumb.py - YouTube thumbnail (1280x720) for a SHORT, built from its 9:16 cover.
YouTube shows Shorts as vertical tiles and centre-crops the thumbnail to 9:16 (the middle 405x720),
so the whole cover goes in that centre column; the sides are a blurred, darkened extension of it.
Dark covers with empty margins are zoomed in (up to 1.4x) so the headline reads bigger, never cutting content."""
import sys
import numpy as np
from PIL import Image, ImageFilter, ImageEnhance

def content_zoom(c, margin=40, cap=1.4):
    a = np.asarray(c.convert('L').filter(ImageFilter.GaussianBlur(3)))
    ys, xs = np.where(a > 70)
    if len(xs) == 0: return 1.0, 540, 960
    x0, x1, y0, y1 = xs.min() - margin, xs.max() + margin, ys.min() - margin, ys.max() + margin
    z = min(cap, 1080 / max(1, x1 - x0), 1920 / max(1, y1 - y0))
    if z < 1.05: return 1.0, 540, 960
    cx, cy = (x0 + x1) / 2, (y0 + y1) / 2
    hw, hh = 540 / z, 960 / z
    cx = min(max(cx, hw), 1080 - hw); cy = min(max(cy, hh), 1920 - hh)
    return z, cx, cy

def shorts_thumb(cover_path, out_path):
    c = Image.open(cover_path).convert('RGB').resize((1080, 1920), Image.LANCZOS)
    z, cx, cy = content_zoom(c)
    hw, hh = 540 / z, 960 / z
    col = c.crop((round(cx - hw), round(cy - hh), round(cx + hw), round(cy + hh))).resize((405, 720), Image.LANCZOS)
    W, H = 1280, 720
    bg = c.resize((W, round(1920 * W / 1080)), Image.LANCZOS)
    y = (bg.height - H) // 2
    bg = bg.crop((0, y, W, y + H)).filter(ImageFilter.GaussianBlur(28))
    bg = ImageEnhance.Brightness(bg).enhance(0.55)
    edge = Image.new('L', col.size, 0); edge.paste(255, (10, 0, col.width - 10, col.height))
    bg.paste(col, ((W - 405) // 2, 0), edge.filter(ImageFilter.GaussianBlur(6)))
    bg.save(out_path, quality=92)
    return z

if __name__ == '__main__':
    print(round(shorts_thumb(sys.argv[1], sys.argv[2]), 2))
