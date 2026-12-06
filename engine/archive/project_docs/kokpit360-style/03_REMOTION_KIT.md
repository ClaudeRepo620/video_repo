# 03 — The Remotion kit

Everything is procedural React + SVG + CSS. There are no image assets, so every frame is resolution-independent:
render at 1080p or 4K from the same code.

## 1. Layout

```
kokpit/
  src/
    index.ts            registerRoot
    Root.tsx            <Composition> list
    Demo.tsx            20 s, 4-shot example using every component
    kit/
      theme.ts          ALL tokens: FPS, skies, ground, ink, liveries, type, motion
      util.ts           rng (seeded), useFrameOn (2s/3s), ramp, camEase, popEase, mix
      Texture.tsx       <PaintFilters/> (mount once), <PaperGrain/>, <Grade/>
      Sky.tsx           <PaintedSky/>, <Cumulus/>, <CloudLayer/>, <CloudSea/>
      Ground.tsx        <FieldsGround/> (perspective aerial), <RollingHills/>
      Aircraft.tsx      <PlaneSide/>, <PlaneTop/>, <GroundShadow/>
      Motion.tsx        <SpeedSmear/>, <WaterDashes/>, <SmokePlume/>, <FadeIO/>, <Glint/>
      Type.tsx          <Caption/>, <Kicker/>, <TitleCard/>, <IntroCard/>, <Callout/>
  scripts/
    render_safe.mjs     glitch-proof render (see §5)
    find_bad_frames.py  detects corrupted frames
  docs/                 this style system
```

## 2. Installing into your existing project

1. Copy `src/kit/` into your project's `src/`.
2. `npm i @fontsource/open-sans @fontsource/oswald @fontsource/noto-serif @fontsource/fira-sans @fontsource/zen-kaku-gothic-new`.
   The fonts are bundled locally, so renders never depend on Google Fonts being reachable.
3. Set your composition to `fps={24} width={1920} height={1080}` (or 3840×2160).
4. Mount `<PaintFilters/>` once at the top of each composition. The SVG filters `#kp-brush`, `#kp-brush-fine`,
   `#kp-cel` and `#kp-soft` are referenced by id from every component.

## 3. Component API (cheat sheet)

```tsx
<PaintedSky p={SKIES.day | golden | dream | overcast} horizon={0.66} streaks />
<CloudLayer seed={7} p={SKIES.day} y={H*0.42} count={4} size={160} speed={10} camX={camX} depth={0.2} opacity={1} />
<CloudSea p={SKIES.golden} top={H*0.6} />                  // three depth layers of cumulus
<Cumulus seed x y width height p sun={[-0.5,-1]} />        // single cloud, inside an <svg>

<FieldsGround tilt={40} scrollY={420} scrollX={30} cell={150} />   // on 2s internally
<RollingHills horizon={H*0.62} camX={camX} />

// aircraft: inside <svg>, position with <g transform>
<PlaneSide size={700} livery={{body:'ivory', accent:'navy', trim:'red'}} gear flip />
<PlaneTop  size={620} bank={-0.25..0.25} />
<GroundShadow size={560} />                                 // place at +(120..140, 180..220) from the plane
// concept/idea plane:
<PlaneSide livery={{body:'concept', accent:'concept', trim:'concept'}} />

<SpeedSmear colors={[...]} speed={2600} dir={1} />
<WaterDashes top={H*0.6} />
<SmokePlume x y wind={60} />
<Glint x y at={frame} size={100} />
<FadeIO dur={n} inF={4} outF={4}>…</FadeIO>

<Kicker  text="Chapter 1 · Cruise" from={0} to={dur} />    // top centre, hard on/off
<Caption text="Wing (cross-section)" from={0} to={dur} />   // bottom centre, hard on/off
<IntroCard lines={['KOKPIT 360','HOW WINGS LIFT']} />
<TitleCard title="KokPit 360" sub="How a wing really lifts" from to />
<Callout x y tx ty text="Propeller: 2,400 rpm" from={34} dark={false} />
```

Timing helpers:

```ts
const t = useFrameOn(2);          // drawn layers on twos
const f = useCurrentFrame();      // camera on ones
ramp(f, a, b, from, to, ease)     // clamped interpolate; default camEase. For pans pass Easing.linear
```

## 4. Writing a new shot: the checklist

1. Wrap each shot in `<Sequence … style={{overflow:'hidden'}}>` and join shots with **hard cuts** (no transition component).
2. Background: `PaintedSky` + 1–3 `CloudLayer`s (or `FieldsGround`, `SpeedSmear` or `RollingHills`).
3. Camera offset `camX` from `useCurrentFrame()`, linear. Pass it to layers with different `depth` values.
4. Aircraft/props transforms from `useFrameOn(2)`. Use bob ±3–5 px and roll ±2–3°.
5. Text: at most one `Kicker` + one `Caption`, both `from={0} to={durationInFrames}` of the shot.
6. Optional `Callout`s (≤ 2) for explainer facts.
7. Check stills at 3 points in the shot (`npx remotion still … --frame=N`) against `01_STYLE_GUIDE.md` §2.

## 5. Rendering

```bash
npx remotion studio                                         # preview / scrub
npx remotion render src/index.ts KokpitDemo out/demo.mp4 --crf=18
npx remotion render src/index.ts KokpitDemo out/demo4k.mp4 --scale=2 --crf=18   # 4K from the same code
```

**Corrupted-frame guard.** In some environments (seen here with a full Chrome-for-Testing binary instead of
Remotion's headless shell), heavy SVG filters sometimes make Chrome return a "tiled" frame: the image shrunk
and repeated 3×3. On a normal setup with `npx remotion browser ensure` this doesn't happen. If it does:

```bash
node scripts/render_safe.mjs KokpitDemo out/demo.mp4 [path/to/chrome]
```

This renders a PNG sequence at concurrency 1 (which on its own removed every glitch in testing), finds glitched frames (`find_bad_frames.py`: tiled-pattern or neighbour-spike test),
re-renders only those frames as stills, and encodes with ffmpeg. Always run `python scripts/find_bad_frames.py <png dir>`
on new heavy scenes at least once.

**Performance tips**
- `feTurbulence`/`feDisplacementMap` are the expensive parts. Keep `#kp-brush` on clouds and fine silhouettes only, not on
  full-screen shapes (hills use `#kp-brush-fine`).
- Prefer SVG `<filter><feGaussianBlur stdDeviation="40 10"/>` over CSS `filter: blur()` on large elements.
- Seeded `rng()` + `useMemo` for layouts, so nothing random is recomputed per frame (and renders are deterministic).
- At 1080p this kit renders about 2–3 fps per core. A 10-minute video takes roughly 30–60 min on 8 cores.

## 6. Extending the kit (to-do ideas that stay on-style)

- **WebGL cloud shader** (`@remotion/three`): SDF smooth-min metaballs with `mix(shadow, lit, smoothstep(-.2,.6,dot(n,L)))`,
  a rim on the top 8% of normals and a 1.5 px silhouette. This would upgrade the clouds to film quality.
- More aircraft silhouettes (biplane, airliner, jet) built the same way: base + one shadow clip + stripe + panel lines.
- `Contrail` component: a tapering white quad, opacity 0.5 → 0, 6 px blur.
- Diagram layer for physics (lift and drag arrows, pressure tints) drawn in the **concept** palette on the ivory plane.
