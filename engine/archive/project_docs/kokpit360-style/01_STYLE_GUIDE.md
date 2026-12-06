# 01 — Style Guide: colour, typography, layout, textures

All numbers were measured from the reference frames: k-means palettes, pixel crops, and per-frame luma,
saturation and difference data. Pixel sizes are given at **1920×1080**; scale them linearly for 4K.
The tokens live in `src/kit/theme.ts`.

---

## 1. Style DNA in one paragraph

Bright, clean, high-key daylight worlds. **Painted backgrounds** use soft gouache transitions and lobed
cumulus clouds, with turquoise skies and acid-saturated greens. **Flat cel foregrounds** (aircraft, people,
props) use exactly one hard shadow tone and thin, coloured line art. Colour does the depth work: every
shadow is hue-shifted, and distance fades toward a pale teal or pink haze. There is no grain, no lens
effects, no glow and no gradients on cels. Motion feels hand-drawn: drawn objects step on 2s, while the
camera glides on 1s at constant speed. The edit is calm, made of 3–6 s shots joined by hard cuts.

**Two registers to keep apart:**

| Register | Used for | Look |
|---|---|---|
| Painted (background) | sky, clouds, hills, foliage, water, towns | soft internal blends, brushy silhouettes, dabs of foliage, no outlines |
| Cel (foreground) | aircraft, characters, props, UI callouts | flat fill + 1 hard shadow + thin coloured line, crisp |
| Concept / "idea" | a design that doesn't exist yet: prototypes, "what if" shapes | ivory `#e8e2bb` fill, sage shadow `#aeb197`, thin grey-olive lines `#6f7971`, no livery, no detail |

The concept register comes from the *Creating Planes* dream sequence. A new idea is drawn as a pure, minimal ivory
form. Real machines are drawn with dense line detail. **This is the explainer device for KokPit 360:** show a
principle with the ivory concept plane, then cut to the "real" liveried aircraft.

---

## 2. Colour system

### 2.1 Skies (vertical gradients, top → horizon)

| Mood | Zenith | Mid | Horizon | Haze band | Source |
|---|---|---|---|---|---|
| Clear day (default) | `#3ea6b4` | `#62adb2` | `#a9d2c4` | `#c8e0cf` | Flying-through-town, measured `#43a9b5 → #bfdac9` |
| Late-era deep day | `#0e8fa9` | `#4da3b1` | `#71c1c2` | — | compilation 2008–2013 |
| Early-era day | `#096280` | — | `#66aaa8` | — | compilation 1984–1992 |
| Golden / dream sunset | `#22aec3` (or `#39a3b5`) | `#8b86a6` violet @35% | `#c07a86` pink @55% | `#e0925f` orange @68% | Creating Planes |
| Noon dream | `#22aec3` | `#5aa5b0` @60% | `#8a86a8` | — | Creating Planes |
| Overcast | `#7f97ad` | `#97abbd` | `#c3cfd8` | `#dde4e8` | (extrapolated) |

- The sky is **turquoise/teal, never pure RGB blue**. Hue sits around 185–190°.
- The sunset gradient **rotates hue** (cyan → violet → pink → orange). Interpolate in OKLCH, or add the violet stop
  explicitly as the kit does, so it doesn't go muddy grey in the middle.
- Add faint horizontal cirrus streaks at about 30–35% opacity in the top third of the frame.

### 2.2 Clouds

| Part | Day | Golden | Early-era |
|---|---|---|---|
| Lit top | `#eef0de` / `#e2e4d0` (cream, **never #fff**) | `#f2c25a` / `#e7b34d` | `#d3d0c2` |
| Mid | `#bcd8c7` | `#e2a058` | — |
| Shadow base | `#8fc0b9` / `#96c6bf` (teal = sky hue, lighter) | `#9c7954` umber, or `#8a7690` mauve at noon | `#648b9d` blue-grey |
| Rim | `#fbfbef` | `#fff0c0` / `#f3d08a` | — |

### 2.3 Ground, water and atmosphere

| Element | Hex | Note |
|---|---|---|
| Rice field main / lit | `#57bd31` / `#79d64b` | very saturated yellow-green |
| Field outline (dikes) | `#2f6a1c` | wobbly 1.5–3 px line, never black |
| Crop rows / shadow green | `#378021` | |
| Deep hedge / forest shadow | `#244627` | |
| Hills (near → far) | `#378021` → `#4c9d4d` → `#54a859` → `#8fbfb0` | far layers lighter and bluer = atmospheric perspective |
| Late-era grass | `#94b52b` | acid green |
| Dirt path | `#917354` | |
| Canal from above | `#1a4f42` | almost black-teal |
| River near / far | `#1c746e` / `#559d95` | lighter with distance |
| Water glint | `#7fe0d0` | dry-brush strokes |
| Smoke lit / shade | `#757467` / `#565950` | olive grey, not black |
| Dark foreground roofs | `#25322e` | framing silhouettes |

### 2.4 Aircraft livery (cel: base / shadow / highlight)

| Token | Base | Shadow | Highlight |
|---|---|---|---|
| ivory (body) | `#ece6d2` | `#babdaa` | `#fbf8ee` |
| navy (cowl, stripe) | `#2f6182` | `#1f4a66` | `#5c8894` |
| red (tail) | `#c55853` | `#93404a` | `#e07a6a` |
| brass (nose, wheels) | `#f5d780` | `#c9a654` | `#fff0b8` |
| concept (idea plane) | `#e8e2bb` | `#aeb197` | `#fbf6dc` |
| Early-era red (gloss) | `#b9361f` | `#671211` | — |

**Shadow rule:** shadow = base × about 0.62 in value, with the hue shifted toward blue/violet (for cool lights) or kept
and saturated up (for cast shadows on grass). An aircraft's shadow on a field is `#378021`: darker and
*more* saturated than the field, not a grey overlay.

### 2.5 Line art

- Default line: `#3a3530`, warm dark grey, about 3 px at 1080.
- Concept/idea line: `#6f7971`, about 2 px.
- Character and detail line: dark brown `#2e2116`, about 1.5–2 px.
- Early-era (1980s–90s) line: brown-black `#1b0603`.
- Panel lines and wing ribs: same colour at 35–40% opacity, 1.5 px, parallel, 6–8 per wing.
- Optional rule from the late-era films: line = fill colour × 0.35, so lines tint with the object.

### 2.6 Value and grade

- Mean luma 100–160 (out of 255). Late-era looks are brighter and less saturated (saturation ≈ 0.37–0.46) than early-era ones (0.56).
- Each frame is dominated by 2 hues (for example green + teal), with small warm accents (red tail, brass nose).
- **No film grain.** Vignette is none, or at most −7% at the corners. The kit's `<Grade>` defaults to off. Use `<PaperGrain>` at ≤ 0.05 only if the screen looks too "digital".

---

## 3. Typography

Measured on the compilation video, which has a consistent overlay system. The two film clips have no text.

| Role | Font (free, local via @fontsource) | Weight | Size @1080 | Position | Colour | Outline / shadow | In/out |
|---|---|---|---|---|---|---|---|
| **Label** (aircraft or concept name) | Open Sans (alt: Fira Sans) | 700 | 64–71 px (cap height 4.7% of H) | bottom centre, baseline 39 px (3.6%) from bottom, one line, ≤ 83% width | `#fafbf8` | 3 px dark outline `rgba(0,0,0,.45)` + faint 1 px down-right shadow, **no box** | switches ON/OFF **on the cut frame**, no fade |
| **Context line** (chapter / series / source + year) | Open Sans | 700 | 39–42 px (cap 2.8%) | top centre, cap-top at 39 px (3.6%) | `#f5f9f9` | faint soft dark edge only | persists across all shots of a section; changes on a cut |
| **Intro card lines** | Oswald Light / Roboto Condensed Light | 300 | cap height 7.4% of H (about 112 px font), line pitch 11.1% of H | centred on black | `#ffffff` | none | UPPERCASE; each line fades in linearly over 12 f, staggered 24 f; the card hard-cuts out |
| **Outro card** | Open Sans | 700 | cap about 3.6% of H | top area | white on flat cyan `#01abed` | none | 12 f fade to black → 12 f up to cyan → 10 f text fade |
| Title card (kit addition) | Noto Serif | 700 | about 92 px | centre | `#fff8e8` | soft warm shadow | 18 f fade, slow 20 px drift |
| Explainer callout (kit addition) | Open Sans / Fira Sans 600–700 | — | about 34 px | next to leader line | white + label outline, or ink `#3a3530` on paper | — | leader line draws in 12 f, label pops in 10 f (the only overshoot allowed) |

Rules:
- Use sentence case for labels. Put qualifiers in parentheses or single quotes, e.g. `Wing (cross-section)`.
- Never animate labels with slides, typewriters or bounces. A cut-synced hard switch is the signature look.
- Keep at most 2 text elements on screen at once (top context + bottom label). Callouts are an explainer extension: keep them to 2 per shot.

---

## 4. Layout and composition

- **Sky share:** 55–75% of the frame in sky shots. Use 25–35% sky in eye-level landscape shots with the horizon near the centre or slightly above.
- **Aerial follow:** the aircraft is fixed in the upper-middle third, with a wingspan of about 85% of the width in close follows (40–60% for explainer readability), and the ground fills 100% of the frame. Its cast shadow is offset down-right by about (+120, +180) px.
- **Hero low angle:** the aircraft fills 70–100% of the width, cropped by the frame edges, against cumulus.
- **Profile tracking:** the aircraft is centred or slightly left, nose pointing in the travel direction, over a smeared background.
- **Stage objects:** a curved hull or wing surface across the bottom 15–25% of the frame works as a "stage" for figures looking at the sky (Creating Planes).
- **Depth staging:** dark, desaturated foreground silhouettes (roofs `#25322e`, chimneys) frame a bright, saturated mid-ground.
- **Direction:** left→right reads as progress and hero moments; right→left reads as departure or passage. Keep one direction per sequence.
- **Safe areas for text:** keep the top 8% and bottom 10% clear of key action, because labels live there.
- **Reflective beat:** after the plane recedes to a dot, hold empty sky for about 1.5 s (36 f).

---

## 5. Textures and rendering techniques

| Element | Technique (as in the kit) |
|---|---|
| Sky | 4-stop CSS linear gradient + radial haze ellipse at the horizon + 3 faint cirrus ellipses through `#kp-brush-fine`. Optional fbm at 3% opacity, stretched 4× horizontally. |
| Cumulus | Union of 8–20 circles (wide flat base row + dome tops), clipped flat at the base. Fill = lit-direction vertical gradient (cream → mid → hue-shifted shadow). Each lobe gets a radial highlight offset toward the sun. `#kp-brush` displacement roughens the silhouette. No outline. |
| Cloud depth | 3 layers. Far layers: smaller, +15% lightness, −30% contrast, 0.1–0.2× speed. |
| Aerial fields | Jittered quad grid, flat fills from 3–6 greens, 3–5 px `#2f6a1c` outlines with slight wobble (`#kp-cel`), lighter inner bands for crop rows, a canal as stacked strokes (outline / water / dashed glint). Tilted 40–60° with CSS `perspective` + `rotateX`, so fields enter small at the top and widen as they slide down. |
| Hills / foliage | Stacked silhouettes (4 layers, lighter with distance) + gouache dabs: round strokes, light-on-dark, bigger and denser in front. |
| Water | Flat teal + clusters of short dark horizontal strokes + dry-brush cyan glint (`#7fe0d0`) locked to the camera. |
| Smoke | Hard-edged 2-tone lobed billows (lit offset up-left), growing and drifting, on 2s. |
| Propeller | Translucent disc (22–35% alpha) + 2–3 ghost blades redrawn every frame (≈47–67° per frame), on 1s. |
| Contrail | Thin white path, opacity 1 → 0 along its length, slight blur. Pink-tinted at sunset. |
| Glint | 3-frame radial star, opacities 0.45 / 1 / 0.4, ~100 px, warm core `#fff3d0`. |
| Aircraft cel | SVG paths: base fill + 1 hard shadow polygon (clipPath) + accent stripe + highlight sliver + panel lines. Stroke `#3a3530` 3 px, round joins. **No gradients.** |
