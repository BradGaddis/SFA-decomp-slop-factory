import sys, json
raw = sys.stdin.read()
try:
    d = json.loads(raw)
except Exception:
    print(raw[-1500:]); sys.exit(0)
rows = d.get("rows") or []
for r in rows:
    sz = r.get("size") or {}
    print("  %-42s %-12s size=%s/%s seq=%s fold=%s bag=%s inst=%s why=%s" % (
        " ".join(r.get("flags") or [])[:42], r.get("effective_compiler"),
        sz.get("cand"), sz.get("retail"), r.get("seq_exact"), r.get("folded_exact"),
        r.get("classes"), r.get("installable"), r.get("not_installable")))
for r in d.get("failures") or []:
    print("  FAIL", str(r.get("error"))[:300])
