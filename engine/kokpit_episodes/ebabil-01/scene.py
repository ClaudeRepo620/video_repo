"""Ebabil'in Dünya Turu #1 - İstanbul, poyraz yan rüzgarı. NEW renders only:
 N1 (0-13.2 s): A 0-5.2 low front 3/4 on the runway, crosswind (blue) from the right, nose weathervanes into the wind;
               B 5.2-13.2 top view x-ray: pivot at the main wheels, side area behind it (fin glows red), tail pushed.
 N2 (13.2-27.2 s, separate frame range): A aileron into wind (right aileron UP), B downwind rudder, ailerons relax.
python3 scene.py n1|n2 --render a b | --still t out.png ; python3 scene.py hero --hero"""
import sys, os, math
sys.path.insert(0, os.path.expanduser('~/eng/kokpit_blender')); import kb
P = os.path.dirname(os.path.abspath(__file__)); which = sys.argv[1]
DUR = {'n1': 13.2, 'n2': 14.0, 'hero': 2.0}[which]
kb.setup(DUR)
FP, root = kb.finished_plane()
kb.sky('day', speed=0.0, duration=DUR, n_clouds=12)
CS = kb.control_surfaces()
for k in ('ail_R', 'ail_L', 'rudder'): kb.parent(CS[k], root)
kb.sky_only(FP); kb.sky_only([CS[k] for k in CS]); kb.prop_blur(FP)
WIND = lambda t0, t1, n=7: kb.flow_lines([[(14, 3 + j * 1.4 - 4, 0.6 + (j % 3) * 0.7), (0, -1 + j * 1.4 - 4, 0.6 + (j % 3) * 0.7 + 0.2),
                                           (-14, -5 + j * 1.4 - 4, 0.6 + (j % 3) * 0.7)] for j in range(n)], t0, t1, 'glow_blue', n_dash=5, r=0.075, speed=4)

def yaw(t0, t1, deg, back_at=None):
    kb._key(root, 'rotation_euler', t0, (0, 0, 0)); kb._key(root, 'rotation_euler', t1, (0, 0, math.radians(-deg)))
    if back_at is not None:
        kb._key(root, 'rotation_euler', back_at - 0.04, (0, 0, math.radians(-deg)), 'CONSTANT'); kb._key(root, 'rotation_euler', back_at, (0, 0, 0), 'CONSTANT')

if which == 'n1':
    kb.runway(speed=7.0, duration=DUR)
    kb.look([(0, DUR, 'sky')])
    WIND(0, DUR)
    # A: nose turns into the wind
    yaw(1.4, 5.0, 11, back_at=5.2); kb._key(root, 'rotation_euler', 5.2, (0, 0, 0), 'CONSTANT')
    kb.shot(0, (6.2, 8.4, 1.15), (5.3, 7.1, 1.35), (0, 0.2, 1.35), lens=24, shake=0.03)
    # B: top view, x-ray skin, pivot ring, fin red, push arrow
    kb._key(root, 'rotation_euler', 7.4, (0, 0, 0)); kb._key(root, 'rotation_euler', 12.6, (0, 0, math.radians(-12)))
    kb.xray([FP['fuselage'], FP['wing'], FP['canopy']], 5.25, 5.7)
    kb.glow(FP['tail'][2:] + [CS['rudder_mesh']] + FP['tail'][:2], 9.6, color='red', k=8, dur=3.4)
    bpy = kb.bpy
    bpy.ops.mesh.primitive_torus_add(major_radius=1.5, minor_radius=0.05, location=(0, 0.15, 0.06)); ring = bpy.context.object
    ring.name = 'mil_halka'; ring.data.materials.append(kb.M('glow_teal')); kb.show(ring, 6.6); kb.scale_in([ring], 6.6, 7.0)
    pin = kb.curve_obj('mil_eksen', [(0, 0.15, 0.0), (0, 0.15, 3.2)], 0.04, 'glow_teal'); kb.show(pin, 6.6)
    arr = kb.arrow('itme', (4.2, -3.9, 2.0), (1.0, -3.9, 2.0), 'glow_red', r=0.08); kb.show(arr, 9.4)
    arc = kb.curve_obj('donus', [(2.2 * math.sin(math.radians(a)), 0.15 + 2.2 * math.cos(math.radians(a)), 2.4) for a in range(-25, 30, 5)], 0.05, 'glow_orange')
    kb.show(arc, 11.3)
    c = kb.shot(5.2, (9.5, -9.5, 8.5), (8.0, -8.0, 7.4), (0, -1.4, 1.1), lens=26, fstop=8)
    kb.label('Dönme noktası', (0, 0.15, 0.2), (2.4, -2.3, 0.6), c, 6.9, DUR, size=0.3)
    kb.label('Yan yüzey', (0, -4.0, 2.2), (1.0, 0.9, 1.0), c, 9.6, DUR, size=0.3)
elif which == 'n2':
    kb.runway(speed=12.0, duration=DUR, accel=1.2)
    kb.look([(0, DUR, 'sky')])
    WIND(0, DUR)
    kb.hinge(CS['ail_R'], 'X', 0.5, 1.1, -22); kb.hinge(CS['ail_L'], 'X', 0.5, 1.1, 14)
    kb.glow([CS['ail_R_mesh']], 0.9, color='teal', k=10, dur=5)
    kb.hinge(CS['rudder'], 'Z', 7.4, 7.9, -22); kb.glow([CS['rudder_mesh']], 7.7, color='teal', k=10, dur=3)
    kb.hinge(CS['ail_R'], 'X', 10.7, 12.6, 15); kb.hinge(CS['ail_L'], 'X', 10.7, 12.6, -10)
    dn = kb.arrow('bastir', (3.9, -0.4, 3.6), (3.9, -0.4, 1.9), 'glow_orange', r=0.07); kb.show(dn, 3.0); kb.hide(dn, 7.0)
    c1 = kb.shot(0, (-4.0, -12.5, 5.6), (-3.0, -10.4, 4.7), (1.6, -0.8, 1.6), lens=24, shake=0.025)
    kb.label('Kanatçık yukarı', (3.75, -0.9, 1.7), (-1.0, -0.6, 1.3), c1, 1.4, 7.0, size=0.3)
    c2 = kb.shot(7.0, (5.2, -13.0, 1.2), (3.8, -10.8, 1.5), (0.9, -1.8, 1.7), lens=26, shake=0.025)
    kb.label('Ters pedal', (0, -4.6, 2.3), (0.9, 0.3, 0.9), c2, 7.9, 10.6, size=0.3)
    kb.label('Lövye azalır', (3.75, -0.9, 1.7), (-1.7, -0.6, 1.0), c2, 11.0, DUR, size=0.3)
if '--hero' in sys.argv:
    hot = kb.mat('kirmizi_sicak', (0.9, 0.02, 0.01), rough=0.35, emit=(1.0, 0.03, 0.0), emit_k=1.6)
    for o in FP['tail'][2:] + [CS['rudder_mesh']]: o.data.materials[0] = hot
    parts = kb.each([FP[k] for k in ('wing', 'fuselage', 'tail', 'canopy', 'engine', 'gear', 'tescil')]) + [CS['rudder_mesh'], CS['ail_R_mesh'], CS['ail_L_mesh']] + [o for o in kb.bpy.data.objects if o.name in ('spinner', 'pala_0', 'pala_1')]
    for o in parts: o.pop('force_hidden', None)
    kb.hero_render(parts, os.path.join(P, 'review/hero.png'), direction=(1.1, 0.9, 0.55), lens=50); sys.exit()
P2 = os.path.join(P, which); os.makedirs(P2, exist_ok=True)
kb.render_cli(P2)
