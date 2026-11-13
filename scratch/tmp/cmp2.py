import re,sys
def load(p,side):
    out=[]
    for line in open(p):
        parts=line.split('|')
        if len(parts)<2: parts=[line,line]
        t=parts[side]
        m=re.match(r'\s*([0-9a-f]+):\s+((?:[0-9a-f]{2} ){4})\s*(\S+)(.*)',t)
        out.append((m.group(1),m.group(2),m.group(3),m.group(4).strip()) if m else None)
    return out
L=[x for x in load(sys.argv[1],0)]
R=[x for x in load(sys.argv[1],1)]
print("lens",len(L),len(R))
def norm(x):
    if x is None: return None
    op=re.sub(r'\br\d+\b','#',x[3]); op=re.sub(r'\bf\d+\b','#',op); op=re.sub(r'\bvs\d+\b','#',op)
    return x[2]+' '+op
bad=0
for i,(a,b) in enumerate(zip(R,L)):
    if norm(a)!=norm(b):
        bad+=1
        print(f"{i} R {a[0]:>4} {a[2]:8} {a[3]}\n  C {b[0]:>4} {b[2]:8} {b[3]}")
print("mismatched",bad,"of",min(len(L),len(R)))
