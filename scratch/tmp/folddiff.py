import re,sys
def ins(p):
    out=[]
    for line in open(p,errors="replace"):
        m=re.match(r'/\*\s*[0-9A-F]{8}\s+[0-9A-F]{8}\s+([0-9A-F ]+)\*/\s*(.*)$',line)
        if m: out.append((m.group(1).strip(), m.group(2).strip()))
    return out
def fold(s):
    s=re.sub(r'\br\d+\b','R',s)
    s=re.sub(r'\bf\d+\b','F',s)
    s=re.sub(r'\.L_?[0-9A-Fa-f]+','L',s)
    return s
a=ins(sys.argv[1]); b=ins(sys.argv[2])
n=max(len(a),len(b)); bad=0
for i in range(n):
    x=a[i] if i<len(a) else ("--------","")
    y=b[i] if i<len(b) else ("--------","")
    if fold(x[1])!=fold(y[1]):
        bad+=1
        print(f"!! {i:3d} cand {x[1]:32s} | retail {y[1]:32s}")
print("folded mismatches:",bad,"/",n)
