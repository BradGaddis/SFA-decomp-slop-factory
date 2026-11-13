import re,difflib,sys
def load(p,side):
    out=[]
    for line in open(p):
        parts=line.split('|')
        if len(parts)<2: parts=[line,line]
        t=parts[side]
        m=re.match(r'\s*([0-9a-f]+):\s+(?:[0-9a-f]{2} ){4}\s*(\S+)(.*)',t)
        out.append((m.group(1),m.group(2),m.group(3).strip()) if m else (None,None,None))
    return out
L=load(sys.argv[1],0); R=load(sys.argv[1],1)
def norm(x):
    if x[1] is None: return None
    op=re.sub(r'\br\d+\b','#',x[2]); op=re.sub(r'\bf\d+\b','#',op); op=re.sub(r'\bvs\d+\b','#',op)
    return x[1]+' '+op
sm=difflib.SequenceMatcher(None,[norm(x) for x in R],[norm(x) for x in L],autojunk=False)
n=0
for tag,i1,i2,j1,j2 in sm.get_opcodes():
    if tag=='equal': continue
    print('==',tag)
    for k in range(i1,i2): print('  R',R[k][0],R[k][1],R[k][2])
    for k in range(j1,j2): print('  C',L[k][0],L[k][1],L[k][2])
