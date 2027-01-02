#!/usr/bin/env python3
"""usage: python3 gen.py shots.json out.blood name
shots.json: {"shots": [[seconds, prop, move, "#rrggbb"], ...]}  consecutive 3D shots, one film.
props: 0 mosquito · 1 planet · 2 mountains · 3 water drop · 4 rock · 5 glowing orb on a pedestal
moves: 0 slow orbit · 1 push-in · 2 low side slide · 3 high tilt-down · 4 crane rise
Prints the start time of each shot inside the film (use it as the footage offset in src/shots.js)."""
import json, os, sys

j = json.load(open(sys.argv[1]))
sh = j['shots']
starts, t = [], 0.0
for s in sh:
    starts.append(round(t, 3)); t += float(s[0])
dur = t

def rgb(h):
    h = h.lstrip('#'); c = [int(h[i:i + 2], 16) / 255 for i in (0, 2, 4)]
    return [x ** 2.2 for x in c]  # sRGB -> linear albedo

def chain(fn, typ, val):
    out = [f'priv fn {fn}(t: f32) -> {typ} {{']
    for i in range(len(sh) - 1):
        out.append(f'    if t < {starts[i + 1]:.3f} {{ return {val(i)} }}')
    out.append(f'    {val(len(sh) - 1)}\n}}')
    return '\n'.join(out)

code = '\n'.join([
    chain('shot_kind', 'u32', lambda i: f'{int(sh[i][1])}u32'),
    chain('shot_move', 'u32', lambda i: f'{int(sh[i][2])}u32'),
    chain('shot_start', 'f32', lambda i: f'{starts[i]:.3f}'),
    chain('shot_len', 'f32', lambda i: f'{max(0.5, float(sh[i][0])):.3f}'),
    chain('shot_r', 'f32', lambda i: f'{rgb(sh[i][3])[0]:.4f}'),
    chain('shot_g', 'f32', lambda i: f'{rgb(sh[i][3])[1]:.4f}'),
    chain('shot_b', 'f32', lambda i: f'{rgb(sh[i][3])[2]:.4f}'),
])
tpl = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'ayet_stage.tpl.blood')).read()
open(sys.argv[2], 'w').write(tpl.replace('@SHOTS@', code).replace('@DUR_MS@', str(int(round(dur * 1000)))).replace('@NAME@', sys.argv[3]))
print(json.dumps({'film': sys.argv[3], 'duration': round(dur, 3), 'offsets': starts}))
