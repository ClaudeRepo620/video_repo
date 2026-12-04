"""2D overlays for Ebabil'in Dünya Turu #2 + edl.json (cut list). Run: python3 overlays.py"""
import json, os
from PIL import Image, ImageDraw, ImageFont
P = os.path.dirname(os.path.abspath(__file__)); O = os.path.join(P, 'ov'); os.makedirs(O, exist_ok=True)
FP = os.path.expanduser('~/eng/fonts/Poppins-ExtraBold.ttf'); DJ = '/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf'
def f(s, p=FP): return ImageFont.truetype(p, s)
NAVY = (7, 12, 20, 225); YEL = (252, 184, 38, 255); WHITE = (255, 255, 255, 255); RED = (226, 40, 30, 245)
GREEN = (30, 170, 90, 245); TEAL = (43, 179, 192, 240); DIM = (255, 255, 255, 110)
def up(s): return s.replace('i', 'İ').replace('ı', 'I').upper()
OV = []
def save(img, name, x, y, t0, t1, **kw):
    img.save(os.path.join(O, name + '.png')); OV.append(dict(png=f'ov/{name}.png', x=x, y=y, t0=t0, t1=t1, **kw))
def pill(text, fill, color=WHITE, size=46, pad=34, icon=None):
    ft = f(size); w = int(ft.getlength(text)) + 2 * pad + (size + 12 if icon else 0); h = int(size * 1.75)
    im = Image.new('RGBA', (w, h), (0, 0, 0, 0)); d = ImageDraw.Draw(im); d.rounded_rectangle((0, 0, w - 1, h - 1), h // 2, fill=fill)
    x = pad
    if icon: d.text((x, h // 2), icon, font=f(size, DJ), fill=color, anchor='lm'); x += size + 12
    d.text((x, h // 2 + 2), text, font=ft, fill=color, anchor='lm'); return im
def center(im, y, t0, t1, name, **kw): save(im, name, (1080 - im.width) // 2, y, t0, t1, **kw)

# brand tag + track chip
t = pill(up("EBABİL · DÜNYA TURU #2"), NAVY, size=34, pad=26); save(t, 'tag', 40, 60, 2.6, 54.0)
save(pill(up('MÜHENDİSLİK'), TEAL, size=30, pad=24), 'track', 40, 130, 6.4, 46.0)
center(pill(up('SICAK + YÜKSEK'), RED, size=52, icon='⚠'), 450, 0.25, 3.4, 'warn')
center(pill(up('KAYSERİ · 1.000+ M · 31°C'), (255, 255, 255, 240), color=(10, 16, 28, 255), size=44), 450, 6.5, 12.85, 'place')
center(pill(up('SERİN SABAH · YOĞUN HAVA'), TEAL, size=44), 450, 41.8, 45.95, 'morning')
center(pill(up('ÇÖZÜLDÜ'), GREEN, size=56, icon='✓'), 450, 46.2, 48.6, 'solved')

def route(cur, title, sub, name, t0, t1):
    W, H = 900, 330; im = Image.new('RGBA', (W, H), (0, 0, 0, 0)); d = ImageDraw.Draw(im)
    d.rounded_rectangle((0, 0, W - 1, H - 1), 40, fill=NAVY, outline=(43, 179, 192, 200), width=4)
    d.text((50, 62), up(title), font=f(54), fill=WHITE, anchor='lm')
    d.text((W - 50, 62), f'{cur}/13', font=f(64), fill=YEL, anchor='rm')
    xs = [70 + k * (W - 140) / 12 for k in range(13)]; ys = [200 - 50 * __import__('math').sin(3.1416 * k / 12) for k in range(13)]
    d.line(list(zip(xs, ys)), fill=(255, 255, 255, 90), width=5)
    for k, (x, y) in enumerate(zip(xs, ys)):
        r = 16 if k + 1 == cur else 9
        d.ellipse((x - r, y - r, x + r, y + r), fill=YEL if k + 1 == cur else ((255, 255, 255, 200) if k + 1 < cur else (255, 255, 255, 90)))
    x, y = xs[cur - 1], ys[cur - 1]; d.text((max(150, min(W - 150, x)), 285), up(sub), font=f(40), fill=YEL, anchor='mm')
    center(im, 560, t0, t1, name)
route(2, 'Dünya turu', 'Kapadokya', 'route1', 3.9, 6.25)
route(3, 'Sıradaki durak', 'Erzurum', 'route2', 53.1, 56.2)

# density-altitude card (felt altitude)
W, H = 900, 330; im = Image.new('RGBA', (W, H), (0, 0, 0, 0)); d = ImageDraw.Draw(im)
d.rounded_rectangle((0, 0, W - 1, H - 1), 40, fill=NAVY, outline=(43, 179, 192, 200), width=4)
d.text((50, 80), up('Pist'), font=f(50), fill=WHITE, anchor='lm'); d.text((W - 50, 80), '1.000+ M', font=f(58), fill=WHITE, anchor='rm')
d.line((50, 160, W - 50, 160), fill=(255, 255, 255, 70), width=3)
d.text((50, 245), up('Uçağa göre'), font=f(50), fill=(127, 227, 236, 255), anchor='lm'); d.text((W - 50, 245), '≈ 2.000 M', font=f(66), fill=YEL, anchor='rm')
center(im, 470, 18.45, 21.5, 'yogunluk')

# quiz
W, H = 900, 300; im = Image.new('RGBA', (W, H), (0, 0, 0, 0)); d = ImageDraw.Draw(im)
d.rounded_rectangle((0, 0, W - 1, H - 1), 40, fill=NAVY)
d.text((W // 2, 70), up('Çözüm?'), font=f(62), fill=YEL, anchor='mm')
for k, (txt, x0) in enumerate((('A · ÇOK YAKIT', 40), ('B · AZ YAKIT', 470))):
    d.rounded_rectangle((x0, 140, x0 + 390, 260), 30, fill=(255, 255, 255, 235)); d.text((x0 + 195, 202), txt, font=f(44), fill=(10, 16, 28, 255), anchor='mm')
center(im, 470, 29.55, 32.45, 'quiz')

# silent like chip (~65 %)
W, H = 300, 96; im = Image.new('RGBA', (W, H), (0, 0, 0, 0)); d = ImageDraw.Draw(im)
d.rounded_rectangle((0, 0, W - 1, H - 1), 48, fill=(255, 255, 255, 240))
d.rounded_rectangle((34, 42, 58, 76), 5, fill=(220, 40, 40, 255)); d.rounded_rectangle((60, 40, 98, 76), 9, fill=(220, 40, 40, 255))
d.polygon([(62, 42), (74, 16), (84, 18), (82, 42)], fill=(220, 40, 40, 255))
d.text((118, 50), up('Beğen'), font=f(44), fill=(10, 16, 28, 255), anchor='lm')
center(im, 262, 36.6, 37.8, 'like')

# lesson card
W, H = 940, 330; im = Image.new('RGBA', (W, H), (0, 0, 0, 0)); d = ImageDraw.Draw(im)
d.rounded_rectangle((0, 0, W - 1, H - 1), 44, fill=NAVY, outline=(252, 184, 38, 255), width=6)
d.text((W // 2, 92), up('Ders:'), font=f(66), fill=YEL, anchor='mm')
d.text((W // 2, 182), up('Yoğunluk irtifası'), font=f(70), fill=WHITE, anchor='mm')
d.text((W // 2, 262), up('Sıcak + yüksek = uzun koşu'), font=f(38), fill=(127, 227, 236, 255), anchor='mm')
center(im, 540, 48.75, 50.95, 'ders')

L = '~/eng/kokpit_library/'
def S(src, a, b, at, dur, z=(1, 1.06), c=(0.5, 0.5, 0.5, 0.5)): return dict(src=src, **{'from': a}, to=b, at=at, dur=dur, z=list(z), c=list(c))
N1 = os.path.join(P, 'shots/n1.mp4'); N2 = os.path.join(P, 'shots/n2.mp4'); RG = L + 'region_turkiye_low_chase.mp4'
cuts = [0, 3.45, 6.3, 10.4, 12.9, 16.0, 18.25, 21.6, 23.6, 27.0, 29.4, 32.5, 34.85, 38.45, 41.6, 46.0, 48.65, 50.85, 53.0, 56.42]
spec = [(N1, 0, 3.45, (1, 1.08)), (RG, 0, 2.85, (1, 1.08)), (N1, 1.0, 5.45, (1.22, 1.3), (0.55, 0.55, 0.6, 0.55)),
        (RG, 2.85, 5.0, (1.18, 1.26), (0.45, 0.4, 0.5, 0.42)), (N1, 5.5, 8.6, (1, 1.07)), (N1, 8.6, 10.4, (1.2, 1.3), (0.6, 0.45, 0.62, 0.45)),
        (L + 'L4_cockpit_pov.mp4', 0, 3.35, (1, 1.08)), (N1, 10.4, 12.4, (1, 1.06)), (N1, 12.4, 15.0, (1.15, 1.25), (0.5, 0.42, 0.5, 0.42)),
        (N1, 6.0, 8.4, (1.25, 1.2), (0.35, 0.4, 0.4, 0.4)), (L + 'L4_cockpit_pov.mp4', 1.7, 5.0, (1.18, 1.26), (0.5, 0.62, 0.5, 0.62)),
        (N2, 0, 2.35, (1, 1.06)), (N2, 2.35, 5.95, (1.12, 1.22), (0.5, 0.48, 0.52, 0.5)), (N2, 5.95, 9.0, (1.05, 1.0)),
        (N2, 9.0, 12.2, (1, 1.08)), (N2, 12.2, 15.0, (1.08, 1.15), (0.5, 0.45, 0.5, 0.4)), (L + 'L3_behind_chase.mp4', 0, 2.2, (1, 1.07)),
        (L + 'L3_behind_chase.mp4', 2.2, 4.4, (1.15, 1.2)), (L + 'L1_hero_chase_low.mp4', 0.6, 4.0, (1.08, 1.0))]
assert len(spec) == len(cuts) - 1
segs = [S(s[0], s[1], s[2], cuts[k], round(cuts[k + 1] - cuts[k], 3), s[3], s[4] if len(s) > 4 else (0.5, 0.5, 0.5, 0.5)) for k, s in enumerate(spec)]
json.dump(dict(segments=segs, overlays=OV), open(os.path.join(P, 'edl.json'), 'w'), indent=1, ensure_ascii=False)
print(len(segs), 'segments', len(OV), 'overlays', 'distinct shots:', len({s['src'] for s in segs}))
