# KokPit 360 — "Painted Sky" Motion Style System

A code-first instruction set for making KokPit 360 aviation explainers look like the hand-painted
aviation animation in the three reference clips: *Flying Through Town*, *Creating Planes* and the
7.5-minute aircraft compilation. Everything here can be built procedurally in **Remotion** (React + SVG + CSS)
at 1920×1080 or 4K. No hand-drawn assets are required.

> We copy the **aesthetic system**: palette logic, cel shading, painted clouds, cadence and edit grammar.
> We never copy characters, specific aircraft designs, shots or logos. All aircraft in the kit are original.

## Files

| File | What it covers |
|---|---|
| `01_STYLE_GUIDE.md` | Style DNA, colour system (hex tokens), typography, layout and composition, textures and rendering |
| `02_MOTION_AND_EDIT.md` | Frame cadence (ones, twos and threes), camera speeds, parallax, speed cues, secondary motion, transitions and edit rhythm |
| `03_REMOTION_KIT.md` | How the kit is organised, the component API, rendering commands, performance and pitfalls |
| `04_SHOT_RECIPES.md` | Ready-made explainer shot templates (open, aerial follow, profile callout, concept-plane "idea" shot, chapter card, outro) |
| `analysis/*.md` | Raw frame-by-frame reports from the four analysis passes, with all measurements |

## The 12 rules (memorise these)

1. **Sky is turquoise, not blue.** Day zenith `#3ea6b4`–`#43a9b5`. Sunset rotates its hue: cyan → violet → pink → orange.
2. **Shadows are never grey.** Every shadow is hue-shifted: teal on clouds, saturated dark green on grass, umber or mauve on golden clouds, olive on smoke.
3. **Cel shading uses one shadow tone with a hard edge.** Flat base, one shadow shape and at most a tiny highlight. No gradients on aircraft or characters.
4. **Lines are coloured, never black.** Use warm dark grey `#3a3530` at about 3 px on 1080. Concept or "idea" aircraft use grey-olive `#6f7971`.
5. **Backgrounds are painted, cels are flat.** Clouds and foliage get soft gouache transitions; aircraft get crisp vector cels.
6. **Clouds have cream tops, never pure white.** Lobed cumulus, a lit-direction gradient, a flat base and no outline.
7. **Use three cadences.** Aircraft and characters animate on **2s** (12 drawings per second). Calm or wide shots and inserts go on **3s**. Camera moves, propellers and smear backgrounds run on **1s**.
8. **Camera pans are constant-speed and linear.** Use speed tiers of 50 / 150 / 320 / 500 / 1000+ px/s. Ease only tilts (ease-out) and dives (ease-in).
9. **Speed comes from the background, not from speed lines.** Use a horizontally smeared, blurred background, rushing water dashes or ground streaming in perspective. Don't add comic speed lines.
10. **Cut hard.** Shots last 2.5–6 s. Fades are 4–6 linear frames, used only at the very start and end. Don't use dissolves (except for time jumps).
11. **Text switches on the cut frame, with no fade, slide or box.** Use bold humanist sans (Open Sans Bold) in off-white with a thin dark outline: a label at bottom centre and a context line at top centre.
12. **No grain and almost no vignette.** Keep the image clean and bright (mean luma 100–160). Add a −7% corner vignette at most.

## Quick start (Remotion)

```bash
# inside your existing Remotion project (or the kit folder)
npm i remotion @remotion/cli react react-dom @fontsource/open-sans @fontsource/oswald @fontsource/noto-serif @fontsource/fira-sans @fontsource/zen-kaku-gothic-new
# copy src/kit/* into your project's src/kit/
npx remotion studio            # preview
npx remotion render src/index.ts KokpitDemo out/demo.mp4 --crf=18
```

`src/Demo.tsx` is a 20-second working example with four shots that uses every core component.
