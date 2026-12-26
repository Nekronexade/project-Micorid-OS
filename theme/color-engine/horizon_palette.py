#!/usr/bin/env python3
"""User-scoped Micorid Horizon palette generation and KDE colour-scheme writer."""
from __future__ import annotations
import argparse, colorsys, json, re, shutil, subprocess, sys
from pathlib import Path

CONFIG = Path.home() / ".config/micorid-horizon/colors.json"
USER_SCHEMES = Path.home() / ".local/share/color-schemes"
SCHEME_NAME = "Micorid-Horizon-User"
PRESETS = {"midnight-aurora":"#55D8C8","warm-pearl":"#C58B55","copper-night":"#D9A675","ocean-glass":"#4E91C4","violet-dusk":"#A99AD8"}
BASE_SCHEMES = (Path("/usr/share/color-schemes/Micorid-Horizon-Dark.colors"), Path(__file__).resolve().parents[1] / "source/color-schemes/Micorid-Horizon-Dark.colors")

def clamp(v): return max(0, min(255, round(v)))
def rgb(value):
    value=value.strip().lstrip("#")
    if not re.fullmatch(r"[0-9a-fA-F]{6}", value): raise ValueError("Accent must be a six-digit hexadecimal colour, for example #55D8C8.")
    return tuple(int(value[i:i+2],16) for i in (0,2,4))
def hx(value): return "#{:02X}{:02X}{:02X}".format(*value)
def mix(a,b,t): return tuple(clamp(x*(1-t)+y*t) for x,y in zip(a,b))
def luminance(color):
    c=[v/255 for v in color]
    c=[v/12.92 if v<=0.04045 else ((v+0.055)/1.055)**2.4 for v in c]
    return .2126*c[0]+.7152*c[1]+.0722*c[2]
def contrast(a,b):
    x,y=sorted((luminance(a),luminance(b)),reverse=True)
    return (x+.05)/(y+.05)
def readable_foreground(bg):
    dark,light=(9,25,30),(255,255,255)
    return light if contrast(bg,light)>=contrast(bg,dark) else dark

def derive_palette(accent_hex, dark=True):
    accent=rgb(accent_hex)
    h,s,v=colorsys.rgb_to_hsv(*(c/255 for c in accent))
    accent=tuple(clamp(c*min(1.0,.82/max(v,.01))) for c in accent)
    if s<.22: accent=tuple(clamp(c*.72+t*.28) for c,t in zip(accent,(35,160,150)))
    hover=mix(accent,(255,255,255) if dark else (0,0,0),.16)
    pressed=mix(accent,(0,0,0),.16)
    roles={
      "canvas":(11,20,32) if dark else (245,243,238),
      "surface":(18,30,43) if dark else (255,254,250),
      "raised":(27,42,56) if dark else (255,255,255),
      "text":(244,242,234) if dark else (32,43,51),
      "secondary_text":(193,205,208) if dark else (78,96,103),
      "border":(52,74,85) if dark else (212,217,213),
      "accent":accent,"accent_hover":hover,"accent_pressed":pressed,"on_accent":readable_foreground(accent),
      "positive":(138,210,160) if dark else (36,107,67),"caution":(235,199,119) if dark else (118,82,11),
      "negative":(242,141,136) if dark else (166,50,42),"information":(141,187,232) if dark else (40,93,145)}
    return {k:hx(v) for k,v in roles.items()}

def extract_wallpaper_accent(image):
    magick=shutil.which("magick")
    if not magick: raise RuntimeError("ImageMagick 7 (magick) is required for wallpaper extraction.")
    image=Path(image)
    if not image.is_file(): raise FileNotFoundError(f"Wallpaper not found: {image}")
    cmd=[magick,str(image),"-auto-orient","-resize","64x64!","-colors","16","-format","%c","histogram:info:-"]
    result=subprocess.run(cmd,capture_output=True,text=True,check=False)
    if result.returncode: raise RuntimeError(result.stderr.strip() or "ImageMagick could not read this wallpaper.")
    candidates=[]
    for line in result.stdout.splitlines():
        count=re.search(r"^\s*(\d+):",line); channels=re.search(r"\(\s*(\d+)\s*,\s*(\d+)\s*,\s*(\d+)",line)
        if not count or not channels: continue
        color=tuple(int(channels.group(i)) for i in (1,2,3))
        h,s,v=colorsys.rgb_to_hsv(*(c/255 for c in color))
        if .12<v<.94 and s>.18: candidates.append((int(count.group(1)),color))
    if not candidates: raise RuntimeError("No suitable accent colour found; use a preset or choose a manual colour.")
    return hx(max(candidates,key=lambda item:item[0])[1])

def load_state():
    try:
        state=json.loads(CONFIG.read_text(encoding="utf-8"))
        if not isinstance(state,dict): raise ValueError("Configuration root must be an object.")
        return state
    except FileNotFoundError: return {"mode":"default","accent":PRESETS["midnight-aurora"],"auto_update":False}
    except (json.JSONDecodeError,ValueError): raise RuntimeError(f"Configuration is invalid: {CONFIG}. Back it up and repair the JSON before continuing.")
def save_state(state):
    CONFIG.parent.mkdir(parents=True,exist_ok=True); CONFIG.parent.chmod(0o700)
    tmp=CONFIG.with_suffix(".json.tmp"); tmp.write_text(json.dumps(state,indent=2)+"\n",encoding="utf-8")
    tmp.chmod(0o600); tmp.replace(CONFIG)
def make_scheme(palette,base_path=None):
    base_path=base_path or next((p for p in BASE_SCHEMES if p.is_file()),None)
    if base_path is None: raise FileNotFoundError("Micorid Horizon Dark colour scheme template is missing.")
    replacements={"DecorationFocus":palette["accent"],"DecorationHover":palette["accent_hover"],"ForegroundActive":palette["accent"],"ForegroundLink":palette["accent"],"BackgroundNormal":palette["surface"],"BackgroundAlternate":palette["raised"],"ForegroundNormal":palette["text"],"ForegroundInactive":palette["secondary_text"]}
    selection_accent=",".join(map(str,rgb(palette["accent"])))
    selection_pressed=",".join(map(str,rgb(palette["accent_pressed"])))
    lines=[]; section=""
    for line in base_path.read_text(encoding="utf-8").splitlines():
        if line.startswith("["): section=line
        if "=" in line and not line.lstrip().startswith("#"):
            key,value=line.split("=",1)
            if section=="[Colors:Selection]" and key=="BackgroundNormal": line=f"{key}={selection_accent}"
            elif section=="[Colors:Selection]" and key=="BackgroundAlternate": line=f"{key}={selection_pressed}"
            elif key in replacements: line=f"{key}={','.join(map(str,rgb(replacements[key])))}"
            if section=="[General]" and key=="ColorScheme": line=f"ColorScheme={SCHEME_NAME}"
            if section=="[General]" and key=="Name": line="Name=Micorid Horizon User Palette"
        lines.append(line)
    selected=rgb(palette["accent"]); on=','.join(map(str,readable_foreground(selected)))
    inside=False
    for i,line in enumerate(lines):
        if line.startswith("["): inside=line=="[Colors:Selection]"
        elif inside and line.startswith("Foreground"): lines[i]=line.split("=",1)[0]+"="+on
    return "\n".join(lines)+"\n"
def write_scheme(palette):
    USER_SCHEMES.mkdir(parents=True,exist_ok=True)
    path=USER_SCHEMES/f"{SCHEME_NAME}.colors"; tmp=path.with_suffix(".colors.tmp")
    tmp.write_text(make_scheme(palette),encoding="utf-8"); tmp.replace(path); return path
def apply_palette(palette):
    path=write_scheme(palette); command=shutil.which("plasma-apply-colorscheme")
    if not command: raise RuntimeError(f"Palette was saved to {path}, but plasma-apply-colorscheme is unavailable.")
    result=subprocess.run([command,SCHEME_NAME],capture_output=True,text=True,check=False)
    if result.returncode: raise RuntimeError(result.stderr.strip() or result.stdout.strip() or "KDE did not apply the generated colour scheme.")
def wallpaper_update_allowed(state):
    """Only wallpaper mode with the explicit toggle may react to wallpaper changes."""
    return state.get("mode")=="wallpaper" and bool(state.get("auto_update",False))

def palette_for(state,wallpaper=None,accent=None):
    mode=state.get("mode","default")
    if accent: source=accent
    elif wallpaper or mode=="wallpaper":
        wallpaper=wallpaper or state.get("wallpaper")
        if not wallpaper: raise ValueError("Wallpaper mode needs --wallpaper PATH for the first extraction.")
        source=extract_wallpaper_accent(wallpaper)
    elif mode in ("preset","manual"): source=state.get("accent",PRESETS["midnight-aurora"])
    else: source=PRESETS["midnight-aurora"]
    return derive_palette(source,dark=True)

def main(argv=None):
    parser=argparse.ArgumentParser(description=__doc__); sub=parser.add_subparsers(dest="command",required=True)
    for name in ("preview","apply"):
        p=sub.add_parser(name); p.add_argument("--wallpaper",type=Path); p.add_argument("--accent")
    p=sub.add_parser("preset"); p.add_argument("name",choices=sorted(PRESETS))
    p=sub.add_parser("manual"); p.add_argument("accent")
    p=sub.add_parser("mode"); p.add_argument("name",choices=("default","wallpaper","manual","preset"))
    p=sub.add_parser("auto-update"); p.add_argument("value",choices=("on","off"))
    p=sub.add_parser("wallpaper-changed"); p.add_argument("path",type=Path)
    sub.add_parser("status")
    sub.add_parser("presets")
    args=parser.parse_args(argv)
    try:
        if args.command=="presets": print(json.dumps(PRESETS,indent=2)); return 0
        state=load_state()
        if args.command=="status": print(json.dumps(state,indent=2)); return 0
        if args.command=="mode": state["mode"]=args.name; save_state(state); print(f"Palette source set to {args.name}."); return 0
        if args.command=="auto-update":
            state["auto_update"]=args.value=="on"; save_state(state); print(f"Wallpaper auto-update preference: {args.value}.")
            if args.value=="on": print("A Plasma wallpaper-change integration hook is still required to trigger updates.")
            return 0
        if args.command=="preset": state.update(mode="preset",accent=PRESETS[args.name],preset=args.name); save_state(state)
        elif args.command=="manual":
            state.update(mode="manual",accent=hx(rgb(args.accent))); save_state(state)
        elif args.command=="wallpaper-changed":
            if state.get("mode")!="wallpaper":
                print("Wallpaper update ignored because the selected palette source is not wallpaper.")
                return 0
            state["wallpaper"]=str(args.path)
            if not wallpaper_update_allowed(state):
                save_state(state); print("Auto-update is off; wallpaper was recorded but the palette was not changed."); return 0
            palette=palette_for(state,wallpaper=args.path); apply_palette(palette); state["accent"]=palette["accent"]; save_state(state)
            print("Wallpaper-derived palette applied."); return 0
        palette=palette_for(state,wallpaper=getattr(args,"wallpaper",None),accent=getattr(args,"accent",None))
        if args.command=="preview": print(json.dumps(palette,indent=2)); return 0
        apply_palette(palette); state["accent"]=palette["accent"]
        if getattr(args,"wallpaper",None): state["wallpaper"]=str(args.wallpaper)
        save_state(state); print(f"Applied user-scoped Micorid Horizon palette: {SCHEME_NAME}"); return 0
    except (OSError,ValueError,RuntimeError) as exc:
        print(f"horizon-palette: {exc}",file=sys.stderr); return 1
if __name__=="__main__": raise SystemExit(main())
