import sys; sys.path.insert(0,'tools')
from pathlib import Path
import match as M, insn_diff as D
src,obj,unit,cc=Path(sys.argv[1]),Path(sys.argv[2]),sys.argv[3],sys.argv[4]
flags=sys.argv[5:]
ok,log=M.build(src,obj,cc,flags)
print('BUILD',ok, (log[-400:] if not ok else ''))
d=D.diff(obj,M.retail_obj(unit),int(__import__('os').environ.get('N','40')))
print({k:v for k,v in d.items() if not isinstance(v,(list,dict))})
for x in d['first_differences']: print(x['offset'],'|',x['retail'],'|',x['candidate'])
