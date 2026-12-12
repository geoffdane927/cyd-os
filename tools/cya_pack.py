#!/usr/bin/env python3
"""Build compact CYA2 bytecode apps. Usage: py tools/cya_pack.py apps/hello.asm hello.cya"""
import argparse, shlex, struct
from pathlib import Path
OPS={"end":0,"push":1,"load":2,"store":3,"add":4,"sub":5,"mul":6,"div":7,"mod":8,"eq":9,"lt":10,"gt":11,"jmp":12,"jz":13,"dup":14,"drop":15,"clear":16,"pixel":17,"line":18,"fillrect":19,"rect":20,"circle":21,"text":22,"touch":23,"wait":24,"tone":25,"random":26,"time":27}
INS=struct.Struct("<BBHi"); HEADER=struct.Struct("<4sHHIIIII")
COLORS={"black":0,"white":65535,"red":63488,"green":2016,"blue":31,"yellow":65504,"cyan":2047,"magenta":63519}
def num(s): return COLORS[s.lower()] if s.lower() in COLORS else int(s,0)
def assemble(src):
 labels={}; rows=[]; strings=bytearray()
 for raw in src.splitlines():
  line=raw.strip()
  if not line or line.startswith(";") or line.startswith("#"): continue
  if ":" in line:
   label,rest=line.split(":",1); label=label.strip()
   if label in labels: raise ValueError("duplicate label "+label)
   labels[label]=sum(3 if row[0]=="text" else 1 for row in rows); line=rest.strip()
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
  elif op in ("load","store"):
   if len(a)!=1: raise ValueError(op+" needs variable index")
   x=num(a[0])
   if not 0<=x<32: raise ValueError("variable index 0..31")
  elif op in ("jmp","jz"):
   if len(a)!=1 or a[0] not in labels: raise ValueError("unknown label "+str(a))
   imm=labels[a[0]]
  elif op=="text":
   if len(a)!=3: raise ValueError('text syntax: text X Y "message"')
   x0,y0=num(a[0]),num(a[1]); off=len(strings); strings.extend(a[2].encode("utf-8")+b"\0")
   code.extend(INS.pack(OPS["push"],0,0,x0)); code.extend(INS.pack(OPS["push"],0,0,y0)); code.extend(INS.pack(OPS[op],0,0,off)); continue
  elif a: raise ValueError(op+" takes no args")
  code.extend(INS.pack(OPS[op],x,y,imm))
 hs=HEADER.size; so=hs+len(code)
 return HEADER.pack(b"CYA2",2,hs,hs,len(code),so,len(strings),64)+code+strings
def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument("source",type=Path);p.add_argument("output",type=Path);a=p.parse_args()
 data=assemble(a.source.read_text(encoding="utf-8"));a.output.parent.mkdir(parents=True,exist_ok=True);a.output.write_bytes(data);print(f"Wrote {a.output}: {len(data)} bytes")
if __name__=="__main__": main()
