# 04 — Shot recipes for KokPit 360 explainers

Each recipe gives a duration, layers in back-to-front order, cadence, camera, text and the reference it is based on.
Code snippets assume the kit imports and `W`, `H` from `theme.ts`.

---

### R1 · Intro card (3–5 s)
Black background. 2–3 UPPERCASE lines in Oswald Light, each fading in over 12 f, staggered 24 f. Hold, then **hard cut** to R2.
```tsx
<IntroCard lines={['KOKPIT 360', 'WHY PLANES FLY']} />
```

### R2 · Golden establishing (5–6 s) — *Creating Planes*
`PaintedSky golden` (horizon 0.62) → a far `CloudLayer` (depth 0.1, opacity 0.8) → `CloudSea top={H*0.6}`. The concept plane
glides left→right on 2s with a ±8 px bob and −4° pitch. One 3-frame `Glint` as it passes the sun side. Optional `TitleCard`.
Camera: static, or 12–30 px/s drift.

### R3 · Aerial follow (4–7 s) — *Flying Through Town*
`FieldsGround tilt 40–60, scrollY 400–1080` → `GroundShadow` offset (+130, +200) → `PlaneTop` fixed at (W/2, 0.44H).
Everything on 2s. Bank with `sin(t/40)*0.25`. Late in the shot you may roll the whole ground group up to 60° and reduce the tilt
to reveal the horizon. `Kicker` with the chapter name + `Caption` with the subject.

### R4 · Profile tracking + callouts (3–5 s)
`SpeedSmear` (5–6 greens, or sky teals for altitude) at 1800–2600 px/s → `PlaneSide size 900–1100 gear` centred, bob ±5 px on 2s.
Up to 2 `Callout`s, starting 14 f and 34 f into the shot. This is the main "naming the parts" explainer shot.

### R5 · Concept "idea" diagram (6–10 s) — explainer device
`PaintedSky dream` or `golden` + sparse clouds. The ivory concept plane is large and mostly static (bob on 3s).
Diagram arrows (lift ↑, weight ↓, thrust →, drag ←) draw on with `strokeDashoffset` over 12 f each, staggered 18 f,
in concept line `#6f7971` with labels in Open Sans 700. Airflow is 6–10 thin white streamlines moving on 1s along the wing.
```tsx
const Arrow = ({x1,y1,x2,y2,from,label}) => {
  const f = useCurrentFrame(); const len = Math.hypot(x2-x1,y2-y1); const k = ramp(f, from, from+12);
  return <g stroke="#fffbe8" strokeWidth={8} strokeLinecap="round" fill="none">
    <path d={`M${x1},${y1}L${x2},${y2}`} strokeDasharray={len} strokeDashoffset={len*(1-k)}/>
  </g>;
};
```
Keep the plane pure: no livery or panel detail. Cut to R4/R6 with the "real" liveried aircraft to show the principle in practice.

### R6 · Day wide + climb-out (4–6 s)
`PaintedSky day` → 2 `CloudLayer`s (depth 0.2/0.4) → `RollingHills` → chimney + `SmokePlume` → plane climbing and receding
(scale 1 → 0.25) on 2s. Camera pan 30–80 px/s linear. `Caption` with the takeaway sentence.

### R7 · Swoop-by transition (0.5 s)
The plane scales 0.08 → 1.5× over 12 f (ease-in cubic) toward the camera until the underside fills the frame → hard cut.

### R8 · Reflective hold (1.5–2 s)
After the plane recedes to a dot: tilt up with ease-out (peak about 430 px/s), then hold empty `PaintedSky` + far clouds for 36 f.
No text. Use about once per minute.

### R9 · Water skim (3 s)
River-teal ground (`#1c746e` near → `#559d95` far) + `WaterDashes top={H*0.6}` (redrawn every frame) + plane low and frontal on 2s.

### R10 · Outro (3–4 s)
12 f fade to black → 12 f fade up to brand cyan `#01abed` → "Watch more videos" (Open Sans 700, cap height 3.6% of H) fades in over 10 f.

---

## Sequence template for a 3–6 minute episode
`R1 → R2 → (R3 → R4 → R5 → R6) × N chapters → R8 → R10`. Each chapter is 45–75 s. Change the `Kicker` text on the
first cut of each chapter. Change the `Caption` text on every cut.

## Voice-over sync
Cut on the VO phrase boundary and switch the caption on that frame. Schedule callouts at the word that names the part
(±3 frames). Never hold a shot longer than 6 s without a camera move or a new callout.
