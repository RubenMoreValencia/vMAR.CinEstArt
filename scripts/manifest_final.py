#!/usr/bin/env python3
"""Write or verify repository source/evidence SHA256 manifest; ignore only local generated outputs."""
import argparse,hashlib
from pathlib import Path
root=Path(__file__).resolve().parents[1]
def excluded(p):
 parts=p.parts
 if p.name=='SHA256SUMS' or parts[0].startswith(('build','cmake-build-')) or parts[0] in ('.git','.idea'):return True
 if any(x in ('.git','__pycache__','.pytest_cache','.Rproj.user') or x.endswith('.egg-info') for x in parts):return True
 if p.name in ('.DS_Store','.Rhistory','.RData','Makevars') or p.suffix in ('.so','.dylib','.dll','.o','.pyc'):return True
 if len(parts)>1 and parts[0]=='evidence' and any(parts[1].startswith(x) for x in ('R-20','R-B-20','R-C-20','R-D-20','R-E-20')):return True
 return False
def render():
 return ''.join(f'{hashlib.sha256((root/p).read_bytes()).hexdigest()}  ./{p.as_posix()}\n' for p in sorted((q.relative_to(root) for q in root.rglob('*') if q.is_file() and not excluded(q.relative_to(root))),key=lambda x:x.as_posix()))
p=argparse.ArgumentParser();p.add_argument('--write',action='store_true');a=p.parse_args();text=render();target=root/'SHA256SUMS'
if a.write:target.write_text(text,encoding='utf-8')
elif target.read_text(encoding='utf-8')!=text:raise SystemExit('Manifest differs: verify changes before regenerating')
print(f'{len(text.splitlines())} source/evidence files SHA256 verified' if not a.write else f'{len(text.splitlines())} files recorded')
