"""library.py - renders the reusable Kokpit 360 SHOT LIBRARY / REGION clips (EBABİL'in Dünya Turu, 2026-12-02).
  python3 library.py <clip> --still T out.png | --render A B      (frames -> ~/eng/kokpit_library/build/<clip>/frames)
  python3 library.py <clip> --encode                             (-> ~/eng/kokpit_library/<clip>.mp4, 1080x1920 CRF 16, no text)
Clips: L1 hero_chase_low · L3 behind_chase · L4 cockpit_pov · region_turkiye_arrival  (add the others the same way)."""
import sys, os, subprocess, json
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import kb

LIB = os.path.expanduser('~/eng/kokpit_library')
CLIPS = {
    'L1_hero_chase_low': 6.0, 'L3_behind_chase': 5.0, 'L4_cockpit_pov': 5.0, 'region_turkiye_arrival': 6.0, 'region_turkiye_low_chase': 5.0,
}


def base(dur, **skw):
    kb.setup(dur)
    FP, root = kb.finished_plane()
    kb.sky(skw.pop('preset', 'day'), duration=dur, **skw)
    kb.sky_only(FP); kb.prop_blur(FP)
    return FP, root


def build(name):
    dur = CLIPS[name]
    if name == 'L1_hero_chase_low':
        FP, r = base(dur, speed=35)
        kb.look([(0, dur, 'sky')]); kb.fly_motion(0, dur, bank=8, turb=0.5)
        kb.shot(0, (5.5, 7.5, -0.4), (4.3, 6.2, -0.1), (0, 0.3, 1.4), lens=22, shake=0.06)
    elif name == 'L3_behind_chase':
        FP, r = base(dur, speed=35)
        kb.look([(0, dur, 'sky')]); kb.fly_motion(0, dur, bank=10, turb=0.6)
        kb.shot(0, (1.8, -12, 2.6), (1.1, -9.8, 2.3), (0, 1, 1.4), lens=35, shake=0.1)
    elif name == 'L4_cockpit_pov':
        FP, r = base(dur, speed=40, n_clouds=30)
        HID = kb.each([FP['fuselage'], FP['canopy'], FP['frames'], FP['stringers'], FP['spar'], FP['ribs']])
        for o in HID:
            o['force_hidden'] = 1; o.hide_render = True
        cs = kb.cockpit_set()
        for o in cs:
            if o.parent is None: kb.parent(o, r)
        kb.look([(0, dur, 'sky')])
        kb.shot(0, (-0.27, 0.02, 1.95), (-0.25, 0.14, 1.93), (-0.12, 8, 1.55), lens=15, shake=0.012, dof=False)
        for o in HID: o.hide_render = True
    elif name == 'region_turkiye_arrival':
        FP, r = base(dur, speed=35, sea_z=-120.0, n_clouds=12)
        kb.region_turkiye(speed=35, duration=dur, sea_z=-120.0)
        kb.look([(0, dur, 'sky')]); kb.fly_motion(0, dur, bank=6, turb=0.4)
        kb.shot(0, (3, -24, 7), (2, -18, 5.5), (0, 60, -8), lens=26, shake=0.05)
    elif name == 'region_turkiye_low_chase':      # Cappadocia valley, fairy chimneys (2026-12-04, Ebabil #2)
        FP, r = base(dur, speed=38, sea_z=-200.0, n_clouds=14)
        kb.region_kapadokya(speed=38, duration=dur, ground_z=-24.0, n_chim=420, y0=-200, y1=1200)
        kb.look([(0, dur, 'sky')]); kb.fly_motion(0, dur, bank=9, turb=0.45)
        kb.shot(0, (-7.5, -9.5, 0.6), (-6.2, -7.6, 0.9), (0.5, 6, -2.2), lens=22, shake=0.06)
    return dur


if __name__ == '__main__':
    name = sys.argv[1]; P = os.path.join(LIB, 'build', name)
    if '--encode' in sys.argv:
        out = os.path.join(LIB, name + '.mp4')
        subprocess.run(['ffmpeg', '-v', 'error', '-y', '-framerate', '24', '-i', os.path.join(P, 'frames', 'f_%04d.png'),
                        '-vf', 'scale=1080:1920:flags=lanczos,unsharp=5:5:0.5:5:5:0.0', '-c:v', 'libx264', '-preset', 'slow',
                        '-crf', '16', '-pix_fmt', 'yuv420p', out], check=True); print(out); sys.exit()
    os.makedirs(P, exist_ok=True); build(name); kb.render_cli(P)
