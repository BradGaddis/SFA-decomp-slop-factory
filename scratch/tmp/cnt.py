import re,sys
def load(p,side):
    out=[]
    for line in open(p):
        parts=line.split('|')
        if len(parts)<2: parts=[line,line]
        t=parts[side]
        m=re.match(r'\s*([0-9a-f]+):\s+((?:[0-9a-f]{2} ){4})\s*(\S+)(.*)',t)
        out.append((m.group(1),m.group(3),m.group(4).strip()) if m else None)
    return out
L=load(sys.argv[1],0); R=load(sys.argv[1],1)
def norm(x):
    if x is None: return None
    op=re.sub(r'\br\d+\b','#',x[2]); op=re.sub(r'\bf\d+\b','#',op); op=re.sub(r'\bvs\d+\b','#',op)
    return x[1]+' '+op
n=0
for a,b in zip(R,L):
    if norm(a)!=norm(b): n+=1
print(f"mismatched {n} of {min(len(L),len(R))} (len {len(L)},{len(R)})")
