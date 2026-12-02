"""2D overlays for Ebabil'in Dünya Turu #1 + edl.json (cut list). Run: python3 overlays.py"""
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
t = pill(up("EBABİL · DÜNYA TURU #1"), NAVY, size=34, pad=26); save(t, 'tag', 40, 60, 2.6, 52.3)
save(pill(up('PİLOTLUK'), TEAL, size=30, pad=24), 'track', 40, 130, 8.85, 44.8)
center(pill(up('YAN RÜZGAR'), RED, size=52, icon='⚠'), 450, 0.25, 5.2, 'warn')
center(pill(up('İSTANBUL · POYRAZ (KD)'), (255, 255, 255, 240), color=(10, 16, 28, 255), size=46), 450, 9.0, 16.2, 'place')
center(pill(up('ÇÖZÜLDÜ'), GREEN, size=56, icon='✓'), 450, 44.95, 46.85, 'solved')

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
route(1, 'Dünya turu', 'İlk durak: İstanbul', 'route1', 6.3, 7.9)
route(2, 'Sıradaki durak', 'Kapadokya', 'route2', 49.6, 52.25)

# quiz
W, H = 900, 300; im = Image.new('RGBA', (W, H), (0, 0, 0, 0)); d = ImageDraw.Draw(im)
d.rounded_rectangle((0, 0, W - 1, H - 1), 40, fill=NAVY)
d.text((W // 2, 70), up('İlk hamle?'), font=f(62), fill=YEL, anchor='mm')
for k, (txt, x0) in enumerate((('A · PEDAL', 40), ('B · LÖVYE', 470))):
    d.rounded_rectangle((x0, 140, x0 + 390, 260), 30, fill=(255, 255, 255, 235)); d.text((x0 + 195, 202), txt, font=f(52), fill=(10, 16, 28, 255), anchor='mm')
center(im, 470, 25.05, 27.8, 'quiz')

# checklist (pilot track): 4 states, back-to-back without fades in between
steps = ['Lövye rüzgara', 'Ters pedal', 'Yavaşça bırak']
spans = [(27.9, 30.35), (30.35, 37.4), (37.4, 40.75), (40.75, 44.8)]
for st, (t0, t1) in enumerate(spans):
    W, H = 600, 330; im = Image.new('RGBA', (W, H), (0, 0, 0, 0)); d = ImageDraw.Draw(im)
    d.rounded_rectangle((0, 0, W - 1, H - 1), 34, fill=NAVY, outline=(43, 179, 192, 200), width=3)
    d.text((32, 48), up('Kalkış · yan rüzgar'), font=f(34), fill=(127, 227, 236, 255), anchor='lm')
    for k, s in enumerate(steps):
        y = 120 + k * 72; on = (k + 1 == st); done = k + 1 < st
        if on: d.rounded_rectangle((16, y - 32, W - 16, y + 32), 22, fill=(252, 184, 38, 255))
        col = (10, 16, 28, 255) if on else (WHITE if done or st == 0 else DIM)
        d.text((40, y), f'{k + 1}', font=f(44), fill=col, anchor='lm'); d.text((100, y), up(s), font=f(40), fill=col, anchor='lm')
        if done: d.text((W - 40, y), '✓', font=f(40, DJ), fill=(60, 220, 120, 255), anchor='rm')
    save(im, f'check{st}', 40, 380, t0, t1, fi=1 if st == 0 else 0, fo=1 if st == 3 else 0)

# silent like chip (~65 %)
W, H = 300, 96; im = Image.new('RGBA', (W, H), (0, 0, 0, 0)); d = ImageDraw.Draw(im)
d.rounded_rectangle((0, 0, W - 1, H - 1), 48, fill=(255, 255, 255, 240))
d.rounded_rectangle((34, 42, 58, 76), 5, fill=(220, 40, 40, 255)); d.rounded_rectangle((60, 40, 98, 76), 9, fill=(220, 40, 40, 255))
d.polygon([(62, 42), (74, 16), (84, 18), (82, 42)], fill=(220, 40, 40, 255))
d.text((118, 50), up('Beğen'), font=f(44), fill=(10, 16, 28, 255), anchor='lm')
center(im, 262, 35.3, 36.6, 'like')

# lesson card
W, H = 940, 330; im = Image.new('RGBA', (W, H), (0, 0, 0, 0)); d = ImageDraw.Draw(im)
d.rounded_rectangle((0, 0, W - 1, H - 1), 44, fill=NAVY, outline=(252, 184, 38, 255), width=6)
d.text((W // 2, 92), up('Ders:'), font=f(66), fill=YEL, anchor='mm')
d.text((W // 2, 182), up('Yan rüzgar kalkışı'), font=f(68), fill=WHITE, anchor='mm')
d.text((W // 2, 262), up('Kanat rüzgara, burun piste'), font=f(38), fill=(127, 227, 236, 255), anchor='mm')
center(im, 540, 46.85, 49.35, 'ders')

L = '~/eng/kokpit_library/'
def S(src, a, b, at, dur, z=(1, 1.06), c=(0.5, 0.5, 0.5, 0.5)): return dict(src=src, **{'from': a}, to=b, at=at, dur=dur, z=list(z), c=list(c))
N1 = os.path.join(P, 'shots/n1.mp4'); N2 = os.path.join(P, 'shots/n2.mp4')
cuts = [0, 2.6, 5.25, 8.85, 11.55, 14.4, 16.25, 18.8, 21.35, 25.05, 27.8, 30.35, 33.1, 37.4, 40.75, 44.8, 46.85, 49.3, 51.9, 54.595]
spec = [(N1, 0, 2.6, (1, 1.07)), (N1, 2.6, 5.2, (1.18, 1.28), (0.6, 0.5, 0.64, 0.52)), (L + 'L1_hero_chase_low.mp4', 0, 3.6, (1, 1.1)),
        (L + 'region_turkiye_arrival.mp4', 0, 2.7, (1, 1.08)), (L + 'region_turkiye_arrival.mp4', 2.7, 6.0, (1.15, 1.26), (0.5, 0.45, 0.5, 0.4)),
        (N1, 5.2, 7.05, (1, 1.06)), (N1, 7.05, 8.85, (1.05, 1.12)), (N1, 8.85, 10.6, (1.25, 1.3), (0.45, 0.42, 0.45, 0.45)),
        (N1, 10.6, 13.2, (1.2, 1.04)), (L + 'L4_cockpit_pov.mp4', 0, 2.75, (1, 1.1)), (L + 'L4_cockpit_pov.mp4', 2.75, 5.0, (1.2, 1.28), (0.5, 0.62, 0.5, 0.62)),
        (N2, 0, 2.75, (1, 1.06)), (N2, 2.75, 7.0, (1.22, 1.3), (0.62, 0.45, 0.64, 0.45)), (N2, 7.0, 10.35, (1, 1.08)),
        (N2, 10.35, 14.0, (1.2, 1.28), (0.55, 0.42, 0.55, 0.42)), (L + 'L3_behind_chase.mp4', 0, 2.05, (1, 1.07)),
        (L + 'L3_behind_chase.mp4', 2.05, 4.55, (1.15, 1.2)), (L + 'L1_hero_chase_low.mp4', 0.6, 3.2, (1.12, 1.05)),
        (L + 'L1_hero_chase_low.mp4', 3.2, 5.95, (1.0, 1.06))]
segs = [S(s[0], s[1], s[2], cuts[k], round(cuts[k + 1] - cuts[k], 3), s[3], s[4] if len(s) > 4 else (0.5, 0.5, 0.5, 0.5)) for k, s in enumerate(spec)]
json.dump(dict(segments=segs, overlays=OV), open(os.path.join(P, 'edl.json'), 'w'), indent=1, ensure_ascii=False)
print(len(segs), 'segments', len(OV), 'overlays', 'distinct shots:', len({s['src'] for s in segs}))
