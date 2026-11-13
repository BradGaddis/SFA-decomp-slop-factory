import subprocess,json,sys
rows=[
 ("main:fn_80176D58","scratch/work/w_brief/fn_80176D58/5d02530b9b.c","GC/2.6","-O4,p -sdata 0 -sdata2 0 -opt nocse -Cpp_exceptions off"),
 ("mb05:fn_17_370C","scratch/work/w_lane256/c_17_370C_surv.c","GC/1.3","-O4,p -sdata 0 -sdata2 0 -Cpp_exceptions off"),
 ("main:fn_80170E7C","scratch/work/w_brief/fn_80170E7C/0349fa2fd4.cp","GC/2.6","-O4,p -Cpp_exceptions off"),
 ("m8:fn_11_3E04C","scratch/work/w_brief/fn_11_3E04C/f4612e415e.c","GC/1.2.5n","-O4,p -opt nocse -sdata 0 -sdata2 0 -Cpp_exceptions off"),
 ("main:auto_fn_800C71EC_text","scratch/work/w_brief/auto_fn_800C71EC_text/b98e47e296.c","GC/2.6","-O3,p -Cpp_exceptions on"),
 ("main:auto_fn_80070CBC_text","scratch/work/w_brief/auto_fn_80070CBC_text/cbd46cf057.c","GC/3.0a3","-O4,p -sdata 0 -sdata2 0 -opt nocse -Cpp_exceptions on"),
 ("main:auto_fn_8010EF00_text","scratch/work/w_brief/auto_fn_8010EF00_text/8e31e9f6be.c","GC/1.0","-O1,p -Cpp_exceptions on"),
 ("main:auto_fn_801196B0_text","scratch/work/w_brief/auto_fn_801196B0_text/6d8d9a489c.c","GC/2.6","-O4,p -opt nocse -Cpp_exceptions on"),
 ("m9:fn_12_A350","scratch/work/w_brief/fn_12_A350/be10cf856b.c","GC/1.3.2","-O4,s -sdata 0 -sdata2 0 -Cpp_exceptions off"),
 ("m8:fn_11_FB70","scratch/work/w_brief/fn_11_FB70/1c5e4a8961.c","GC/3.0a5.2","-O4,s -sdata 0 -sdata2 0 -Cpp_exceptions off"),
]
for unit,src,cc,fl in rows:
    for post in ("","all"):
        out=subprocess.run(['python3','tools/body_report.py',unit,'--src',src,'--compiler',cc,'--flags',fl,'--post',post,'--fields','size_equal,size,seq_exact,folded_exact'],capture_output=True,text=True)
        try:
            d=json.loads(out.stdout)
            print(f"{unit:32s} post={post or '-':4s} sz={d.get('size',{}).get('cand')}/{d.get('size',{}).get('retail')} eq={d.get('size_equal')} seq={d.get('seq_exact')} fold={d.get('folded_exact')}")
        except Exception:
            print(unit,post,"FAIL",(out.stdout or out.stderr)[:200])
