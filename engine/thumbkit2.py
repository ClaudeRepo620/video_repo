#!/usr/bin/env python3
"""thumbkit2.py - AyetBilim thumbnail/cover v2 (PLAYBOOK §8, rewritten 2026-12-08).

Changes vs thumbkit.py: headline in the TOP third (TV half-test), 2 lines max, bigger type (small-size test),
optional red-strike word (wrong-assumption flip), a label chip on the main subject, a small brand mark top-centre,
and a native 16:9 layout for long-format videos (--long).

usage:
  python3 thumbkit2.py OUT "LINE ONE|LINE *TWO" SUBJECT.svg [--glow #hex] [--chip "TEXT"] [--long]
    | separates lines; *word = yellow (exactly one); ~word = struck through in red.
outputs: OUT_cover.jpg 1080x1920 + OUT_thumb.jpg 1280x720 (short: cover in the centre column; --long: native 16:9).
"""
import argparse, os, subprocess, tempfile, sys
import numpy as np
from PIL import Image, ImageDraw, ImageFilter, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
FONT = os.path.join(HERE, 'fonts', 'Poppins-ExtraBold.ttf')
YELLOW = (252, 184, 38); WHITE = (255, 255, 255); RED = (230, 57, 70); CYAN = (62, 224, 232)


def hexrgb(h):
    h = h.lstrip('#'); return tuple(int(h[i:i + 2], 16) for i in (0, 2, 4))


def tr_upper(s):
    return s.replace('i', 'İ').replace('ı', 'I').upper()


def background(W, H, cx, cy, r, glow, strength=0.6):
    yy, xx = np.mgrid[0:H, 0:W].astype(np.float32)
    t = yy / H
    base = np.stack([6 + 8 * t, 9 + 12 * t, 20 + 22 * t], -1)
    d = np.sqrt((xx - cx) ** 2 + (yy - cy) ** 2) / r
    g = np.clip(1 - d, 0, 1) ** 1.7 * strength
    img = base * (1 - g[..., None]) + np.array(glow, np.float32) * g[..., None]
    rng = np.random.default_rng(7)  # faint stars
    for _ in range(int(W * H / 9000)):
        x, y = rng.integers(0, W), rng.integers(0, H); v = rng.uniform(60, 170)
        img[y, x] = np.maximum(img[y, x], v)
    return Image.fromarray(np.clip(img, 0, 255).astype(np.uint8)).convert('RGBA')


def load_svg(path, w, h):
    tmp = tempfile.mktemp(suffix='.png')
    subprocess.run(['rsvg-convert', '-w', str(w * 2), '-o', tmp, path], check=True)
    im = Image.open(tmp).convert('RGBA'); os.remove(tmp)
    bb = im.getbbox(); im = im.crop(bb) if bb else im
    s = min(w / im.width, h / im.height)
    return im.resize((round(im.width * s), round(im.height * s)), Image.LANCZOS)


def paste_subject(img, sub, cx, cy, glow):
    x = round(cx - sub.width / 2); y = round(cy - sub.height / 2)
    a = sub.split()[3]
    halo = Image.new('RGBA', img.size, (0, 0, 0, 0))
    hl = Image.new('RGBA', sub.size, glow + (255,)); hl.putalpha(a.point(lambda v: int(v * 0.6)))
    halo.paste(hl, (x, y), hl)
    img.alpha_composite(halo.filter(ImageFilter.GaussianBlur(max(10, sub.width // 18))))
    img.alpha_composite(sub, (x, y))


def parse(line):
    out = []
    for w in line.split():
        if w.startswith('*'): out.append((tr_upper(w[1:]), 'y'))
        elif w.startswith('~'): out.append((tr_upper(w[1:]), 's'))
        else: out.append((tr_upper(w), 'w'))
    return out


def headline(img, text, cx, top, maxw, size, align='center', lh=1.02):
    lines = [parse(l) for l in text.split('|')]
    d = ImageDraw.Draw(img)
    def width(ws, f):
        sp = d.textlength(' ', font=f)
        return sum(d.textlength(w, font=f) for w, _ in ws) + sp * (len(ws) - 1)
    while True:
        f = ImageFont.truetype(FONT, size)
        if max(width(l, f) for l in lines) <= maxw or size <= 40: break
        size -= 2
    sp = d.textlength(' ', font=f)
    sh = Image.new('RGBA', img.size, (0, 0, 0, 0)); sd = ImageDraw.Draw(sh)
    fg = Image.new('RGBA', img.size, (0, 0, 0, 0)); fd = ImageDraw.Draw(fg)
    y = top
    for ws in lines:
        tw = width(ws, f); x = cx - tw / 2 if align == 'center' else cx
        for w, k in ws:
            ww = d.textlength(w, font=f)
            sd.text((x + size * .05, y + size * .08), w, font=f, fill=(0, 0, 0, 230))
            col = YELLOW if k == 'y' else ((200, 205, 215) if k == 's' else WHITE)
            fd.text((x, y), w, font=f, fill=col)
            if k == 's':
                yy = y + size * 0.62
                fd.line((x - 6, yy + 8, x + ww + 6, yy - 8), fill=RED, width=max(8, size // 9))
            x += ww + sp
        y += size * lh
    img.alpha_composite(sh.filter(ImageFilter.GaussianBlur(size * 0.07)))
    img.alpha_composite(fg)
    return y


def chip(img, text, cx, cy, size, fill=YELLOW, fg=(17, 17, 17), align='center'):
    f = ImageFont.truetype(FONT, size); d = ImageDraw.Draw(img)
    t = tr_upper(text); tw = d.textlength(t, font=f); px, py = size * .7, size * .38
    x0 = cx - tw / 2 - px if align == 'center' else cx
    box = (x0, cy - size / 2 - py, x0 + tw + 2 * px, cy + size / 2 + py)
    sh = Image.new('RGBA', img.size, (0, 0, 0, 0))
    ImageDraw.Draw(sh).rounded_rectangle((box[0] + 6, box[1] + 10, box[2] + 6, box[3] + 10), radius=size * .6, fill=(0, 0, 0, 170))
    img.alpha_composite(sh.filter(ImageFilter.GaussianBlur(10)))
    d = ImageDraw.Draw(img)
    d.rounded_rectangle(box, radius=size * .6, fill=fill)
    d.text((box[0] + px, cy - size * .62), t, font=f, fill=fg)


def mark(img, cx, cy, size):
    f = ImageFont.truetype(FONT, size); d = ImageDraw.Draw(img)
    t = 'AYET & BİLİM'; tw = d.textlength(t, font=f)
    d.text((cx - tw / 2, cy - size * .6), t, font=f, fill=(235, 238, 245, 230))
    d.line((cx - tw / 2, cy + size * .75, cx - tw / 2 + tw * .3, cy + size * .75), fill=YELLOW, width=max(3, size // 7))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('out'); ap.add_argument('headline'); ap.add_argument('subject')
    ap.add_argument('--glow', default='#1E4E8C'); ap.add_argument('--chip', default='')
    ap.add_argument('--long', action='store_true')
    ap.add_argument('--sub', type=int, default=820)
    a = ap.parse_args(); glow = hexrgb(a.glow)
    assert a.headline.count('*') == 1, 'exactly ONE *yellow word'
    if a.long:
        W, H = 1280, 720
        img = background(W, H, 930, 400, 520, glow, 0.55)
        sub = load_svg(a.subject, 600, 600)
        paste_subject(img, sub, 935, 390, glow)
        mark(img, 200, 52, 26)
        y = headline(img, a.headline, 64, 96, 640, 118, align='left')
        if a.chip: chip(img, a.chip, 64, y + 46, 34, align='left')
        img.convert('RGB').save(a.out + '_thumb.jpg', quality=93)
        # Instagram cover from the same design
        C = background(1080, 1920, 540, 1060, 700, glow, 0.6)
        sub = load_svg(a.subject, 900, 760); paste_subject(C, sub, 540, 1080, glow)
        mark(C, 540, 300, 34); headline(C, a.headline, 540, 380, 940, 150)
        if a.chip: chip(C, a.chip, 540, 1560, 48)
        C.convert('RGB').save(a.out + '_cover.jpg', quality=93)
    else:
        W, H = 1080, 1920
        img = background(W, H, 540, 1080, 720, glow, 0.62)
        sub = load_svg(a.subject, a.sub, a.sub)
        paste_subject(img, sub, 540, 1090, glow)
        mark(img, 540, 300, 34)
        headline(img, a.headline, 540, 370, 960, 150)
        if a.chip: chip(img, a.chip, 540, 1560, 52)
        img.convert('RGB').save(a.out + '_cover.jpg', quality=93)
        sys.path.insert(0, HERE)
        from shorts_thumb import shorts_thumb
        shorts_thumb(a.out + '_cover.jpg', a.out + '_thumb.jpg')
    print(a.out + '_cover.jpg', a.out + '_thumb.jpg')


if __name__ == '__main__':
    main()
