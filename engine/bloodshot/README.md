# Bloodshot

[Bloodshot](https://github.com/anomalyco/bloodshot) renders films written in code (the Blood language) to MP4.
The input is **one film file** (`.blood`), not a project folder. The output is an MP4.

| Path | What it is |
|---|---|
| `upstream/` | Unmodified Bloodshot source, commit `ac83b8d8954307bd9f9a422d1a8dc7c485c01ee5` |
| `films/hangar_snap.blood` | Hangar 30 film: a drone and a plane build themselves (1 s) |
| `stage/` | Hangar set with a shot list: `gen.py` turns `shots.json` into a film. Snapshot of 2027-01-02 |
| `ayet_stage/` | Ayet ve Bilim set: `gen.py` turns a shot list (seconds, prop, move, colour) into a text-free film; 6 props, 5 camera moves |
| `install.sh` | Installer for Linux |

## Requirements

Linux x86-64 with AVX2 (Ubuntu 24.04 tested), internet access and sudo or root for the install.

| Tool | Needed? |
|---|---|
| ffmpeg 6.1+ and its development headers | Yes |
| clang 19 (Ubuntu's default clang 18 is too old), `glslc`, Vulkan/Mesa, font and Wayland/XCB headers | Yes |
| Blood 0.0.30 compiler, wgpu-native 29.0.1.1 | Yes, downloaded from GitHub and checksum-checked |
| Python 3 | Only for `stage/gen.py` |
| Node | No (only for optional upstream character-animation checks) |
| Headless Chromium | No. Bloodshot has its own renderer |
| GPU | No, but without one rendering is slow |

No API key, token or account is needed.

## Install

From the root of this repo:

```sh
bash engine/bloodshot/install.sh
```

It installs the packages above, downloads the compiler, and copies `films/` into `upstream/src/examples/flagship/`.

## Render

```sh
cd engine/bloodshot/upstream
export PATH=~/cc:$PATH BLOODSHOT_TRACE=cpu
BLOODSHOT_SPP=8 ./scripts/bloodshot render hangar_snap target/hangar_snap.mp4 --size 720x1280 --scale 1
```

- **Input:** the film's short name, here `src/examples/flagship/hangar_snap.blood`.
- **Output:** `target/hangar_snap.mp4`, H.264, 720x1280, 30 fps. This film has no sound.
- The first render compiles the film (about 40 s).
- `BLOODSHOT_SPP` is samples per pixel: higher is cleaner and slower.
- `BLOODSHOT_TRACE=cpu` renders without a GPU.
- Add `--from f0 --to f10` for a short test, or `--resume` to continue an interrupted render.

Upscale to 1080x1920 for posting, as a separate step:

```sh
ffmpeg -i target/hangar_snap.mp4 -vf scale=1080:1920:flags=lanczos -c:v libx264 -crf 16 -pix_fmt yuv420p -c:a copy target/hangar_snap_1080.mp4
```

`hangar_snap` was laid out for 1080x1920. At 720x1280 its 3D picture is the same, but the "HANGAR 30" title is
smaller and sits left of center. Lay out text for 720x1280, or add it after rendering.

## Your own film

Save it as `upstream/src/examples/flagship/<name>.blood`, starting with a `///` line and `namespace bloodshot.<name>`,
then render `<name>`. Guide: `upstream/skills/bloodshot/references/first-film.md`.

Or build one from the hangar set (24 fps, silent, no captions). Shot kinds are listed at the top of `stage/gen.py`:

```sh
# still in engine/bloodshot/upstream
echo '{"duration": 2.0, "shots": [[0.0, 8, 0], [1.0, 1, 1]]}' > shots.json
python3 ../stage/gen.py shots.json src/examples/flagship/my_video.blood my_video
BLOODSHOT_SPP=8 ./scripts/bloodshot render my_video target/my_video.mp4 --size 720x1280 --scale 1
```

## Speed

On 4 CPU cores with no GPU, `hangar_snap` at 720x1280 and 8 samples took about 3.6 s a frame.

## License

Bloodshot is MIT licensed, copyright 2026 Anomaly. Keep `upstream/LICENSE` and `upstream/THIRD-PARTY-NOTICES.md` with the copy:
they also cover the bundled fonts (SIL OFL) and other third-party parts.

## In the video pipelines

kit3d (`engine/kit3d.tgz`) renders a film to footage frames with `bloodshot_clip.sh` and draws them under the 2D text with `footage.js`. Rules: section 1b of kit3d's `PIPELINE.md`.
