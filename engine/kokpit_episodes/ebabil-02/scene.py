"""Ebabil'in Dünya Turu #2 - Kayseri/Kapadokya, sıcak + yüksek (yoğunluk irtifası). NEW renders only:
 N1 (0-15 s): A 0-5.5 low front 3/4 on a hot dry runway, red heat wisps, slow roll, fairy chimneys far off;
               B 5.5-15 x-ray: few (sparse) blue air dashes into the cowling + over the wing, engine glows dull red.
 N2 (0-15 s): A 0-9 engine x-ray close-up: fuel (yellow) thick -> thin after leaning, air (blue) steady, engine turns teal;
               B 9-15 cool morning: dense blue airflow over the wing, runway accelerates, Ebabil lifts off.
python3 scene.py n1|n2 --render a b | --still t out.png ; python3 scene.py hero --hero"""
import sys, os, math
sys.path.insert(0, os.path.expanduser('~/eng/kokpit_blender')); import kb
P = os.path.dirname(os.path.abspath(__file__)); which = sys.argv[1]
DUR = {'n1': 15.0, 'n2': 15.0, 'hero': 2.0}[which]
kb.setup(DUR)
FP, root = kb.finished_plane()
kb.sky('day', speed=0.0, duration=DUR, n_clouds=10, sea_z=-60.0)
kb.sky_only(FP); kb.prop_blur(FP)
bpy = kb.bpy
ENG = [o for o in kb.each(FP['engine']) + list(FP['engine'].children)]
NOSE_IN = (0, 3.3, 1.05 + 1.2)   # in front of the spinner (world, root z 1.2 offset handled below)


def air_into_nose(t0, t1, n, dashes, color='glow_blue', r=0.06, speed=2.5):
    paths = []
    for j in range(n):
        a = 2 * math.pi * j / n; ox, oz = 0.75 * math.cos(a), 0.55 * math.sin(a)
        paths.append([(ox * 1.6, 9.0, 1.1 + oz * 1.6), (ox, 4.2, 1.1 + oz), (ox * 0.25, 3.0, 1.05 + oz * 0.25), (0, 2.1, 1.08)])
    return kb.flow_lines(paths, t0, t1, color, n_dash=dashes, r=r, speed=speed)


def air_over_wing(t0, t1, xs, dashes, color='glow_blue', r=0.05, speed=3.0):
    paths = []
    for x in xs:
        for s in (1, -1):
            zt = 1.72 + 0.026 * abs(x)
            paths.append([(s * x, 5.5, zt), (s * x, 1.4, zt + 0.12), (s * x, 0.4, zt + 0.32), (s * x, -1.2, zt + 0.18), (s * x, -5.0, zt - 0.1)])
    return kb.flow_lines(paths, t0, t1, color, n_dash=dashes, r=r, speed=speed)


if which == 'n1':
    kb.runway(speed=4.0, duration=DUR, accel=0.9, grass=kb.DRY_GRASS)
    kb.region_kapadokya(speed=0.0, duration=DUR, ground_z=0.0, clear_x=60.0, n_chim=120, y0=-1500, y1=1500)
    # heat wisps rising off the runway ahead (A only)
    wis = []
    for j in range(9):
        x = -9 + j * 2.2; y = -14 - (j % 3) * 6
        wis.append([(x + 0.3 * math.sin(k * 1.3 + j), y, 0.05 + k * 0.28) for k in range(9)])
    kb.flow_lines(wis, 0, 5.6, 'glow_red', n_dash=3, r=0.06, speed=0.8)
    kb.look([(0, DUR, 'sky')])
    kb.shot(0, (6.0, 9.0, 1.0), (5.0, 7.4, 1.3), (0, 0.4, 1.4), lens=24, shake=0.03)
    # B: x-ray + sparse air
    kb.xray([FP['fuselage'], FP['wing'], FP['canopy']], 5.55, 6.0)
    air_into_nose(5.5, DUR, 5, 1, r=0.07, speed=2.2)
    air_over_wing(5.5, DUR, (1.8, 3.6), 2, r=0.06, speed=2.6)
    kb.glow(ENG, 9.2, color='red', k=3.0, dur=5.5)
    c1 = kb.shot(5.5, (5.6, 7.6, 2.6), (4.6, 6.2, 2.3), (0, 1.6, 1.15), lens=28, fstop=6)
    kb.label('Seyrek hava', (0, 3.4, 1.1), (0.55, -0.5, 0.85), c1, 6.6, 10.4, size=0.22)
    c2 = kb.shot(10.4, (7.5, -6.5, 5.2), (6.2, -5.2, 4.4), (1.2, 0.8, 1.2), lens=26, fstop=8)
    kb.label('Az güç', (0, 1.9, 1.3), (-0.6, 0.6, 1.0), c2, 11.0, DUR, size=0.26)
elif which == 'n2':
    kb.runway(speed=2.0, duration=DUR, accel=0.0, grass=kb.DRY_GRASS)
    rw = [o for o in bpy.data.objects if o.name == 'pist_kok'][0]
    # runway: slow roll during A, strong acceleration in B (re-key location)
    rw.animation_data_clear()
    for j in range(0, 61):
        t = DUR * j / 60
        d = 2.0 * t if t < 9 else 18 + 2.0 * (t - 9) + 0.5 * 4.2 * (t - 9) ** 2
        kb._key(rw, 'location', t, (0, -d, 0), 'LINEAR')
    kb.region_kapadokya(speed=0.0, duration=DUR, ground_z=0.0, clear_x=60.0, n_chim=120, y0=-1500, y1=1500)
    kb.look([(0, DUR, 'sky')])
    kb.xray([FP['fuselage'], FP['canopy']], 0.0, 0.05, back=8.95)
    # fuel line firewall -> engine: thick (rich) then thin (lean) ; air steady
    fuel = [(0.12, 0.9, 0.95), (0.12, 1.35, 0.9), (0.2, 1.65, 1.0), (0.26, 1.85, 1.1)]
    kb.flow_lines([fuel, [(x - 0.08, y, z) for x, y, z in fuel]], 0, 3.2, 'glow_yellow', n_dash=7, r=0.07, speed=0.7)
    kb.flow_lines([fuel], 3.2, 9.0, 'glow_yellow', n_dash=3, r=0.04, speed=0.7)
    air_into_nose(0, 9.0, 6, 2, r=0.055, speed=2.2)
    kb.glow(ENG, 1.0, color='red', k=7.0, dur=1.8)
    kb.glow(ENG, 5.2, color='teal', k=7.0, dur=3.2)
    c1 = kb.shot(0, (4.3, 4.6, 2.3), (3.7, 3.9, 2.05), (0.0, 1.7, 1.0), lens=30, fstop=6)
    kb.label('Fazla yakıt', (0.2, 1.6, 1.05), (0.0, 0.0, 0.75), c1, 0.6, 3.2, size=0.16)
    kb.label('Doğru oran', (0.2, 1.6, 1.05), (0.0, 0.0, 0.75), c1, 4.2, 9.0, size=0.16)
    # B: cool morning, dense air, lift-off
    fl = air_over_wing(9.0, DUR, (1.2, 2.2, 3.2, 4.2), 5, r=0.05, speed=3.4) + air_into_nose(9.0, DUR, 8, 3, r=0.05, speed=3.0)
    for o in fl: kb.parent(o, root)
    kb._key(root, 'location', 12.6, (0, 0, 1.2)); kb._key(root, 'location', DUR, (0, 0, 4.6))
    kb._key(root, 'rotation_euler', 11.8, (0, 0, 0)); kb._key(root, 'rotation_euler', 13.0, (math.radians(7), 0, 0))
    kb.shot(9.0, (-8.5, -7.0, 1.6), (-7.4, -4.8, 2.6), (0.8, 0.8, 1.4), lens=24, shake=0.04, target_to=(0.8, 1.4, 3.4))
if '--hero' in sys.argv:
    hot = kb.mat('kirmizi_sicak', (0.9, 0.12, 0.01), rough=0.35, emit=(1.0, 0.25, 0.0), emit_k=2.2)
    for o in ENG:
        if o.type == 'MESH': o.data.materials[0] = hot
    parts = kb.each([FP[k] for k in ('wing', 'fuselage', 'tail', 'canopy', 'gear', 'tescil')]) + ENG + [o for o in bpy.data.objects if o.name in ('spinner', 'pala_0', 'pala_1')]
    kb.xray([FP['fuselage'], FP['canopy']], 0.0, 0.05)
    for o in parts: o.pop('force_hidden', None)
    kb.hero_render(parts, os.path.join(P, 'review/hero.png'), direction=(1.1, 0.9, 0.55), lens=50); sys.exit()
P2 = os.path.join(P, which); os.makedirs(P2, exist_ok=True)
kb.render_cli(P2)
