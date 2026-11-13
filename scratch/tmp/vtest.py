import pathlib, subprocess, sys, json
unit, src, comp, flags = sys.argv[1], sys.argv[2], sys.argv[3], sys.argv[4]
variants = json.load(open(sys.argv[5]))
base = pathlib.Path(src).read_text()
for name, (old, new) in variants.items():
    if old not in base:
        print(name, "MISS"); continue
    p = pathlib.Path(f"scratch/tmp/v_{name}.c" if src.endswith(".c") else f"scratch/tmp/v_{name}.cp")
    p.write_text(base.replace(old, new))
    r = subprocess.run([sys.executable,"scratch/tmp/lane166_drive.py",unit,str(p),comp,"--f",flags,
                        "--out",f"scratch/tmp/lane166_obj/v_{name}.o","--quiet"],capture_output=True,text=True)
    print(name, r.stdout.strip().splitlines()[-1] if r.stdout.strip() else r.stderr[-300:])
