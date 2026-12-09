// GülŞifa · Taşı Tanı #1 · Pembe kuvars neden pembe?  (flat 2D, GülŞifa palette)
import { ctx, C, W, H, clamp, lerp, seg, eo, eio, eob, rnd, bigText, circle, ell, rr, fillAll } from './core/lib.js';
import { L, Le, Wd, T } from './core/timing.js';
import * as K from './core/kit.js';

const TAU = Math.PI * 2;
const P = {
  bg: '#FBF7F3', bg2: '#F3E4E9', rose: '#9B2C4F', roseD: '#6E1D37', ink: '#2B1D22', muted: '#6E5B62',
  pink: '#F3B9C6', pinkD: '#D98EA2', pinkL: '#FFE3EA', clear: '#E4EEF2', clearD: '#C3D6DD', clearL: '#FFFFFF',
  yellow: '#FFD43B', sun: '#FFC93C', blue: '#5B8FD0', blueD: '#3E6FAE', blueL: '#8DB4E6', land: '#7FB77E',
  e1: '#D9B48C', e2: '#BF946B', e3: '#9C7350', e4: '#7A573C', metal: '#4A4F5C', metalL: '#6C7384', glass: '#D6ECF5',
  am: ['#8A5BB3', '#D7BDEE', '#4E2B72'], ci: ['#E7AE45', '#FFE7A6', '#A86F15'], ti: ['#B9772F', '#F0C27A', '#5E3410'],
  he: ['#53575D', '#D9DCE1', '#1E2023'], on: ['#1E1E21', '#7B7B82', '#000000'],
};
const mix = (a, b, t) => { const p = (h) => [1, 3, 5].map((i) => parseInt(h.slice(i, i + 2), 16)); const A = p(a), B = p(b);
  return '#' + A.map((v, i) => Math.round(v + (B[i] - v) * clamp(t)).toString(16).padStart(2, '0')).join(''); };
function poly(pts, fill) { ctx.beginPath(); pts.forEach(([x, y], i) => (i ? ctx.lineTo(x, y) : ctx.moveTo(x, y))); ctx.closePath(); ctx.fillStyle = fill; ctx.fill(); }
function txt(s, x, y, size, fill = P.ink, align = 'center') { ctx.font = `900 ${size}px Inter`; ctx.textAlign = align; ctx.textBaseline = 'middle'; ctx.fillStyle = fill; ctx.fillText(s, x, y); }

// ── brand pieces ─────────────────────────────────────────────────────────
function spiral(cx, cy, step, n, w, color) {
  ctx.beginPath(); let x = cx - step / 2, r = step / 2, dir = 1; ctx.moveTo(x, cy);
  for (let i = 0; i < n; i++) { const c = x + dir * r; ctx.arc(c, cy, r, dir > 0 ? Math.PI : 0, dir > 0 ? 0 : Math.PI, false); x = c + dir * r; dir *= -1; r += step / 2; }
  ctx.strokeStyle = color; ctx.lineWidth = w; ctx.lineCap = 'round'; ctx.stroke();
}
function logo(x, y, s, bgc = P.rose, fg = P.bg) {   // chosen logo: botanical rose in a ring
  ctx.save(); ctx.translate(x, y); ctx.scale(s, s);
  circle(0, 0, 540, bgc);
  ctx.beginPath(); ctx.arc(0, 0, 454, 0, TAU); ctx.strokeStyle = fg; ctx.lineWidth = 12; ctx.stroke();
  spiral(0, -108, 48.6, 6, 22, fg);
  ctx.beginPath(); ctx.moveTo(0, 32); ctx.lineTo(0, 389); ctx.strokeStyle = fg; ctx.lineWidth = 21; ctx.lineCap = 'round'; ctx.stroke();
  for (const [yy, d] of [[259, -1], [335, 1]]) { ctx.beginPath(); ctx.moveTo(0, yy); ctx.quadraticCurveTo(d * 64.8, yy - 97.2, d * 183.6, yy - 75.6);
    ctx.quadraticCurveTo(d * 151.2, yy + 21.6, 0, yy); ctx.fillStyle = fg; ctx.fill(); }
  ctx.restore();
}
function mark() {   // distinctive asset: small logo + wordmark, top centre, every shot
  logo(420, 118, 0.07); txt('GÜLŞİFA', 472, 120, 44, P.rose, 'left');
}
function series(a = 1) { if (a <= 0) return; ctx.save(); ctx.globalAlpha = a; K.pill('TAŞI TANI #1', 540, 215, 40, P.ink, P.bg, 1); ctx.restore(); }
function bg(c = P.bg) { fillAll(c); }

// ── stones ───────────────────────────────────────────────────────────────
function bead(x, y, r, base, light, dark) {
  circle(x, y, r, base);
  ctx.save(); ctx.beginPath(); ctx.arc(x, y, r, 0, TAU); ctx.clip();
  ctx.globalAlpha = 0.55; ell(x + r * 0.2, y + r * 0.75, r * 1.05, r * 0.62, dark); ctx.globalAlpha = 1;
  ell(x - r * 0.36, y - r * 0.38, r * 0.3, r * 0.19, light, -0.6);
  ctx.restore();
}
const PINK = [P.pink, P.pinkL, P.pinkD], CLEAR = [P.clear, P.clearL, P.clearD];
function stoneCol(t) { return [mix(P.clear, P.pink, t), mix(P.clearL, P.pinkL, t), mix(P.clearD, P.pinkD, t)]; }
function crystal(x, y, s, c, rot = 0) {   // hexagonal quartz point, flat facets
  const [base, light, dark] = c;
  ctx.save(); ctx.translate(x, y); ctx.rotate(rot); ctx.scale(s, s);
  poly([[-70, 150], [70, 150], [70, -60], [0, -170], [-70, -60]], base);
  poly([[-70, 150], [-130, 120], [-130, -40], [-70, -60]], dark);
  poly([[70, 150], [130, 120], [130, -40], [70, -60]], mix(base, dark, 0.5));
  poly([[-130, -40], [-70, -60], [0, -170], [-60, -140]], light);
  poly([[70, -60], [130, -40], [60, -140], [0, -170]], mix(base, light, 0.5));
  ctx.globalAlpha = 0.5; poly([[-40, 120], [-25, 120], [-25, -40], [-40, -30]], light); ctx.globalAlpha = 1;
  ctx.restore();
}
function sparkle(x, y, s, a) { if (a <= 0) return; ctx.save(); ctx.translate(x, y); ctx.scale(s, s); ctx.globalAlpha = a;
  poly([[0, -40], [9, -9], [40, 0], [9, 9], [0, 40], [-9, 9], [-40, 0], [-9, -9]], P.bg); ctx.restore(); }
function bracelet(x, y, R, n, col, r = 30, spin = 0) {
  ctx.save(); ctx.globalAlpha *= 0.5; ctx.beginPath(); ctx.arc(x, y, R, 0, TAU); ctx.strokeStyle = P.muted; ctx.lineWidth = 4; ctx.stroke(); ctx.restore();
  for (let i = 0; i < n; i++) { const a = spin + i / n * TAU; const c = typeof col === 'function' ? col(i) : col; bead(x + Math.cos(a) * R, y + Math.sin(a) * R, r, ...c); }
}

// ── props ────────────────────────────────────────────────────────────────
function microscope(x, y, s) {
  ctx.save(); ctx.translate(x, y); ctx.scale(s, s);
  rr(-190, 250, 380, 70, 30); ctx.fillStyle = P.metal; ctx.fill();
  ctx.lineCap = 'round'; ctx.strokeStyle = P.metal; ctx.lineWidth = 70; ctx.beginPath(); ctx.moveTo(90, 260); ctx.quadraticCurveTo(170, 40, 40, -160); ctx.stroke();
  rr(-150, 60, 260, 36, 10); ctx.fillStyle = P.metalL; ctx.fill();
  ctx.save(); ctx.translate(-10, -120); ctx.rotate(-0.35); rr(-48, -210, 96, 300, 20); ctx.fillStyle = P.metalL; ctx.fill();
  rr(-62, -250, 124, 60, 14); ctx.fillStyle = P.metal; ctx.fill(); rr(-30, 80, 60, 70, 10); ctx.fillStyle = P.metal; ctx.fill(); ctx.restore();
  ctx.restore();
}
function lensView(x, y, R, t, fibers, hair) {
  ctx.save(); ctx.beginPath(); ctx.arc(x, y, R, 0, TAU); ctx.clip();
  fillAll(P.pinkL);
  if (hair > 0) { ctx.save(); ctx.globalAlpha = hair; ctx.translate(x, y); ctx.rotate(-0.5); rr(-R * 1.4, -95, R * 2.8, 190, 95); ctx.fillStyle = '#5A4030'; ctx.fill();
    rr(-R * 1.4, -95, R * 2.8, 40, 20); ctx.fillStyle = '#7A5A44'; ctx.fill(); ctx.restore(); }
  for (let i = 0; i < 46; i++) { const k = clamp(fibers * 46 - i); if (k <= 0) continue;
    const a = 0.35 + (rnd(i) - 0.5) * 0.12, cx = x + (rnd(i + 7) - 0.5) * R * 1.9, cy = y + (rnd(i + 19) - 0.5) * R * 1.9, len = 120 + rnd(i + 3) * 170;
    ctx.strokeStyle = i % 3 ? '#E07895' : '#C9566E'; ctx.lineWidth = 3 + rnd(i + 5) * 2.5; ctx.lineCap = 'round'; ctx.globalAlpha = k;
    ctx.beginPath(); ctx.moveTo(cx - Math.cos(a) * len / 2, cy - Math.sin(a) * len / 2); ctx.lineTo(cx + Math.cos(a) * len / 2, cy + Math.sin(a) * len / 2); ctx.stroke(); }
  ctx.restore();
  ctx.beginPath(); ctx.arc(x, y, R, 0, TAU); ctx.strokeStyle = P.metal; ctx.lineWidth = 34; ctx.stroke();
}
function mohs(x, y, w, v) {   // 1..10 bar, marker at v
  const n = 10, sw = w / n;
  for (let i = 0; i < n; i++) { rr(x + i * sw + 4, y, sw - 8, 70, 14); ctx.fillStyle = i < Math.round(v) ? P.rose : '#E6D9DE'; ctx.fill();
    txt(String(i + 1), x + i * sw + sw / 2, y + 36, 38, i < Math.round(v) ? P.bg : P.muted); }
  const mx = x + (v - 0.5) * sw; poly([[mx, y - 12], [mx - 26, y - 56], [mx + 26, y - 56]], P.ink);
}
function sun(x, y, r, t) { ctx.save(); ctx.translate(x, y); ctx.rotate(t * 0.4); ctx.strokeStyle = P.sun; ctx.lineWidth = 22; ctx.lineCap = 'round';
  for (let i = 0; i < 10; i++) { const a = i / 10 * TAU; ctx.beginPath(); ctx.moveTo(Math.cos(a) * r * 1.3, Math.sin(a) * r * 1.3); ctx.lineTo(Math.cos(a) * r * 1.65, Math.sin(a) * r * 1.65); ctx.stroke(); }
  ctx.restore(); circle(x, y, r, P.sun); }
function box(x, y, s, lid) {   // GülŞifa gift box, lid 0 open .. 1 closed
  ctx.save(); ctx.translate(x, y); ctx.scale(s, s);
  rr(-300, -40, 600, 260, 26); ctx.fillStyle = P.rose; ctx.fill();
  rr(-262, -20, 524, 120, 18); ctx.fillStyle = '#F1E7DF'; ctx.fill();
  const ly = lerp(-280, -60, eio(lid)), la = lerp(0.3, 0, eio(lid)), lx = lerp(420, 0, eio(lid));
  ctx.save(); ctx.translate(-300 + lx, ly + 30); ctx.rotate(la); rr(0, -30, 600, 90, 22); ctx.fillStyle = P.roseD; ctx.fill();
  logo(300, 15, 0.06, P.roseD, P.bg); ctx.restore();
  ctx.restore();
}
function globe(x, y, R, t) {
  circle(x, y, R, P.blue);
  ctx.save(); ctx.beginPath(); ctx.arc(x, y, R, 0, TAU); ctx.clip();
  ctx.strokeStyle = P.blueL; ctx.lineWidth = 4; ctx.globalAlpha = 0.6;
  for (let i = -2; i <= 2; i++) { ctx.beginPath(); ctx.ellipse(x, y + i * R * 0.38, R, R * 0.1, 0, 0, TAU); ctx.stroke(); }
  for (let i = 0; i < 4; i++) { ctx.beginPath(); ctx.ellipse(x, y, Math.abs(Math.cos(t * 0.5 + i * 0.8)) * R, R, 0, 0, TAU); ctx.stroke(); }
  ctx.globalAlpha = 1;
  // stylised South America + Africa + Madagascar (flat blobs, not a map)
  poly([[x - 250, y - 60], [x - 150, y - 110], [x - 95, y - 40], [x - 130, y + 90], [x - 190, y + 240], [x - 225, y + 120]], P.land);
  poly([[x - 10, y - 200], [x + 160, y - 210], [x + 200, y - 60], [x + 130, y + 120], [x + 70, y + 220], [x + 30, y + 40], [x - 40, y - 60]], P.land);
  ell(x + 225, y + 105, 22, 60, P.land, 0.35);
  ctx.restore();
}
function pin(x, y, s, col = P.rose) { if (s <= 0) return; ctx.save(); ctx.translate(x, y); ctx.scale(s, s);
  ctx.beginPath(); ctx.arc(0, -70, 42, Math.PI * 0.85, Math.PI * 0.15); ctx.lineTo(0, 0); ctx.closePath(); ctx.fillStyle = col; ctx.fill(); circle(0, -70, 16, P.bg); ctx.restore(); }
function earth(t) {
  bg('#CFE6F2'); ell(540, 330, 900, 60, '#BFE0C2');
  const layers = [[360, P.e1], [600, P.e2], [860, P.e3], [1140, P.e4]];
  for (const [yy, c] of layers) { ctx.fillStyle = c; ctx.fillRect(-300, yy, W + 600, H); }
  for (let i = 0; i < 30; i++) circle((rnd(i) * 1200) - 60, 380 + rnd(i + 9) * 900, 8 + rnd(i + 2) * 18, 'rgba(0,0,0,0.08)');
}

export function buildShots() {
  const S = [], CUES = [];
  const add = (o) => (S.push(o), o);
  const cue = (t, type, o = {}) => CUES.push({ t: +t.toFixed(3), type, ...o });
  const cut = (i) => (i === 0 ? 0 : L(i) - 0.08);
  const sw = (w, i, fb = 0.3) => { try { return Wd(w, i); } catch (e) { return L(i) + fb; } };

  // 0 · clear quartz
  { const st = cut(0), clr = sw('renksiz', 0) - st;
    add({ id: 'S01', at: st, cam: [540, 760], zoom: 0.08, note: 'clear quartz crystal, series tag',
      draw(lt) { bg(); mark(); series(eob(seg(lt, 0.1, 0.4)));
        crystal(540, 780 + Math.sin(lt * 2) * 10, 2.1, CLEAR, Math.sin(lt * 1.3) * 0.05);
        sparkle(640, 520, 1.3, lt > clr ? Math.sin(seg(lt, clr, clr + 0.8) * Math.PI) : 0);
        K.pill('SAF KUVARS', 540, 1170, 52, P.ink, P.bg, eob(seg(lt, 0.25, 0.5))); } });
    cue(st + 0.2, 'pop', { gain: 0.6 }); cue(st + clr, 'sparkle', { dur: 0.8 }); }

  // 1 · but this one is pink
  { const st = cut(1), pk = sw('pembe', 1) - st;
    add({ id: 'S02', at: st, cam: [540, 760], zoom: 0.12, note: 'crystal turns pink on "pembe"',
      draw(lt) { bg(); mark(); const k = eio(seg(lt, pk - 0.2, pk + 0.25));
        crystal(540, 780, 2.1 + k * 0.15, stoneCol(k));
        K.burst(540, 780, 4.5, k > 0 && k < 1 ? 1 : (lt < pk + 0.5 && lt > pk ? 1 - (lt - pk) * 2 : 0)); } });
    cue(st, 'whoosh'); cue(st + pk, 'sparkle', { dur: 0.6 }); }

  // 2 · where does the colour come from?
  { const st = cut(2);
    add({ id: 'S03', at: st, cam: [540, 760], note: 'pink crystal + big question mark',
      draw(lt) { bg(P.bg2); mark(); crystal(430, 800, 1.8, PINK, -0.08);
        const q = eob(seg(lt, 0.1, 0.4)); if (q > 0) bigText('?', 790, 640 + Math.sin(lt * 6) * 14, 380, P.rose, 0.12, q); } });
    cue(st, 'whoosh'); cue(st + 0.15, 'boing', { gain: 0.45 }); }

  // 3 · scientists + microscope
  { const st = cut(3), mk = sw('mikroskop', 3) - st;
    add({ id: 'S04', at: st, cam: [540, 760], zoom: 0.1, note: 'microscope slides in, pink sample on stage',
      draw(lt) { bg(); mark(); const k = eo(seg(lt, 0, 0.5));
        microscope(lerp(1300, 560, k), 800, 1.2);
        bead(lerp(1300, 560, k) - 25, 848, 40, ...PINK);
        if (lt > mk) K.pill('MİKROSKOP', 540, 1170, 50, P.rose, P.bg, eob(seg(lt, mk, mk + 0.25))); } });
    cue(st, 'whoosh'); cue(st + 0.1, 'slide', { dur: 0.5 }); cue(st + mk, 'pop', { gain: 0.5 }); }

  // 4 · fibres hundreds of times thinner than a hair
  { const st = cut(4), hr = sw('saç', 4) - st, lf = sw('lifler', 4) - st;
    add({ id: 'S05', at: st, cam: [540, 740], zoom: 0.18, note: 'lens view: hair band, then many thin pink fibres',
      draw(lt) { bg(P.ink); mark();
        lensView(540, 720, 400, lt, seg(lt, lf - 0.9, lf + 0.4), clamp(seg(lt, hr - 0.1, hr + 0.2) - seg(lt, lf - 0.2, lf + 0.3) * 0.6));
        K.pill('SAÇ TELİ', 330, 300, 40, '#5A4030', P.bg, eob(seg(lt, hr, hr + 0.25)) * (1 - seg(lt, lf, lf + 0.3)));
        K.pill('PEMBE LİFLER', 540, 1175, 46, P.rose, P.bg, eob(seg(lt, lf, lf + 0.25))); } });
    cue(st, 'whoosh'); cue(st + hr, 'pop', { gain: 0.5 }); cue(st + lf - 0.6, 'sparkle', { dur: 1.0 }); }

  // 5 · these fibres give the pink
  { const st = cut(5), pk = sw('pembe', 5) - st;
    add({ id: 'S06', at: st, cam: [540, 760], zoom: 0.1, note: 'clear bead fills with pink fibres, becomes pink',
      draw(lt) { bg(); mark(); const k = eio(seg(lt, 0.2, pk + 0.3));
        bead(540, 760, 300, ...stoneCol(k));
        ctx.save(); ctx.beginPath(); ctx.arc(540, 760, 300, 0, TAU); ctx.clip();
        for (let i = 0; i < 40; i++) { const a = 0.3 + (rnd(i) - 0.5) * 0.2, cx = 540 + (rnd(i + 3) - 0.5) * 520, cy = 760 + (rnd(i + 8) - 0.5) * 520, len = 60 + rnd(i) * 80;
          ctx.globalAlpha = 0.65 * seg(lt, 0.1 + i * 0.02, 0.4 + i * 0.02); ctx.strokeStyle = '#E07895'; ctx.lineWidth = 3; ctx.beginPath();
          ctx.moveTo(cx - Math.cos(a) * len / 2, cy - Math.sin(a) * len / 2); ctx.lineTo(cx + Math.cos(a) * len / 2, cy + Math.sin(a) * len / 2); ctx.stroke(); }
        ctx.restore(); sparkle(680, 560, 1.4, lt > pk ? Math.sin(seg(lt, pk, pk + 0.8) * Math.PI) : 0); } });
    cue(st, 'whoosh'); cue(st + pk, 'sparkle', { dur: 0.9 }); }

  // 6 · hardness 7, scratches glass
  { const st = cut(6), sv = sw('yedi', 6) - st, cz = sw('çizebilir', 6) - st;
    add({ id: 'S07', at: st, cam: [540, 700], note: 'Mohs bar fills to 7, then a glass pane gets scratched',
      draw(lt) { bg(); mark(); txt('MOHS SERTLİK', 540, 300, 46, P.muted);
        mohs(110, 440, 860, lerp(0.5, 7, eio(seg(lt, 0.1, sv + 0.2))));
        rr(220, 620, 640, 440, 24); ctx.fillStyle = P.glass; ctx.fill(); ctx.globalAlpha = 0.6; poly([[260, 650], [330, 650], [260, 760]], '#FFFFFF'); ctx.globalAlpha = 1;
        const p = eio(seg(lt, cz - 0.3, cz + 0.35)); const x0 = 320, y0 = 980, x1 = lerp(x0, 760, p), y1 = lerp(y0, 700, p);
        if (p > 0) { ctx.strokeStyle = '#8FAFBE'; ctx.lineWidth = 7; ctx.lineCap = 'round'; ctx.beginPath(); ctx.moveTo(x0, y0); ctx.lineTo(x1, y1); ctx.stroke(); }
        bead(lerp(x0, 760, p), lerp(y0, 700, p) - 30, 52, ...PINK); } });
    cue(st, 'whoosh'); cue(st + sv, 'pop', { gain: 0.6 }); cue(st + cz - 0.3, 'slide', { dur: 0.6 }); }

  // 7 · some fade in long sun
  { const st = cut(7), gn = sw('güneşte', 7) - st, sl = sw('solabilir', 7) - st;
    add({ id: 'S08', at: st, cam: [540, 760], note: 'sun appears, bracelet fades pale, warning',
      draw(lt, d, t) { bg(); mark(); if (lt > gn - 0.3) sun(820, 380, 110 * eob(seg(lt, gn - 0.3, gn)), t);
        const f = eio(seg(lt, gn, sl + 0.5)); bracelet(500, 820, 240, 21, () => stoneCol(1 - f * 0.75), 34, lt * 0.15);
        if (lt > sl) K.warning(500, 820, 0.8 * eob(seg(lt, sl, sl + 0.25))); } });
    cue(st, 'whoosh'); cue(st + gn - 0.3, 'pop', { gain: 0.5 }); cue(st + sl, 'alarm', { dur: 0.8, gain: 0.4 }); }

  // 8 · keep it in the shade: into the box
  { const st = cut(8), gl = sw('gölgede', 8) - st;
    add({ id: 'S09', at: st, cam: [540, 820], note: 'bracelet drops into the GülŞifa box, lid closes',
      draw(lt) { bg(P.bg2); mark(); const drop = eio(seg(lt, 0.1, gl));
        ctx.save(); ctx.translate(540, lerp(320, 1010, drop)); ctx.scale(1, lerp(1, 0.32, eio(seg(lt, gl - 0.3, gl))));
        bracelet(0, 0, 120, 21, PINK, 20, lt * 0.3); ctx.restore();
        box(540, 1000, 1.1, seg(lt, gl + 0.1, gl + 0.6)); } });
    cue(st, 'whoosh'); cue(st + gl, 'thud', { gain: 0.5 }); cue(st + gl + 0.6, 'tock'); }

  // 9 · Brazil and Madagascar
  { const st = cut(9), br = sw('brezilya', 9) - st, md = sw('madagaskar', 9) - st;
    add({ id: 'S10', at: st, cam: [540, 760], zoom: 0.1, note: 'globe, pins on Brazil and Madagascar',
      draw(lt, d, t) { bg(); mark(); globe(540, 760, 400, t);
        pin(370, 770, eob(seg(lt, br, br + 0.25))); K.pill('BREZİLYA', 330, 1110, 44, P.rose, P.bg, eob(seg(lt, br, br + 0.25)));
        pin(765, 865, eob(seg(lt, md, md + 0.25))); K.pill('MADAGASKAR', 760, 1110, 44, P.rose, P.bg, eob(seg(lt, md, md + 0.25))); } });
    cue(st, 'whoosh'); cue(st + br, 'pop', { gain: 0.6 }); cue(st + md, 'pop', { gain: 0.6 }); }

  // 10 · formed slowly deep in the earth
  { const st = cut(10);
    add({ id: 'S11', at: st, cam: [540, 980], zoom: 0.16, note: 'earth layers, a pink crystal slowly grows deep down',
      draw(lt) { earth(lt); const g = eio(seg(lt, 0.2, d0 - 0.2));
        crystal(540, 1000, 0.3 + g * 1.0, PINK); for (let i = 0; i < 5; i++) sparkle(420 + i * 60, 820 + (i % 2) * 260, 0.6, g > 0.2 ? 0.5 + 0.5 * Math.sin(lt * 4 + i) : 0);
        mark(); } });
    var d0 = Le(10) - st + 0.2; cue(st, 'whoosh'); cue(st + 0.3, 'sparkle', { dur: 1.6, gain: 0.5 }); }

  // 11 · one of countless beauties Allah created
  { const st = cut(11), gz = sw('güzellikten', 11) - st;
    add({ id: 'S12', at: st, cam: [540, 760], zoom: 0.12, note: 'pink bracelet slowly turning, soft sparkles',
      draw(lt) { bg(P.bg2); mark(); bracelet(540, 760, 260, 21, PINK, 36, lt * 0.25);
        for (let i = 0; i < 7; i++) sparkle(540 + Math.cos(i * 0.9 + lt) * 390, 760 + Math.sin(i * 0.9 + lt) * 390, 0.7, lt > gz - 0.4 ? 0.5 + 0.5 * Math.sin(lt * 3 + i) : 0); } });
    cue(st, 'whoosh'); cue(st + gz - 0.3, 'sparkle', { dur: 1.2, gain: 0.5 }); }

  // 12 · next stone? comment — loops to the clear crystal
  { const st = cut(12), yr = sw('yorumlara', 12) - st;
    add({ id: 'S13', at: st, cam: [540, 760], note: 'logo + five next stones with question marks',
      draw(lt) { bg(); logo(540, 470, 0.32 * eob(seg(lt, 0, 0.35)));
        const stones = [P.am, P.ci, P.ti, P.he, P.on];
        stones.forEach((c, i) => { const k = eob(seg(lt, 0.25 + i * 0.12, 0.5 + i * 0.12)); if (k > 0) bead(190 + i * 175, 900 + Math.sin(lt * 4 + i) * 8, 62 * k, ...c); });
        if (lt > yr) K.pill('SIRADAKİ TAŞ?', 540, 1110, 52, P.rose, P.bg, eob(seg(lt, yr, yr + 0.25))); } });
    cue(st, 'whoosh'); [0, 1, 2, 3, 4].forEach((i) => cue(st + 0.3 + i * 0.12, 'pop', { gain: 0.35 })); cue(st + yr, 'tock'); }

  return { shots: S, cues: CUES };
}
