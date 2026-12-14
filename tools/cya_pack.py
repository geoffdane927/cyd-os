#!/usr/bin/env python3
"""Build compact CYA2 bytecode apps. Usage: py tools/cya_pack.py apps/hello.asm hello.cya"""
import argparse, re, shlex, struct
from pathlib import Path
OPS={"end":0,"push":1,"load":2,"store":3,"add":4,"sub":5,"mul":6,"div":7,"mod":8,"eq":9,"lt":10,"gt":11,"jmp":12,"jz":13,"dup":14,"drop":15,"clear":16,"pixel":17,"line":18,"fillrect":19,"rect":20,"circle":21,"text":22,"touch":23,"wait":24,"tone":25,"random":26,"time":27,"glyphtext":33,"fileopen":35,"fileread":36,"filewrite":37,"fileclose":38,"filesize":39,"fileseek":40,"fileexists":41,"filedelete":42,"filemkdir":43,"fileflush":44,"canvasclear":45,"canvasline":46,"canvasdraw":47,"bmpsave":48,"bmpopen":49,"keyboard":66,"gamepad":67,"mapreset":68,"mapline":69,"mapdraw":70,"mapsave":71,"mapload":72,"mode7":73,"mode7drive":74,"mode7reset":75}
INS=struct.Struct("<BBHi"); HEADER=struct.Struct("<4sHHIIIII")
COLORS={"black":0,"white":65535,"red":63488,"green":2016,"blue":31,"yellow":65504,"cyan":2047,"magenta":63519}
def num(s): return COLORS[s.lower()] if s.lower() in COLORS else int(s,0)
def assemble(src):
 speed=1600; flags=0; configured=False; rows=[]; strings=bytearray(); source=[]
 for raw in src.splitlines():
  line=raw.strip()
  if not line or line.startswith(";") or line.startswith("#"): continue
  if line.startswith("."):
   if source: raise ValueError("CYA settings must appear before the first instruction")
   parts=shlex.split(line); directive=parts[0].lower()
   if directive==".speed":
    if len(parts)!=2: raise ValueError(".speed requires an instruction budget (1..12000)")
    speed=int(parts[1],0)
    if not 1<=speed<=12000: raise ValueError("speed must be between 1 and 12000")
   elif directive==".option":
    if len(parts)!=2: raise ValueError(".option requires fastdraw or uncapped")
    option=parts[1].lower()
    if option=="fastdraw": flags|=1
    elif option=="uncapped": flags|=2
    else: raise ValueError("unknown option "+option)
   else: raise ValueError("unknown CYA setting "+directive)
   configured=True
   continue
  source.append(line)
 labels={}
 for line in source:
  match=re.match(r"^([A-Za-z_][A-Za-z0-9_]*):(?:\s*(.*))?$",line)
  if match:
   label=match.group(1)
   if label in labels: raise ValueError("duplicate label "+label)
   labels[label]=sum(3 if row[0]=="text" else 1 for row in rows)
   line=(match.group(2) or "").strip()
   if not line: continue
  a=shlex.split(line); op=a.pop(0).lower()
  if op not in OPS: raise ValueError("unknown op "+op)
  rows.append((op,a))
 code=bytearray()
 for op,a in rows:
  x=y=imm=0
  if op in ("push","clear","wait","random"):
   if len(a)!=1: raise ValueError(op+" needs one argument")
   imm=num(a[0])
  elif op=="gamepad":
   if len(a)!=2: raise ValueError("gamepad syntax: gamepad SLOT FIELD")
   x,y=num(a[0]),num(a[1])
   if x!=0: raise ValueError("this CYD-OS build supports gamepad slot 0 only")
   if not 0<=y<=18: raise ValueError("gamepad field must be 0..18")
  elif op in ("load","store"):
   if len(a)!=1: raise ValueError(op+" needs variable index")
   x=num(a[0])
   if not 0<=x<32: raise ValueError("variable index 0..31")
  elif op in ("jmp","jz"):
   if len(a)!=1 or a[0] not in labels: raise ValueError("unknown label "+str(a))
   imm=labels[a[0]]
  elif op=="canvasclear":
   if len(a)!=1: raise ValueError("canvasclear needs a color")
   imm=num(a[0])
  elif op in ("bmpsave","bmpopen","keyboard","mapsave","mapload"):
   if len(a)!=1: raise ValueError(op+' syntax: '+op+' "/path.bmp"')
   off=len(strings); strings.extend(a[0].encode("utf-8")+b"\0"); imm=off
  elif op=="fileopen":
   if len(a)!=2: raise ValueError("fileopen syntax: fileopen \"/path\" read|write|append")
   modes={"read":0,"write":1,"append":2}
   if a[1].lower() not in modes: raise ValueError("fileopen mode must be read, write, or append")
   x=modes[a[1].lower()]; off=len(strings); strings.extend(a[0].encode("utf-8")+b"\0"); imm=off
  elif op in ("fileexists","filedelete","filemkdir"):
   if len(a)!=1: raise ValueError(op+" syntax: "+op+' "/path"')
   off=len(strings); strings.extend(a[0].encode("utf-8")+b"\0"); imm=off
  elif op=="text":
   if len(a)!=3: raise ValueError('text syntax: text X Y "message"')
   x0,y0=num(a[0]),num(a[1]); off=len(strings); strings.extend(a[2].encode("utf-8")+b"\0")
   code.extend(INS.pack(OPS["push"],0,0,x0)); code.extend(INS.pack(OPS["push"],0,0,y0)); code.extend(INS.pack(OPS[op],0,0,off)); continue
  elif a: raise ValueError(op+" takes no args")
  code.extend(INS.pack(OPS[op],x,y,imm))
 if len(code)>32768: raise ValueError("code exceeds 32768-byte runtime limit")
 if len(strings)>8192: raise ValueError("string pool exceeds 8192-byte runtime limit")
 if configured:
  hs=36; so=hs+len(code)
  return struct.pack("<4sHHIIIIIII",b"CYA2",3,hs,hs,len(code),so,len(strings),64,speed,flags)+code+strings
 hs=HEADER.size; so=hs+len(code)
 return HEADER.pack(b"CYA2",2,hs,hs,len(code),so,len(strings),64)+code+strings
def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument("source",type=Path);p.add_argument("output",type=Path);a=p.parse_args()
 data=assemble(a.source.read_text(encoding="utf-8"));a.output.parent.mkdir(parents=True,exist_ok=True);a.output.write_bytes(data);print(f"Wrote {a.output}: {len(data)} bytes")
if __name__=="__main__": main()
