#!/usr/bin/env python3
# transcribe_gemini.py AUDIO.mp3 OUT.json : Turkish transcript [{s,e,t}] via Gemini (key in ~/.faceless-shorts/google_api_key).
# Timestamps are reliable only for clips up to ~90 s: transcribe a short window to get exact cut times.
import json,base64,urllib.request,urllib.error,sys,time
k=open('/root/.faceless-shorts/google_api_key').read().strip()
src,out=sys.argv[1],sys.argv[2]
audio=base64.b64encode(open(src,'rb').read()).decode()
prompt=("Bu Türkçe anlatımın tam dökümünü çıkar. Yalnızca JSON döndür: "
 '[{"s": başlangıç_saniye, "e": bitiş_saniye, "t": "cümle"}] . Her öğe bir cümle olsun, zamanlar saniye cinsinden (ondalıklı) ve sese tam uysun.')
body={"contents":[{"parts":[{"text":prompt},{"inline_data":{"mime_type":"audio/mp3","data":audio}}]}],"generationConfig":{"responseMimeType":"application/json","temperature":0}}
models=["gemini-3.5-flash","gemini-flash-latest","gemini-3.5-flash-lite","gemini-flash-lite-latest","gemini-2.5-flash-lite"]
for rnd in range(4):
  for m in models:
    try:
        r=urllib.request.urlopen(urllib.request.Request(f"https://generativelanguage.googleapis.com/v1beta/models/{m}:generateContent?key={k}",json.dumps(body).encode(),{"Content-Type":"application/json"}),timeout=300)
        segs=json.loads(json.loads(r.read())["candidates"][0]["content"]["parts"][0]["text"])
        json.dump(segs,open(out,'w'),ensure_ascii=False,indent=0); print('OK',m,len(segs)); sys.exit(0)
    except urllib.error.HTTPError as e: print(m,e.code)
    except Exception as e: print(m,'ERR',str(e)[:120])
  time.sleep(30)
sys.exit('transcription failed')
