import json,sys
d=json.load(sys.stdin)
out={k:d.get(k) for k in ("size","size_equal","seq_exact","folded_exact","multiset_equal","first_structural","reloc_equal")}
ps=d.get("post_steps") or []
out["applied"]=[s["step"] for s in ps if s.get("applied")]
failed=[s["step"] for s in ps if s.get("status") not in ("ok","skipped")]
out["failed"]=failed
print(json.dumps(out))
