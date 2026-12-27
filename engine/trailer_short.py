#!/usr/bin/env python3
"""trailer_short.py - Ayet ve Bilim "fragman" Short: the best ~40 s of a 16:9 long video, reframed to 9:16.

Layout (1080x1920): blurred, darkened copy of the clip fills the frame; the clip itself (cropped to drop the long
video's own small subtitles) sits in the middle (y 560-1220); top block = brand mark + series chip + 2-line headline;
big word-chunk captions in y 1330-1630 (one yellow word each); last END_S seconds = end card
"TAM HİKAYE KANALDA" + long title + "İlgili videoya dokun", while the long video's own audio keeps going quietly.

usage:
  python3 trailer_short.py --src long.mp4 --start 0 --end 36.7 --tr window.json --tr-offset 0 \
      --headline "SUÇLU|*KİM?" --chip "MESNEVİ'DEN HİKAYELER" --long-title "Fakir ve İnek | Suçlu Kim?" --out renders/x.mp4
  window.json = [{"s":sec,"e":sec,"t":"cümle"}, ...] (times relative to --tr-offset in the source).
  --cut "a-b" (repeatable) removes a span (source seconds) inside [start,end], e.g. a dull sentence.
"""
import argparse, json, os, subprocess, tempfile, re
from PIL import Image, ImageDraw, ImageFilter, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
FONT = os.path.join(HERE, 'fonts', 'Poppins-ExtraBold.ttf')
W, H = 1080, 1920
YEL, WHITE, INK, GOLD, NAVY = (255, 212, 59), (255, 255, 255), (16, 19, 24), (245, 197, 66), (10, 22, 40)
END_S = 3.6


def up(s): return s.replace('i', 'İ').replace('ı', 'I').upper()


def font(sz): return ImageFont.truetype(FONT, sz)


def text_c(d, y, s, f, fill, stroke=0, sc=INK):
    w = d.textlength(s, font=f); d.text(((W - w) / 2, y), s, font=f, fill=fill, stroke_width=stroke, stroke_fill=sc)


def headline_line(d, y, line, f):
    parts = line.split(' '); ws = [d.textlength(up(p.lstrip('*')) + ' ', font=f) for p in parts]; x = (W - sum(ws) + d.textlength(' ', font=f)) / 2
    for p, w in zip(parts, ws):
        col = YEL if p.startswith('*') else WHITE; d.text((x, y), up(p.lstrip('*')), font=f, fill=col, stroke_width=10, stroke_fill=INK); x += w


def top_png(path, headline, chip):
    im = Image.new('RGBA', (W, H), (0, 0, 0, 0)); d = ImageDraw.Draw(im)
    g = Image.new('RGBA', (W, 640), (0, 0, 0, 0)); gd = ImageDraw.Draw(g)
    for y in range(640): gd.line([(0, y), (W, y)], fill=(0, 0, 0, int(170 * (1 - y / 640))))
    im.alpha_composite(g)
    text_c(d, 70, 'AYET & BİLİM', font(32), GOLD)
    f = font(30); cw = d.textlength(up(chip), font=f) + 56
    d.rounded_rectangle([(W - cw) / 2, 130, (W + cw) / 2, 184], 27, fill=YEL); text_c(d, 136, up(chip), f, INK)
    lines = headline.split('|'); f = font(118 if len(lines) > 1 else 132)
    for i, ln in enumerate(lines): headline_line(d, 225 + i * 135, ln, f)
    im.save(path)


def end_png(path, long_title):
    im = Image.new('RGBA', (W, H), (8, 14, 26, 205)); d = ImageDraw.Draw(im)
    text_c(d, 560, 'TAM HİKAYE', font(120), WHITE, 10)
    text_c(d, 700, 'KANALDA', font(150), YEL, 12)
    words = long_title.split(); rows, cur = [], ''
    for w_ in words:
        t = (cur + ' ' + w_).strip()
        if d.textlength(t, font=font(54)) > 900: rows.append(cur); cur = w_
        else: cur = t
    rows.append(cur)
    for i, r in enumerate(rows[:3]): text_c(d, 930 + i * 72, r, font(54), WHITE)
    y = 960 + len(rows[:3]) * 72 + 40; f = font(46); s = 'İlgili videoya dokun'; tw = d.textlength(s, font=f); bw = tw + 150
    d.rounded_rectangle([(W - bw) / 2, y, (W + bw) / 2, y + 96], 48, fill=(229, 72, 77))
    x0 = (W - bw) / 2 + 44; d.polygon([(x0, y + 28), (x0, y + 68), (x0 + 34, y + 48)], fill=WHITE); d.text((x0 + 56, y + 18), s, font=f, fill=WHITE)
    text_c(d, y + 150, '@AyetveBilim-c6k', font(38), GOLD)
    im.save(path)


def ass_time(t): t = max(0, t); return f'{int(t // 3600)}:{int(t % 3600 // 60):02d}:{t % 60:05.2f}'


def captions(path, segs, keep, offset):
    """keep = list of (src_a, src_b) kept spans in order; segs times are source-relative (offset added)."""
    def map_t(t):  # source time -> output time
        acc = 0
        for a, b in keep:
            if a <= t <= b: return acc + (t - a)
            acc += b - a
        return None
    ev = []
    for s in segs:
        a, b = s['s'] + offset, s['e'] + offset
        txt = re.sub(r'\s+', ' ', s['t']).strip().rstrip('.…')
        ws = txt.split(' ')
        if not ws: continue
        n = len(ws); chunks, i = [], 0
        while i < n: k = 2 if n - i == 4 else min(3, n - i); chunks.append(ws[i:i + k]); i += k
        tot = sum(len(''.join(c)) for c in chunks) or 1; t = a
        for c in chunks:
            dt = (b - a) * len(''.join(c)) / tot; ta, tb = map_t(t), map_t(t + dt); t += dt
            if ta is None or tb is None: continue
            j = max(range(len(c)), key=lambda q: len(re.sub(r'\W', '', c[q])))
            words = [('{\\c&H3BD4FF&}' + up(w) + '{\\c&HFFFFFF&}') if q == j else up(w) for q, w in enumerate(c)]
            ev.append((ta, tb, ' '.join(words)))
    hdr = ("[Script Info]\nScriptType: v4.00+\nPlayResX: 1080\nPlayResY: 1920\n\n[V4+ Styles]\n"
           "Format: Name, Fontname, Fontsize, PrimaryColour, SecondaryColour, OutlineColour, BackColour, Bold, Italic, Underline, StrikeOut, ScaleX, ScaleY, Spacing, Angle, BorderStyle, Outline, Shadow, Alignment, MarginL, MarginR, MarginV, Encoding\n"
           "Style: C,Poppins ExtraBold,96,&H00FFFFFF,&H00FFFFFF,&H00181310,&H64000000,0,0,0,0,100,100,0,0,1,9,3,2,60,60,370,1\n\n"
           "[Events]\nFormat: Layer, Start, End, Style, Name, MarginL, MarginR, MarginV, Effect, Text\n")
    with open(path, 'w') as f:
        f.write(hdr)
        for a, b, t in ev: f.write(f'Dialogue: 0,{ass_time(a)},{ass_time(b)},C,,0,0,0,,{t}\n')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--src', required=True); ap.add_argument('--start', type=float, required=True); ap.add_argument('--end', type=float, required=True)
    ap.add_argument('--tr', required=True); ap.add_argument('--tr-offset', type=float, default=0.0)
    ap.add_argument('--headline', required=True); ap.add_argument('--chip', required=True); ap.add_argument('--long-title', required=True)
    ap.add_argument('--crop', default='1440:880:240:0', help='w:h:x:y of the source region to show (drops burnt-in subtitles)')
    ap.add_argument('--cut', action='append', default=[]); ap.add_argument('--out', required=True)
    a = ap.parse_args()
    keep, cur = [], a.start
    for c in sorted(tuple(map(float, x.split('-'))) for x in a.cut):
        if c[0] > cur: keep.append((cur, c[0]))
        cur = max(cur, c[1])
    keep.append((cur, a.end))
    clip = sum(b - x for x, b in keep); total = clip + END_S
    tmp = tempfile.mkdtemp(); top, endc, ass = f'{tmp}/top.png', f'{tmp}/end.png', f'{tmp}/c.ass'
    top_png(top, a.headline, a.chip); end_png(endc, a.long_title)
    captions(ass, json.load(open(a.tr)), keep, a.tr_offset)
    # video+audio: concat kept spans, then the END_S tail continues from the source (quiet) under the end card
    spans = keep + [(a.end, a.end + END_S)]
    fc, ins = [], []
    for i, (x, b) in enumerate(spans):
        fc.append(f'[0:v]trim={x}:{b},setpts=PTS-STARTPTS[v{i}];[0:a]atrim={x}:{b},asetpts=PTS-STARTPTS[a{i}]'); ins.append(f'[v{i}][a{i}]')
    fc.append(f"{''.join(ins)}concat=n={len(spans)}:v=1:a=1[cv][ca]")
    cw, ch, cx, cy = a.crop.split(':')
    fc.append(f'[cv]split[b0][f0];[b0]scale=1080:1920:force_original_aspect_ratio=increase,crop=1080:1920,boxblur=28:2,eq=brightness=-0.18[bg];'
              f'[f0]crop={cw}:{ch}:{cx}:{cy},scale=1080:-2[fg];[bg][fg]overlay=0:560[m0];'
              f"[m0]subtitles='{ass}':fontsdir='{os.path.dirname(FONT)}'[m1];"
              f"[m1][1:v]overlay=0:0:enable='lt(t,{clip:.2f})'[m2];"
              f"[m2][2:v]overlay=0:0:enable='gte(t,{clip:.2f})'[vout]")
    fc.append(f"[ca]volume='if(lt(t,{clip:.2f}),1,0.22)':eval=frame,afade=t=out:st={total - 0.6:.2f}:d=0.6[aout]")
    cmd = ['ffmpeg', '-v', 'error', '-y', '-i', a.src, '-loop', '1', '-i', top, '-loop', '1', '-i', endc, '-filter_complex', ';'.join(fc),
           '-map', '[vout]', '-map', '[aout]', '-t', f'{total:.2f}', '-r', '30', '-c:v', 'libx264', '-crf', '23', '-preset', 'veryfast',
           '-pix_fmt', 'yuv420p', '-c:a', 'aac', '-b:a', '160k', '-movflags', '+faststart', a.out]
    subprocess.run(cmd, check=True)
    print(f'{a.out}: clip {clip:.2f} s + end card {END_S} s = {total:.2f} s')


if __name__ == '__main__':
    main()
