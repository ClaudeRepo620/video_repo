# 02 — Motion, timing and edit grammar

Measured from per-frame pixel-difference data. A "held" frame is one with almost no change from the previous frame,
which shows the drawing cadence. Speeds are given in px/s at 1920 width.

---

## 1. Cadence: ones, twos, threes

| Layer | Cadence | Evidence | Kit helper |
|---|---|---|---|
| Aircraft body, characters, cel props | **2s** (new drawing every 2 frames = 12/s) | 41% held frames in the aerial follow (alternating diff 0/18) | `useFrameOn(2)` |
| Calm wides, crowds, inserts | **3s** | diff pattern 0, 0, 1 | `useFrameOn(3)` |
| Aerial ground scrolling under the plane | 2s (moves *with* the plane) | whole frame held every other frame | `FieldsGround` uses `useFrameOn(2)` |
| Camera pans and tilts (late era) | **1s**, linear | smooth constant offsets | plain `useCurrentFrame()` |
| Smeared speed backgrounds, water dashes | 1s | | `SpeedSmear`, `WaterDashes` |
| Propeller blades, glints, contrails | 1s | | `Prop`, `Glint` |
| Camera shake / jitter (impacts only) | steps every 2 frames, ±18 px | | `Math.floor(f/2)` seeded offset |

**Implementation rule:** compute *drawn* motion from `t = Math.floor(frame / 2) * 2`. Compute *camera* motion from `frame`.
This mix of a smooth camera over stepped drawings is the single biggest "hand-made" cue. Don't skip it.

Render at **24 fps**. If the platform needs 30 or 60 fps, keep the drawn layers stepping at 12 drawings per second:
`Math.floor(frame * 12 / fps)`.

---

## 2. Camera

| Move | Speed / profile | Notes |
|---|---|---|
| Slow drift (hero sky) | 12–50 px/s linear | clouds drift +0.5 px/f, with an optional 2–3° roll and 2% zoom over about 64 f |
| Lateral pan, calm | 100–320 px/s **constant**, no easing | late-era digital pans |
| Lateral pan, action | 415–570 px/s, up to 700+ | |
| Town fly-over tracking | accelerates linearly 1000 → 1950 px/s | the only eased pan (ease-in); used for excitement |
| Tilt up (reveal / follow) | ease-out, about 650 → 360 px/s; peak about 430 px/s | |
| Dive | hard ease-in, 70 → 1700 px/s + slight rotation | |
| POV push-in | linear scale ×1.003 per frame (≈ 8%/s) | no easing |
| Chase (keep the plane sharp) | background blurred along the velocity + 20–30° camera roll applied to the **background group only** | |

Use `Easing.linear` for pans. The kit's `camEase` (bezier 0.45, 0, 0.55, 1) is for the occasional settle only.

### Parallax
- Usually 2–3 layers. In a lateral pan, the far:near ratio is about 0.91 (shallow) for townscapes.
- A fast **foreground layer** (chimney, roof, branch) moves at 1.3–3× the near layer and crosses the frame in under 1 s. This sells speed cheaply.
- Cloud layers: far 0.1–0.2×, mid 0.4×, near 0.7× (`depth` prop on `CloudLayer`).

---

## 3. Speed cues (in order of preference)

1. **Smeared background:** the background is reduced to horizontal blurred colour streaks (40–120 px directional blur),
   scrolling at 1500–2600 px/s on 1s, under a sharp aircraft on 2s. → `<SpeedSmear>`
2. **Perspective ground stream:** the ground plane tilted 40–60°, moving toward the camera about 1080 px/s at the bottom edge,
   with the aircraft fixed in frame. → `<FieldsGround tilt scrollY>`
3. **Rushing water dashes:** short dark strokes, redrawn every frame, bigger near the camera. → `<WaterDashes>`
4. **Foreground wipes:** a near object crosses the frame in 6–12 frames.
5. **Accelerating pan.**

**Never** use comic speed lines over the sky, radial zoom lines or motion-blur trails on the aircraft itself.

---

## 4. Secondary motion

- Aircraft bob: ±3–5 px vertical sine, period 1–1.5 s, on 2s. Roll ±2–3°.
- Banking: the far wing foreshortens (scale 0.65) and the whole plane rotates ≤ 10°. In aerial shots the camera may roll *with* the bank (up to about 60°).
- Flexible tips (feathers, fabric) lag the main motion by 2–4 frames.
- Smoke billows grow ×2.5 over their life and drift downwind at about 60 px/s.
- Clouds never "boil". Painted backgrounds are static apart from drift.
- Swoop-by reveal: the plane scales 0.08 → 1.5× over 12 f (ease-in cubic) toward the lens, then cut.
- Recede: the plane scales 1 → 0.04 over about 3 s (ease-out), then the camera tilts up and holds empty sky for 36 f.

---

## 5. Transitions and edit rhythm

| Device | Spec | Use |
|---|---|---|
| **Hard cut** | 0 f | default between every shot (≈ 95% of transitions) |
| Fade in from black | 4 f linear (film clip) or 6 f | video open only |
| Fade out to black | 4–6 f linear | video close only |
| Outro to brand colour | 12 f to black → 12 f to `#01abed` (KokPit brand colour) → text fades in over 10 f | end card |
| Motivated cut | aircraft underside fills the frame (scale > 3×) → cut; or a pan carries into the next shot | energetic sequences |
| Dissolve | 12 f | only for time skips or "imagination ↔ reality" jumps; use sparingly |
| Flash frame | 1 f white | only for impacts |

Shot length: 2.5–6 s (the film clips average 3.3 s, the compilation 3.6 s, the dream sequence about 6 s with one 9.5 s chase).
Keep 1 s of black head and tail on full videos.

Text follows the edit: labels change **on the cut frame** and are never faded mid-shot.

---

## 6. Explainer pacing template (60 s segment)

| Time | Shot | Cadence / camera | Text |
|---|---|---|---|
| 0–4 s | Establishing golden sky, concept plane glides through | plane 2s, drift 1s | context line on |
| 4–8 s | Aerial follow over fields | ground + plane 2s | label: subject |
| 8–12 s | Profile over smear, 1–2 callouts | plane 2s, smear 1s | callouts |
| 12–20 s | Concept "idea" shot: ivory plane + diagram arrows | 2s | label: principle |
| 20–26 s | Wide landscape, real aircraft climbs away | pan 1s | label: takeaway |
| … | repeat the pattern; one reflective empty-sky hold per minute | | |
