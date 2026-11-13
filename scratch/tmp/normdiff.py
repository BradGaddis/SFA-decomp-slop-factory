import re,sys
def ins(p):
    out=[]
    for line in open(p,errors="replace"):
        m=re.match(r'/\*\s*[0-9A-F]{8}\s+[0-9A-F]{8}\s+([0-9A-F ]+)\*/\s*(.*)$',line)
        if m: out.append((m.group(1).strip(), m.group(2).strip()))
    return out
a=ins(sys.argv[1]); b=ins(sys.argv[2])
n=max(len(a),len(b))
print(f"cand={len(a)} retail={len(b)}")
bad=0
for i in range(n):
    x=a[i] if i<len(a) else ("--------","")
    y=b[i] if i<len(b) else ("--------","")
    mark="  " if x[0]==y[0] else "!!"
    if x[0]!=y[0]:
        bad+=1
        print(f"{mark} {i:3d} cand {x[1]:30s} | retail {y[1]:30s}")
print("word mismatches:",bad,"/",n)
