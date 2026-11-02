import json,os,sys,subprocess
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
ROOT=Path('/var/home/brad/Projects/starfox-decomp-v5'); sys.path.insert(0,str(ROOT/'tools')); sys.path.insert(0,str(ROOT/'tools'/'mcp'))
os.environ.setdefault('MWCC_TMP','/var/tmp/w_seam/wibo')
import match as M
from handlers.lanes import prepare_candidate
NM=str(ROOT/'build/tools/binutils/powerpc-eabi-nm')
def binding(obj,name):
    out=subprocess.run([NM,'--defined-only',str(obj)],capture_output=True,text=True).stdout
    for line in out.splitlines():
        p=line.split()
        if len(p)>=3 and p[2]==name: return p[1]
    return ''
def one(e):
    unit=e['unit']
    r=prepare_candidate(unit,e['src'],e.get('compiler'),e.get('flags'))
    if not r.get('built'): return {'unit':unit,'ok':False,'why':'compile'}
    s=r['score']; sc_ok=bool(s.get('ok')) and s.get('pct')==100.0 and s.get('reloc_equal') and not s.get('extra_sections')
    mod=r['module']; want=binding(M.unit_paths(mod,r['unit'])['retail'],r['unit'])
    got=binding(r['obj'],r['unit'])
    bind_ok = (not want) or (not got) or (want.isupper()==got.isupper())
    return {'unit':unit,'ok':sc_ok and bind_ok,'pct':s.get('pct'),'reloc':s.get('reloc_equal'),
            'extra':s.get('extra_sections'),'want':want,'got':got,'why':s.get('why','')}
ents=json.load(open('/var/tmp/w_seam/union.json'))
with ThreadPoolExecutor(max_workers=8) as p: res=list(p.map(one,ents))
bad=[r for r in res if not r['ok']]
json.dump(res,open('/var/tmp/w_seam/verify.json','w'),indent=1)
print(json.dumps({'verified':len(res)-len(bad),'bad':len(bad),'bad_examples':bad[:10]},indent=1))
