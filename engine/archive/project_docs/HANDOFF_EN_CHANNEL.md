# HANDOFF: English "Quran & Science" Shorts channel, built on the AyetBilim system

You are taking over a working video pipeline from another Claude account. That account runs **Ayet ve Bilim (AyetBilim)**, a Turkish YouTube Shorts + Instagram Reels channel connecting Quran verses with established science. Your job is to run **the same system, the same data and the same rules, but in ENGLISH**, for a new English channel. Read this whole prompt before doing anything. When this prompt and an engine file disagree, the newer rule wins (dates are given); when in doubt, ask me.

Fill these in (I'll tell you if they're blank):
- Channel name: `{{CHANNEL_NAME}}` (working title: "Verse & Science")
- YouTube handle: `{{YT_HANDLE}}` · Instagram handle: `{{IG_HANDLE}}`
- On-screen brand mark (top of every frame, replaces "AYET & BİLİM"): `{{MARK}}` (e.g. "VERSE & SCIENCE")

---

## 1. Project overview, tech stack, folder structure

**What a run produces:** ONE vertical 9:16 short (1080×1920), 2D motion graphics drawn in code, an AI male voice-over, word-by-word captions, a verse card (Arabic + English translation), code-made sound design + a quiet music bed, tuned to 432 Hz. Plus a publish kit (title, description, tags, hashtags, caption) and a thumbnail/cover. **Then it STOPS and waits for my approval.** Only after I approve in chat does it publish to YouTube + Instagram, immediately, in that same chat.

**Cost rule:** everything free. No paid render servers, no AI images/video inside the video. (AI/vidIQ allowed only for SEO; the thumbnail is code-made with thumbkit.py.)

**Tech stack**
- Renderer: the **faceless-shorts** skill (Node + headless Chrome canvas, `tools/capture.mjs`), using its `deep-dive` template with the 3D engine idle — AyetBilim is pure 2D on canvas.
- Engine bundle: `ayet_bundle.sh` (~140 KB shell script that writes `src/core/ab2d.js`, `src/shots.js`, `tools/voice_google.py`, `tools/mix.py`, caption fixes into the project). **Run it, never read it into the chat** (token rule).
- Voice: Google Gemini TTS via `tools/voice_google.py` (one request for the whole script, falls back across TTS models on 429, splits audio at pauses). Needs a Google AI Studio API key.
- Audio finishing: `finish_audio.sh` (ffmpeg: sidechain-duck music under voice, limiter, pitch to A=432 Hz, −14 LUFS).
- Thumbnails: `thumbkit.py` (Pillow; Poppins ExtraBold font).
- Hosting for upload: a **public GitHub repo** (raw.githubusercontent.com URLs are what YouTube/Instagram fetch).
- Publishing: **Zapier MCP** → YouTube (`YouTubeV4CLIAPI` / `upload_video`) and Instagram for Business (Graph API raw requests, with `cover_url`).
- SEO: vidIQ MCP (credits scarce) with WebSearch as the free fallback.

**Where the source files live (public, readable from any account):** `https://github.com/ClaudeRepo620/video_repo`, folder `engine/`:
```
engine/RUNBOOK.txt          general pipeline (sections 0-8; Turkish channel defaults)
engine/RUNBOOK_AYET.txt     AyetBilim-specific runbook  ← the one you follow
engine/PLAYBOOK.txt         growth playbook (hooks, length, CTAs, checklist)
engine/META_COMPLIANCE.txt  Instagram/Meta safety checklist (must pass before IG)
engine/ayet_bundle.sh       the AyetBilim 2D engine (run it, don't read it)
engine/ayet_topics.json     203 topics from miracles-of-quran.com (THE DATA)
engine/finish_audio.sh      music ducking + 432 Hz + loudness
engine/thumbkit.py          cover + thumbnail generator
engine/fonts/Poppins-ExtraBold.ttf, Poppins-Black.ttf, OFL.txt
engine/thumb_refs/ayetbilim_orumcek_cover.png   the reference cover look
```
Download as files (never paste them into chat):
```bash
mkdir -p ~/eng/fonts ~/eng/thumb_refs && cd ~/eng
B=https://raw.githubusercontent.com/ClaudeRepo620/video_repo/main/engine
for f in RUNBOOK.txt RUNBOOK_AYET.txt PLAYBOOK.txt META_COMPLIANCE.txt ayet_bundle.sh ayet_topics.json finish_audio.sh thumbkit.py; do curl -fsSL -o $f $B/$f || echo FAIL $f; done
curl -fsSL -o fonts/Poppins-ExtraBold.ttf $B/fonts/Poppins-ExtraBold.ttf
curl -fsSL -o thumb_refs/ayetbilim_orumcek_cover.png $B/thumb_refs/ayetbilim_orumcek_cover.png
```
Read with the Read tool, once per run, ONLY: `RUNBOOK_AYET.txt`, `PLAYBOOK.txt`, `META_COMPLIANCE.txt`, and sections 5-8 of `RUNBOOK.txt`. Ignore everything about Rota 360 and Kokpit 360 (other channels of mine).

**My English channel's own storage (create on first run, see §5):** my own public GitHub repo, e.g. `{{GITHUB_USER}}/verse_science_en`:
```
engine/            copy of the files above + my English patches (en_patch notes)
engine/ayet_topics_en.json   copy of ayet_topics.json with MY used_by marks
data/videos.json   log of every video (slug, title, date, duration, verse, sources, music, youtube, instagram, thumb, cover, meta_check, test)
videos/<slug>.mp4  final videos (public URLs for upload)
thumbs/<slug>_cover.jpg (1080×1920) and <slug>_thumb.jpg (1280×720)
```
Per-video working folder: `~/faceless-shorts/<slug>/` (script.json, src/shots.js, src/core/ab2d.js, fonts/, renders/, review/).

---

## 2. Architectural decisions, conventions, constraints

### Positioning (never drift)
- Gap we own: **"Quran verse + established science — sourced and honest."** Audience: English-speaking believers (and the curious) who love science and want trustworthy, shareable content.
- Series tag on frame 1 and in the title: **"Verse & Science #N"** + the topic category as subtitle (Astronomy, Geology, Physiology…).
- Signature closer (spoken + on screen): "Sources are in the description. Send this to someone who needs to see it."
- Fixed distinctive assets every video: navy starfield background, gold/yellow/cyan on navy, brand mark top-centre, white captions with ONE yellow word per chunk, the same sonic logo, the same end card, the same thumbnail template.

### Script anatomy (PLAYBOOK "The One Fix" — newest rule, overrides RUNBOOK_AYET's old 55-60 s / 4-section order)
- **PARADOX FIRST:** the verse and the science appear together in the first 5 seconds. Example shape: *"The Quran calls the spider's house the weakest of houses. But spider silk is stronger than steel. A contradiction?"* The viewer stays for the contradiction.
- Order: **paradox hook → science (facts, each on screen) → verse card (Arabic + English, read verbatim) → 1 line of reflection → CTA/closer**, last line loops back into the first.
- **Length 40-45 s** (~100-120 English words at a natural pace). Never speed the voice up; cut lines instead.
- Subscribe ask: at ~second 3 inside the hook, or not at all. End = one specific comment question + follow + closer. Like-ask mid-video only if it fits in ≤1.5 s.
- A new visual/reveal every 4-6 s, picture changes every 2-3 s, reveals land on their word (`safeWd`).
- Measure: relative retention in the first-10% window; target 0.15 → 0.40+.

### Quran accuracy — non-negotiable, beats every growth tactic
- Arabic: fetch from **two** sources (quran.com Uthmani text + a word-by-word source such as qurano.com / corpus.quran.com), compare consonants. **Never type Arabic from memory.** Show ONLY the quoted phrase. Font: **Scheherazade New** (download step in RUNBOOK_AYET §0.3).
- English: ONE fixed translation for the whole channel, quoted **verbatim**, named in the description. Default: **Saheeh International** (as shown on quran.com). Ask me once on the first run if I want a different one; then never mix.
- Reference format on screen: "Surah Al-Ankabut 29:41".
- Where scholars read a verse differently, SAY SO ("Some commentators read this as… others as…").
- No prophets, sacred figures or human faces. Symbols, nature, objects only.
- Avoid weak claims: numerology, Emoto water crystals, "scientists converted", anything about **evolution** (excluded entirely). Respect each topic's `note` in ayet_topics.json.
- Every scientific number checked with web search against **2 reliable sources**; listed in `script.json "sources"` and the description. Unconfirmed → cut.
- In the approval message, list the exact Arabic + English + reference used and ask me to verify.

### Voice
- **MALE VOICES ONLY:** Charon (deep), Fenrir, Orus, Puck (bright). Never Kore or any female voice. Rotate between videos.
- `style` = ONE audio tag like `[curious]`, `[warm]`, `[excited]` — a plain sentence gets read aloud.

### Captions
- `"upper": true`, `caps` chunks of 1-3 words, exactly ONE `*yellow` word per chunk, `{spoken}` anchor before a digit chunk (e.g. `{three thousand} *3,000 years`), `say` to override pronunciation (Arabic names).
- Caption safe zone y 1330-1630: no other text there.

### Audio
- Music bed under the voice, never louder (finish_audio.sh, level −28 for this channel), whole mix tuned to **A = 432 Hz**. Only royalty-free tracks (Pixabay licence) or the code-made "space" bed from mix.py. Never chart songs or film scores. Upload only `<slug>_final.mp4`.

### Token rules (they cost real money)
- Never read bundles/large files into chat. QA with ONE 4×4 contact sheet per render (`node tools/capture.mjs sheet review/all.jpg <duration/16> 4`); full-size looks only for the verse card and the thumbnail. Fixes are checked in one small 4×2 grid of only the changed shots. Topic list is local — don't WebFetch category pages; WebFetch only the chosen topic's URL.

### Publishing
- **Approval first, always.** Never upload anything before I say yes in chat. After yes: publish immediately (no scheduling, no send_later).
- Instagram only if META_COMPLIANCE.txt passes all lines (A content, B originality/IP, C spam/engagement-bait); max 5 hashtags, no links in captions, no engagement bait. Record `"meta_check"` in the log.
- Custom thumbnail MUST be on YouTube (rule 2026-11-28): pass `thumbnail` on upload, then verify with YouTube GET `videos?part=snippet&id=<id>&fields=items(snippet(thumbnails(maxres)))`; if `maxres` 1280×720 is missing, call `upload_video_thumbnail` once — never re-upload the video. Custom thumbnails need a phone-verified channel (youtube.com/verify).

### Thumbnail / cover (rule 2026-11-26, replaces AI-generated thumbnails)
`python3 ~/eng/thumbkit.py <slug> "HEADLINE WITH ONE *YELLOW WORD" <subject.svg|png> --glow "#1E4E8C"` → `<slug>_cover.jpg` (1080×1920, Instagram `cover_url`) + `<slug>_thumb.jpg` (1280×720, YouTube). Look: near-black navy, one soft glow in the topic colour, ONE centred flat 2D SVG icon you write for the topic (2-3 colours, no text in it), 2-5 word English headline in Poppins ExtraBold, white + exactly one yellow word (e.g. "THE *WEAKEST HOUSE?"). Same promise as the title. Look at both once before upload.

---

## 3. What is already completed and verified (on the Turkish channel)
- Full pipeline works end to end: topic → script → Gemini voice → 2D render → mix + 432 Hz → thumbkit → approval → YouTube (Zapier) + Instagram Reel with cover (Graph API via Zapier). Custom YouTube thumbnail verified working 2026-11-28.
- `ayet_topics.json`: 203 topics in 12 categories (geology 22, astronomy 20, history 19, biology 19, meteorology 18, physiology 18, cosmology 17, physics 16, zoology 15, chemistry 15, mathematics 13, embryology 11), saved 2026-11-23, evolution excluded, risky ones carry a `note`.
- Turkish videos already published (their `used_by` slugs): planetary_orbits (sun's orbit), mountains (mountains as pegs), clouds_weight (weight of clouds), fingerprints, spider_web, honey (healing), iron (iron sent down, Al-Hadid 57:25). Earlier also: lightning & nitrogen (Al-Hijr 15:22 / Qaf 50:9-11), expanding universe (Adh-Dhariyat 51:47).
  → For the ENGLISH channel these are **not** used yet — different audience. They're the proven topics: **start the English channel with the strongest of them** (spider web, iron, fingerprints, clouds' weight, expanding universe), then continue with untouched topics.
- Reference covers and finished Turkish videos are in the repo (`thumbs/ayet-*`, `videos/ayet-*`) — use them to match the look and pacing (`videos/ayet-orumcek-agi.mp4` = spider web; `videos/ayetbilim-demir.mp4` = iron).

---

## 4. Known bugs, edge cases, unfinished work (things that WILL break in English)
1. **Turkish uppercase bug:** the bundle uses `toLocaleUpperCase('tr')` (caption chunks, word captions, verse reference). In English that turns `i` into `İ` ("THİS"). After running `ayet_bundle.sh`, replace `toLocaleUpperCase('tr')` → `toLocaleUpperCase('en')` in the generated files (grep `src/` and `tools/`). Check a caption with an "i" in the contact sheet.
2. **Number format:** `toLocaleString('tr-TR')` prints `1.000`; switch to `'en-US'` (`1,000`).
3. **Brand mark:** `ab2d.js` hard-codes `'AYET & BİLİM'` in `mark()`; replace with `{{MARK}}`. Check `chip()` section labels and `cta()` text for Turkish strings ("TAKİP ET", "BEĞEN", "ABONE OL") → "FOLLOW", "LIKE", "SUBSCRIBE".
4. **Voice language:** script.json `"lang": "en"`. Gemini TTS auto-detects language from text, so the gemini path should work; the fallback `cloud` engine is hard-coded `languageCode: 'tr-TR'` / `tr-TR-Wavenet-E` → change to `en-US` and an English male voice if you ever use it. The printed syllable-rate check was tuned for Turkish (~5-6.5 syl/s); English natural pace is ~4-5.5 syl/s — judge by ear, re-run `--per-line` only if a line is clearly off.
5. **Example content:** the bundle writes the iron video (Hadîd 57/25, Turkish) as the example `src/shots.js`/script. Rewrite script.json and shots.js fully for each new video; don't leave Turkish text anywhere (grep for ş ğ ı İ ç ö ü before rendering).
6. **Length conflict:** RUNBOOK_AYET still says 120-150 words / 55-60 s and verse-in-the-middle. PLAYBOOK's newer vidIQ fix wins: paradox first, 40-45 s.
7. **Things that did NOT transfer** (tied to the old account — set up fresh, see §5): the private "Viral Video Paneli" artifact (log + music pool), Zapier connections (YouTube/Instagram connection IDs), the Google API key, vidIQ credits, the three skills (faceless-shorts, ayetbilim-publish-kit, recording-synced-shorts — I'm uploading them as zips), the scheduled tasks. The old account's music pool is private: use the code-made bed until I add royalty-free tracks to my own repo/private storage (Pixabay licence forbids re-sharing the raw MP3s publicly — keep them out of the public repo).
8. **Network allowlist:** the Gemini TTS domain `generativelanguage.googleapis.com` must be allowed (claude.ai → Settings → Capabilities → allowed domains). If the key check returns 403 "blocked", STOP and tell me — never publish a silent video.
9. **ayetbilim-publish-kit skill** is written for Turkish + a Figma thumbnail + the old vidIQ account/channel ID; for English use only its structure (keyword → titles → score) with `language: "en"`, and use thumbkit.py for the image (newer rule).
10. Verse card must be looked at full size every time (harakat, shadda, wasla, dagger alif) — Arabic shaping errors are the highest-risk bug.

---

## 5. Exact next steps (do these in order)

**First session = setup + video #1 (stop at approval):**
1. Load the skills: check that `faceless-shorts` is available (Skill tool). If not, tell me to upload `skill_faceless-shorts.zip` (and the other two) in Settings → Capabilities → Skills, and wait.
2. Ask me in ONE AskUserQuestion: channel name/handles/mark (if `{{…}}` still blank), English translation (default Saheeh International), my GitHub repo name, and my Google AI Studio API key (I'll paste it; store it with `printf '%s' "$KEY" > ~/.faceless-shorts/google_api_key`; never echo it back or commit it).
3. Check connectors: Zapier (YouTube + Instagram for Business connected to MY new channel accounts — I need to connect them in Zapier; for Instagram, the account must be a Business/Creator account linked to a Facebook Page), GitHub repo access (`add_repo` with push), vidIQ (optional). List what's missing in one message and continue with what works.
4. Create my repo structure (§1), copy the engine files into `engine/`, copy `ayet_topics.json` → `engine/ayet_topics_en.json` with all `used_by` fields removed, create empty `data/videos.json` (`[]`). Commit.
5. Download engine files to `~/eng` (§1), read RUNBOOK_AYET.txt, PLAYBOOK.txt, META_COMPLIANCE.txt, RUNBOOK.txt §5-8.
6. Verify the voice key: `curl -s -o /dev/null -w "%{http_code}" "https://generativelanguage.googleapis.com/v1beta/models?key=$KEY"` → 200.
7. Topic for video #1: **spider_web** (proven hook: "weakest of houses" vs "stronger than steel", Surah Al-Ankabut 29:41) unless I choose another. WebFetch only `https://www.miracles-of-quran.com/spider_web.html`, then verify science with 2 sources and the Arabic with 2 sources.
8. Build: `bash $SKILL/scripts/new_video.sh deep-dive <slug>` → `bash ~/eng/ayet_bundle.sh ~/faceless-shorts/<slug>` → apply English patches §4.1-4.5 → Scheherazade font → write script.json (lang "en", male voice, one style tag, `upper: true`, caps, `verse = {ref, arabic, translation, arabic_sources, translation_source}`) → `python3 tools/voice_google.py .` → write shots.js using ab2d.js components (`bg, mark, chip, glow, pill, bigNum, star, atom, bloodCell, earth, onion, verseCard, cta`; add new components in the same flat glow style).
9. QA: `SOFTWARE_GL=1 QS='&res=0.3&aa=0&shadow=256' node tools/capture.mjs check` → one 4×4 sheet → verse card full size → fix → `cues` → `python3 tools/mix.py .` → `FPS=30 … node tools/capture.mjs video renders/<slug>.mp4` → web copy (crf 26, < 15 MB) → `finish_audio.sh renders/<slug>_web.mp4 renders/<slug>_final.mp4 none -28` → final 4×4 grid + ffprobe (duration 40-45 s, audio stream present).
10. Publish kit (RUNBOOK.txt §7b in English): main keyword people actually search (e.g. "spider web quran"), 5 titles ≤ 60 chars keyword-first (pick one, vidIQ score only if credits > 40), description (hook line with keyword + verse ref, 2-3 lines, specific comment question, "👍 Like · 💬 Comment · 🔔 Subscribe 👉 @{{YT_HANDLE}}", translation name + sources, 3-5 hashtags ending #shorts), 10-15 tags ≤ 450 chars (count them), IG caption (hook, 2 value lines, question, max 5 hashtags, no links), thumbkit cover + thumb, META_COMPLIANCE check result.
11. Commit `videos/<slug>_final.mp4` (as `videos/<slug>.mp4`) + `thumbs/` to my repo **so the files survive if the workspace resets** (the repo is public — that's fine for the final video), check the raw URL with `curl -sSIL` → 200. Append the entry to `data/videos.json`, mark `used_by` in `ayet_topics_en.json`, commit.
12. SendUserFile the MP4 + cover, with: the Arabic, English translation and reference to verify, sources, the full publish kit, and: **"Did you watch it? Do you approve? If yes I'll upload to YouTube and Instagram right away."** STOP.

**After I approve (same chat):**
13. YouTube via Zapier `upload_video` (my connection): video = raw URL, thumbnail = raw `_thumb.jpg` URL, title, description, tags, `privacy_status "public"`, `category_id 27`, `made_for_kids "false"`, `notify_subscribers "true"`, `default_language "en"`, `default_audio_language "en"` → verify maxres thumbnail (§2 Publishing).
14. Instagram (only if META check passed) via Zapier Instagram for Business raw Graph API: POST `/{IG_ID}/media` {media_type REELS, video_url, cover_url = raw `_cover.jpg`, share_to_feed true, caption} → poll `status_code` every ~45 s until FINISHED → POST `/{IG_ID}/media_publish` {creation_id} → GET `?fields=permalink`. Get IG_ID once with GET `me/accounts?fields=name,instagram_business_account{id,username}`. Retry once on failure, then tell me.
15. Update `data/videos.json` (youtube URL, instagram permalink, youtube_thumbnail, meta_check), commit, send me both links.

**Later (only when I ask):** a recurring scheduled task (the Turkish channel posts every other day at 20:00 Istanbul time and waits for approval) — create it from a chat where my repo is attached, with the API key in the task prompt; weekly one-variable test logged as `"test"` in videos.json; double down on any video that beats the channel median 2×.

Start by confirming you've read this, then do step 1.
