import sys, sqlite3, json, time
from pathlib import Path
ROOT=Path('/var/home/brad/Projects/starfox-decomp-v5')
sys.path.insert(0,str(ROOT/'tools')); sys.path.insert(0,str(ROOT/'tools/mcp')); sys.path.insert(0,'/var/tmp/w_rel5')
from q import score

db=sqlite3.connect('/var/tmp/w_rel5/objscan.db')
units=sorted({(m,u) for m,u in db.execute("select distinct module,unit from allscore where ok=1 and reloc=1 and extra='[]'")})
h=sqlite3.connect('/var/tmp/w_rel5/harvest.db')
out=[]
for m,u in units:
    rows=[r[0] for r in h.execute("select path from cand where module=? and unit=?",(m,u))]
    best=None
    seen=set()
    for s in rows:
        if s in seen: continue
        seen.add(s)
        for comp in ['GC/1.3','GC/2.6']:
            for fl in (['-O4,p'],['-O4,p','-opt','noloop']):
                try:
                    r=score(m,u,s,comp,fl)
                except Exception as e:
                    continue
                if r.get('built') and r.get('ok') and r.get('reloc_equal') and r.get('extra_sections')==[]:
                    out.append({'unit':f'{m}:{u}','module':m,'src':s,'compiler':comp,'flags':fl,'pct':r.get('pct')})
                    print('EXACT',m,u,comp,' '.join(fl),s,flush=True)
                    best=True
                    break
                if r.get('pct') and (best is None or r['pct']>best): best=r['pct']
            if best is True: break
        if best is True: break
    print('--',m,u,'best',best,flush=True)
json.dump(out,open('/var/tmp/w_rel5/exact23.json','w'),indent=1)
print('exact',len(out))
