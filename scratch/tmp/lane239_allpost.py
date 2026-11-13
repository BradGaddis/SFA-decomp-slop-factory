import json, subprocess, sys

UNITS = [
    ("main:fn_801E4B4C", "scratch/cand/auto_032927/main/3dee6abb6b1c.c", "GC/2.6", "-O4,p"),
    ("m4:fn_8_183C0", "scratch/cand/auto_153156/m4/7c25c65d20e3.c", "GC/1.3", "-O4,p -sdata 0 -sdata2 0"),
    ("m4:fn_8_4DA48", "scratch/cand/full1/m4/fn_8_4DA48.no-andor.fixed.c", "GC/1.3", "-O4,p -sdata 0 -sdata2 0"),
    ("main:auto_fn_80082DA0_text", "scratch/cand/lane_prep_055711/main/d1a04081ddc5.c", "GC/2.6", "-O4,p -Cpp_exceptions on"),
    ("main:auto_fn_80123238_text", "scratch/cand/lane_prep_055711/main/75aa075bc915.c", "GC/2.6", "-O4,p -Cpp_exceptions on"),
    ("main:fn_8019FF04", "scratch/cand/auto_143621/main/7cd5658209ce.c", "GC/2.6", "-O4,p"),
    ("main:auto_fn_80040898_text", "scratch/cand/auto_211610/main/d589ec8663a0.c", "GC/2.6", "-O4,p -Cpp_exceptions on"),
    ("main:auto_fn_80129CDC_text", "scratch/cand/lane_prep_055711/main/75fe6e396b29.cp", "GC/2.6", "-O4,p -Cpp_exceptions on"),
    ("main:fn_80196C84", "scratch/cand/lane_prep_055711/main/d5b5524c4d.c", "GC/2.6", "-O4,p"),
    ("main:auto_fn_8009D228_text", "scratch/cand/lane_prep_055711/main/77fb27a6aeab.c", "GC/2.6", "-O4,p -Cpp_exceptions on"),
    ("m4:fn_8_4D73C", "scratch/cand/full1/m4/fn_8_4D73C.no-andor.fixed.c", "GC/1.3", "-O4,p -sdata 0 -sdata2 0"),
    ("m5:fn_9_F18", "scratch/cand/auto_032927/m5/4377137e5bc7.c", "GC/1.3", "-O4,p -sdata 0 -sdata2 0"),
    ("main:fn_801FF45C", "scratch/cand/lane_prep_055711/main/47b55383635e.c", "GC/2.6", "-O4,p"),
]

out = []
for unit, src, cc, fl in UNITS:
    try:
        p = subprocess.run([sys.executable, "tools/post_chain.py", unit, "--src", src,
                            "--compiler", cc, "--flags", fl, "--post", "all"],
                           capture_output=True, text=True, timeout=600)
        d = json.loads(p.stdout)
    except Exception as e:
        out.append({"unit": unit, "err": str(e)[:200]})
        continue
    out.append({
        "unit": unit,
        "src": src.split("/")[-1],
        "before_seq": d.get("before_seq_exact"),
        "after_seq": d.get("after_seq_exact"),
        "after_folded": d.get("after_folded_exact"),
        "after_ok": d.get("after_ok"),
        "size": d.get("after_size"),
        "applied": d.get("applied_fixers"),
        "refused": d.get("refused_fixers"),
    })
print(json.dumps(out, indent=1))
