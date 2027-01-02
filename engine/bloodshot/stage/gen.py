# usage: python3 gen.py shots.json out.blood name
# shots.json: {"duration": 38.5, "shots": [[start_s, kind, spin, drone_tilt_rad], ...]}  (tilt optional; + = nose down)
# kinds: 0 wide both, 1 drone orbit, 2 plane orbit, 3 drone top, 4 plane low side, 5 drone motor close, 6 drone build, 7 plane build, 8 hangar wide
import json, sys, os
j = json.load(open(sys.argv[1])); sh = sorted(j['shots']); dur = j['duration']
def chain(fn, typ, vals):
    out = [f'priv fn {fn}(t: f32) -> {typ} {{']
    for i, s in enumerate(sh[:-1]):
        out.append(f'    if t < {sh[i+1][0]:.3f} {{ return {vals(i)} }}')
    out.append(f'    {vals(len(sh)-1)}\n}}'); return '\n'.join(out)
ends = [s[0] for s in sh[1:]] + [dur]
code = '\n'.join([
    chain('shot_kind', 'u32', lambda i: f'{int(sh[i][1])}u32'),
    chain('shot_start', 'f32', lambda i: f'{float(sh[i][0]):.3f}'),
    chain('shot_len', 'f32', lambda i: f'{max(0.5, ends[i]-sh[i][0]):.3f}'),
    chain('shot_spin', 'u32', lambda i: f'{int(sh[i][2])}u32'),
    chain('shot_tilt', 'f32', lambda i: f'{float(sh[i][3]) if len(sh[i]) > 3 else 0.0:.3f}')])
tpl = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'hangar_stage.tpl.blood')).read()
open(sys.argv[2], 'w').write(tpl.replace('@SHOTS@', code).replace('@DUR_MS@', str(int(dur*1000))).replace('@NAME@', sys.argv[3]))
print('ok', len(sh), 'shots', dur, 's')
