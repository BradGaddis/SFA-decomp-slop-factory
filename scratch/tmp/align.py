import re,sys,difflib
def load(p,side):
    out=[]
    for line in open(p):
        parts=line.split('|')
        if len(parts)<2: parts=[line,line]
        t=parts[side]
        m=re.match(r'\s*([0-9a-f]+):\s+((?:[0-9a-f]{2} ){4})\s*(\S+)(.*)',t)
        out.append((m.group(1),m.group(3),m.group(4).strip()) if m else None)
    return out
L=[x for x in load(sys.argv[1],0) if x]
R=[x for x in load(sys.argv[1],1) if x]
def norm(x):
    op=re.sub(r'\br\d+\b','#',x[2]); op=re.sub(r'\bf\d+\b','#',op); op=re.sub(r'\bvs\d+\b','#',op)
    return x[1]+' '+op
a=[norm(x) for x in R]; b=[norm(x) for x in L]
sm=difflib.SequenceMatcher(None,a,b,autojunk=False)
same=sum(i2-i1 for t,i1,i2,j1,j2 in sm.get_opcodes() if t=='equal')
blocks=[t for t,*_ in sm.get_opcodes() if t!='equal']
print(f"aligned_equal {same}/{len(a)}  chunks {len(blocks)}")
