import json, subprocess, sys
pairs = [
 ("main:fn_8019436C","scratch/work/w_lane253/fn_8019436C_ok.c"),
 ("main:fn_8015EE30","scratch/work/w_lane253/fn_8015EE30_ok.c"),
 ("main:auto_03_80126758_text","scratch/work/w_lane253/auto03_b.c"),
 ("m8:fn_11_42CB0","scratch/work/w_lane253/fc4d109f11.c"),
 ("main:auto_fn_80069954_text","scratch/work/w_lane253/8cc2fb9def.c"),
 ("main:fn_801B834C","scratch/work/w_lane253/09764dd02d.c"),
 ("main:auto_fn_800D5E48_text","scratch/work/w_lane253/efaaf50688.c"),
 ("main:fn_8018B9E8","scratch/work/w_lane253/b6ccdcb085.c"),
 ("main:auto_fn_80118B0C_text","scratch/work/w_lane253/358951fba6.c"),
 ("main:fn_80166950","scratch/work/w_lane253/4a5d3ffd1a.c"),
 ("m2:fn_6_276C","scratch/work/w_lane253/5307b60ccf.c"),
 ("main:auto_fn_8006900C_text","scratch/work/w_lane253/04df39d321.c"),
 ("m8:fn_11_1EA9C","scratch/work/w_lane253/4a56743256.c"),
 ("main:auto_fn_80029178_text","scratch/work/w_lane253/f3eb316fd4.c"),
 ("main:auto_fn_8011AAB4_text","scratch/work/w_lane253/7682d2e0e5.cp"),
]
comps=["GC/1.2.5n","GC/2.0","GC/2.6","GC/3.0a3"]
flagsets=["-O4,p -Cpp_exceptions off","-O2,p -Cpp_exceptions off"]
out=[]
for unit,src in pairs:
    best=None
    for c in comps:
        for f in flagsets:
            try:
                r=subprocess.run(["python3","tools/insn_diff.py","--unit",unit,"--source",src,"--compiler",c,"--flags"]+f.split(),capture_output=True,text=True,timeout=120)
                d=json.loads(r.stdout)
            except Exception as e:
                continue
            row=(d["size_match"], d["difference_count"], d["candidate_bytes"], c, f)
            out.append({"unit":unit,"c":c,"f":f,"sm":d["size_match"],"diff":d["difference_count"],"cb":d["candidate_bytes"],"rb":d["retail_bytes"]})
            if best is None or (row[0], -row[1]) > (best[0], -best[1]): best=row
    print(unit, best, flush=True)
json.dump(out, open("scratch/tmp/lane253_sweep.json","w"), indent=1)
