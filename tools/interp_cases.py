#!/usr/bin/env python3
"""Interpreter-family (bit-stream -> 64 float coefficients) case-table extractor and C emitter.

Three units in `main` share one function shape:  fn_801BE2FC (0x4498), fn_801C2794
(0x4230), fn_801C69C4 (0x4208).  Each is a 256-entry `switch` on the next 8 bits of
a 32-bit bit-reader; every case consumes a fixed number of bits and emits one or two
dequantised coefficients into a 64-float block.

The per-case variation is tiny and fully described by a table:

    op -> (body address, terminator, bit count, [(table offset, multiplier, sign), ...])

so this tool reads the byte table straight out of the shipped DOL
(`tools/jumptable.py` owns the DOL reader), segments the retail `.text` of the split
object into case bodies, derives that table, and can regenerate the C source from it.

    python3 tools/interp_cases.py --unit main:fn_801BE2FC              # dump the table
    python3 tools/interp_cases.py --unit main:fn_801BE2FC --emit out.c # write the source
    python3 tools/interp_cases.py --unit main:fn_801BE2FC --store      # record in project.db

`--store` writes to `interp_case` in scratch/data/project.db (one row per opcode) and a
`metric` row with the achieved instruction-count agreement.
"""
import re, sys, subprocess
from pathlib import Path
ROOT = Path('/var/home/brad/Projects/starfox-decomp-v5')
OD = ROOT/'build/tools/binutils/powerpc-eabi-objdump'

def listing(unit):
    return listing_obj(ROOT/f'build/GF7E01/obj/{unit}.o')

def listing_obj(obj):
    out = subprocess.run([str(OD),'-d','-r',str(obj)],
                         capture_output=True,text=True).stdout
    ins=[]
    for line in out.splitlines():
        parts=line.split('\t')
        m=re.match(r'\s*([0-9a-f]+):$',parts[0]) if parts else None
        if m and len(parts)>=3 and not parts[1].strip().startswith('R_PPC'):
            body=' '.join(x.strip() for x in parts[2:]).split(None,1)
            ins.append({'off':int(m.group(1),16),'mn':body[0],'ops':body[1] if len(body)>1 else ''})
    return ins

def regs(ops): return [x.strip() for x in ops.split(',')]
MEM=re.compile(r'(-?(?:0x[0-9a-f]+|\d+))?\s*\((\w+)\)')
def num(s):
    s=s.strip()
    return int(s,16) if '0x' in s else int(s)

def table(unit, base):
    ins=listing(unit)
    nreg='r9'
    for x in ins[:24]:
        m=re.match(r'(r\d+),8\(r3\)$', x['ops'])
        if x['mn']=='lwz' and m: nreg=m.group(1); break
    sys.path.insert(0,str(ROOT/'tools'))
    import jumptable as J
    syms=J.symbols(ROOT/'config/GF7E01/symbols.txt')
    out=subprocess.run([str(OD),'-r',str(ROOT/f'build/GF7E01/obj/{unit}.o')],capture_output=True,text=True).stdout
    jt=re.search(r'jumptable_\w+',out).group(0)
    sec,addr,size=syms[jt]
    words=J.Dol().words(addr,256)
    tab=[w-base for w in words]
    tgts=sorted(set(tab))
    end=ins[-1]['off']+4
    raw={}
    for i,t in enumerate(tgts):
        e=tgts[i+1] if i+1<len(tgts) else end
        raw[t]=[x for x in ins if t<=x['off']<e]
        if i+1==len(tgts):
            # the last body runs into the shared epilogue; cut it at the
            # reader write-back (stw x,0(r3) followed by stw x,4(r3)).
            cut=[k for k,x in enumerate(raw[t])
                 if x['mn']=='stw' and x['ops'].endswith(',0(r3)')
                 and k+1<len(raw[t]) and raw[t][k+1]['mn']=='stw'
                 and raw[t][k+1]['ops'].endswith(',4(r3)')]
            if cut: raw[t]=raw[t][:cut[0]]
    res={}
    for t in tgts:
        ptr=0; notes=[]; cur=None; nbits=None; term=None; mulreg=None
        for x in raw[t]:
            mn,ops=x['mn'],x['ops']; r=regs(ops) if ops else []
            if mn in ('lbzu','lbz') and len(r)==2:
                m=MEM.match(r[1])
                off=ptr+(num(m.group(1)) if m.group(1) else 0)
                if mn=='lbzu': ptr=off
                cur={'off':off,'upd':mn=='lbzu'}; notes.append(cur)
            if mn=='addi' and len(r)==3 and r[0]==nreg and r[1]==nreg and num(r[2])>0 and nbits is None:
                nbits=num(r[2])
            # obj->mul is reloaded per note; the note's k is the constant it is
            # scaled by before the table byte is applied.  mwcc picks `mulli`
            # for most k but `slwi` for powers of two (fn_801C2794 op 8: k=4).
            if mn=='lwz' and len(r)==2 and r[1]=='36(r4)':
                mulreg=r[0]
            if mn=='mulli' and cur and len(r)==3 and r[1]==mulreg:
                cur['mul']=num(r[2])
            if mn=='slwi' and cur and len(r)==3 and r[1]==mulreg:
                cur['mul']=1<<num(r[2])
            if mn=='neg' and cur: cur['neg']=1
            if mn=='b' and r: term=r[0]
        res[t]={'notes':notes,'nbits':nbits,'term':term,'ins':raw[t]}
    from collections import OrderedDict
    g=OrderedDict()
    for i,t in enumerate(tab):
        g.setdefault(t,{'ops':[],**res[t]})['ops'].append(i)
    return g, words


def cand_targets(obj):
    """Body offsets of a candidate object's own 256-entry switch table."""
    out = subprocess.run([str(ROOT/'build/tools/binutils/powerpc-eabi-readelf'),'-rW',str(obj)],
                         capture_output=True,text=True).stdout
    sec=None; t={}
    for line in out.splitlines():
        if 'Relocation section' in line:
            sec='.data' if "'.data'" in line or "'.rela.data'" in line else None; continue
        if sec=='.data':
            m=re.match(r'([0-9a-f]{8})\s+\S+\s+R_PPC_(?:ADDR32|REL32)\s+\S+\s+\S+ \+ ([0-9a-f]+)$',line)
            if m: t[int(m.group(1),16)//4]=int(m.group(2),16)
    return [t[i] for i in range(256)] if len(t)>=256 else None


def cand_bodies(obj):
    """op -> (target, [instructions]) for a candidate object (its own table)."""
    tab=cand_targets(obj)
    if tab is None: return None
    ins=listing_obj(obj)
    end=ins[-1]['off']+4
    tg=sorted(set(tab))
    spans={}
    for i,t in enumerate(tg):
        e=tg[i+1] if i+1<len(tg) else end
        spans[t]=[x for x in ins if t<=x['off']<e]
    # the last body runs into the shared epilogue on the candidate side too
    last=tg[-1]; body=spans[last]
    cut=[k for k,x in enumerate(body)
         if x['mn']=='stw' and x['ops'].endswith(',0(r3)')
         and k+1<len(body) and body[k+1]['mn']=='stw'
         and body[k+1]['ops'].endswith(',4(r3)')]
    if cut:
        spans[last]=body[:cut[0]]
    return tab, spans


def base_addr(unit):
    sys.path.insert(0, str(ROOT / "tools"))
    import jumptable as J
    return J.symbols(ROOT / "config" / "GF7E01" / "symbols.txt")[unit][1]


def compare(unit, base, cand, store_rows=False, quiet=False):
    """Per-body word counts, retail vs candidate; the residual, not prose."""
    g, words = table(unit, base)
    cb = cand_bodies(cand)
    if cb is None:
        print("candidate has no 256-entry switch table")
        return None
    ctab, cspans = cb
    rows=[]; exact=0; tot_r=tot_c=0
    for t,b in g.items():
        ct = ctab[b['ops'][0]]
        rn, cn = len(b['ins']), len(cspans.get(ct,[]))
        tot_r += rn; tot_c += cn
        if rn==cn: exact+=1
        rows.append((b['ops'], rn, cn, cn-rn))
        if not quiet:
            print("op %-16s retail %3d  cand %3d  d=%+d" % (
                ','.join(str(o) for o in b['ops']), rn, cn, cn-rn))
    if not quiet:
        print("bodies exact %d/%d   words retail %d cand %d d=%+d" %
              (exact, len(rows), tot_r, tot_c, tot_c-tot_r))
    if store_rows:
        con=sqlite3.connect(DB)
        con.execute("""CREATE TABLE IF NOT EXISTS interp_body (
            unit TEXT NOT NULL, first_op INTEGER NOT NULL, ops TEXT,
            retail_words INTEGER, cand_words INTEGER, delta INTEGER,
            ts REAL,
            PRIMARY KEY (unit, first_op))""")
        import time
        con.execute("DELETE FROM interp_body WHERE unit = ?", (unit,))
        con.executemany("INSERT INTO interp_body VALUES (?,?,?,?,?,?,?)",
                        [(unit, r[0][0], ','.join(str(o) for o in r[0]),
                          r[1], r[2], r[3], time.time()) for r in rows])
        con.commit()
        if not quiet:
            print("stored %d body residuals for %s" % (len(rows), unit))
    return rows


def dump_body(unit, op, base):
    g, words = table(unit, base)
    for t,b in g.items():
        if op in b['ops']:
            print("op %d  body 0x%08X  bits=%s  term=%s  ops=%s" % (
                op, words[b['ops'][0]], b['nbits'], b['term'], b['ops']))
            for x in b['ins']:
                print("  %04x: %-8s %s" % (x['off'], x['mn'], x['ops']))
            return b
    print("op %d not found" % op)

def simple_case(b, brk):
    out=[]
    ptr=0
    for n in b['notes']:
        off=n['off']
        if n['upd']:
            d=off-ptr
            expr = '*++p' if d==1 else f'*(p += {d})'
            ptr=off
        else:
            expr = f'p[{off-ptr}]'
        s = 'N' if n.get('neg') else 'P'
        out.append(f'            NOTE_{s}({expr}, {n.get("mul",1)});')
    out.append(f'            SKIP({b["nbits"] if b["nbits"] is not None else 0});')
    out.append('            goto out;' if brk else '            break;')
    return out

SPECIAL = {
0: r'''            w2 = w << 1;
            if ((w2 >> 24) != 0) {
                obj->bits = 0xE;
                x = w2 >> 19;
                e = ctx->t3[x >> 1];
            } else if (w2 & 0x800000) {
                obj->bits = 0xF;
                x = (w2 >> 13) & 0x1F;
                e = ctx->t4[x >> 1];
            } else if (w2 & 0x400000) {
                obj->bits = 0x10;
                x = (w2 >> 12) & 0x1F;
                e = ctx->t5[x >> 1];
            } else {
                obj->bits = 0x11;
                x = (w2 >> 11) & 0x1F;
                e = ctx->t6[x >> 1];
            }
            obj->op = e & 0xFF;
            obj->val = (s8)(e >> 8);
            obj->sgn = x & 1;
            TAIL();''',
1: r'''            obj->bits = 0xD;
            e = ctx->t2[(w2 >> 20) & 0x7FF];
            obj->op = e & 0xFF;
            obj->val = (s8)((u32)e >> 8);
            obj->sgn = (w2 >> 19) & 1;
            TAIL();''',
2: r'''            obj->bits = 0xB;
            e = ctx->t1[(w2 >> 22) & 0x1FF];
            obj->op = e & 0xFF;
            obj->val = (s8)((u32)e >> 8);
            obj->sgn = (w2 >> 21) & 1;
            TAIL();''',
4: r'''            ESCAPE(w >> 10);
            TAIL();''',
32: r'''            w2 = w << 1;
            sym = w2 >> 24;
            SYM8();
            TAIL();''',
}

TEMPLATE = r'''#include "types.h"

typedef struct {
    u32 acc;
    u32 acc2;
    s32 nbits;
    u32 *ptr;
    u32 *t0;
    s16 *t1;
    s16 *t2;
    s16 *t3;
    s16 *t4;
    s16 *t5;
    s16 *t6;
    u8 *tab;
    s16 *mk;
    f32 *coef;
    s32 pad38;
    s32 pad3c;
    s32 ver;
} Ctx;

typedef struct {
    s32 op;
    s32 val;
    s32 sgn;
    s32 bits;
    s32 first;
    s32 idx;
    s32 pad18;
    f32 *out;
    u8 *tab;
    s32 mul;
    s32 *sum;
    u8 *optab;
} Obj;

#define PEEK() do { \
    w = acc; \
    if (nb) { \
        w |= acc2 >> (32 - nb); \
    } \
} while (0)

#define SKIP(n) do { \
    nb += (n); \
    if (nb >= 32) { \
        nb -= 32; \
        acc = acc2 << nb; \
        acc2 = *bp++; \
    } else { \
        acc <<= (n); \
    } \
} while (0)

#define NOTE_P(e, k) do { \
    obj->idx = (s8)(e); \
    obj->out[obj->idx] = ctx->coef[obj->idx] * \
        (f32)((s32)((((obj->mul * (k) * obj->tab[obj->idx]) >> 4) - 1) | 1)); \
} while (0)

#define NOTE_N(e, k) do { \
    obj->idx = (s8)(e); \
    obj->out[obj->idx] = ctx->coef[obj->idx] * \
        (f32)-(s32)((((obj->mul * (k) * obj->tab[obj->idx]) >> 4) - 1) | 1); \
} while (0)

#define NOTE_S(e, k) do { \
    s32 q_; \
    obj->idx = (s8)(e); \
    q_ = (s32)((((obj->mul * (k) * obj->tab[obj->idx]) >> 4) - 1) | 1); \
    if (obj->sgn) { \
        q_ = -q_; \
    } \
    obj->out[obj->idx] = ctx->coef[obj->idx] * (f32)q_; \
} while (0)

#define NOTE_V() do { \
    s32 q_; \
    q_ = (s32)((((obj->mul * (obj->val * 2 + 1) * obj->tab[obj->idx]) >> 4) - 1) | 1); \
    if (obj->sgn) { \
        q_ = -q_; \
    } \
    obj->out[obj->idx] = ctx->coef[obj->idx] * (f32)q_; \
} while (0)

#define TAIL() do { \
    SKIP(obj->bits); \
    p += obj->op; \
    obj->idx = (s8)*++p; \
    NOTE_V(); \
} while (0)

#define ESCAPE(q) do { \
    x = (q) & 0xFFFF; \
    obj->bits = 20; \
    x = x >> 2; \
    obj->op = (s8)(x >> 8); \
    x = (s8)x; \
    if ((x & 0x7F) == 0) { \
        obj->bits += 8; \
        x = (x << 1) | ((w >> 4) & 0xFF); \
    } \
    if (x < 0) { \
        obj->sgn = 1; \
        x = -x; \
    } else { \
        obj->sgn = 0; \
    } \
    obj->val = x; \
} while (0)

#define SYM8() do { \
    e = ctx->t0[sym >> 1]; \
    obj->op = e & 0xFF; \
    if (obj->op == 0x40) { \
        ESCAPE(w2 >> 11); \
    } else { \
        obj->bits = ((u32)e) >> 16; \
        obj->val = (s8)(((u32)e) >> 8); \
        obj->sgn = (w2 >> (33 - obj->bits)) & 1; \
    } \
} while (0)

#define LONG(q, n_, t_) do { \
    obj->bits = (n_); \
    x = (q); \
    e = t_[x >> 1]; \
    obj->op = e & 0xFF; \
    obj->val = (s8)(e >> 8); \
    obj->sgn = x & 1; \
} while (0)

s32 FNNAME(Ctx *ctx, Obj *obj) {
    f64 *out;
    s32 i;
    u32 acc, acc2;
    s32 nb;
    u32 *bp;
    u8 *p;
    u32 w, w2, sym, op;
    s32 e, x;

    out = (f64 *)obj->out;
    for (i = 0; i < 32; i++) {
        out[i] = 0.0;
    }
    acc = ctx->acc;
    acc2 = ctx->acc2;
    nb = ctx->nbits;
    bp = ctx->ptr;

    PEEK();
    if ((s32)w < 0) {
        obj->sgn = (w >> 29) & 1;
        obj->val = 1;
        obj->op = 0;
        obj->bits = 2;
    } else {
        w2 = w << 1;
        sym = w2 >> 24;
        switch (sym) {
        case 4:
        case 5:
        case 6:
        case 7:
            obj->bits = 0xB;
            x = w2 >> 22;
            e = ctx->t1[x >> 1];
            break;
        case 2:
        case 3:
            obj->bits = 0xD;
            x = w2 >> 20;
            e = ctx->t2[x >> 1];
            break;
        case 1:
            obj->bits = 0xE;
            x = w2 >> 19;
            e = ctx->t3[x >> 1];
            break;
        case 0:
            if (w2 & 0x800000) {
                obj->bits = 0xF;
                x = (w2 >> 13) & 0x1F;
                e = ctx->t4[x >> 1];
            } else if (w2 & 0x400000) {
                obj->bits = 0x10;
                x = (w2 >> 12) & 0x1F;
                e = ctx->t5[x >> 1];
            } else {
                obj->bits = 0x11;
                x = (w2 >> 11) & 0x1F;
                e = ctx->t6[x >> 1];
            }
            break;
        default:
            SYM8();
            goto decoded;
        }
        obj->op = e & 0xFF;
        obj->val = (s8)((u32)e >> 8);
        obj->sgn = x & 1;
    }
decoded:
    SKIP(obj->bits);
    p = ctx->tab + obj->op;
    obj->first = (s8)*p;
    obj->idx = obj->first;
    NOTE_V();

    for (;;) {
        PEEK();
        op = w >> 24;
        if (op > 0xFF) {
            goto out;
        }
        switch (op) {
/*CASES*/
        }
    }
out:
    ctx->acc = acc;
    ctx->acc2 = acc2;
    ctx->nbits = nb;
    ctx->ptr = bp;
    if (obj->idx != obj->first) {
        obj->idx = -obj->idx;
    }
    return obj->idx;
}
'''

# ---------------------------------------------------------------------------
# The other two members of the family -- fn_801C2794 (0x4230) and fn_801C69C4
# (0x4208) -- share the case bodies, the epilogue and the reader, but not the
# prologue.  Neither has the VLC symbol decoder and neither clears the 32-double
# block: each decodes exactly one coefficient out of a byte table (`obj->optab`)
# before entering the loop, and seeds the byte cursor with `p = ctx->tab`.
# Loop heads: +0x370 (fn_801BE2FC) vs +0x124 (fn_801C69C4) and +0x148
# (fn_801C2794).  Generating all three from fn_801BE2FC's prologue is what
# produced the ~40-word overrun measured on the other two.
# ---------------------------------------------------------------------------
_HEAD = TEMPLATE[:TEMPLATE.index("s32 FNNAME(Ctx *ctx, Obj *obj) {")]
_LOOP = TEMPLATE[TEMPLATE.index("    for (;;) {"):]

PREAMBLE = {}

PREAMBLE["fn_801C2794"] = r'''s32 FNNAME(Ctx *ctx, Obj *obj) {
    u32 acc, acc2;
    s32 nb;
    u32 *bp;
    u8 *p;
    u32 w, w2, sym, op;
    s32 e, x, n, v;
    s32 *sum;

    acc = ctx->acc;
    acc2 = ctx->acc2;
    nb = ctx->nbits;
    bp = ctx->ptr;

    w = acc >> 16;
    if (nb > 16) {
        w |= acc2 >> (48 - nb);
    }
    e = obj->optab[w >> 9];
    n = e >> 4;
    x = e & 0xF;
    if (n != 0) {
        v = (w & ctx->mk[x]) >> (16 - (x + n));
        if (!(v & (1 << (n - 1)))) {
            v += (1 << n) - 1;
        }
        v <<= 3;
    } else {
        v = 0;
    }
    SKIP(x + n);
    sum = obj->sum;
    *sum += v;
    obj->out[0] = ctx->coef[0] * (f32)*sum;
    obj->first = 0;
    obj->idx = 0;
    if (ctx->ver == 4) {
        goto out;
    }
    p = ctx->tab;
'''

PREAMBLE["fn_801C69C4"] = r'''s32 FNNAME(Ctx *ctx, Obj *obj) {
    u32 acc, acc2;
    s32 nb;
    u32 *bp;
    u8 *p;
    u32 w, t, w2, sym, op;
    s32 e, x, n, v;
    s32 *sum;

    acc = ctx->acc;
    acc2 = ctx->acc2;
    nb = ctx->nbits;
    bp = ctx->ptr;

    w = acc;
    if (nb) {
        w |= acc2 >> (32 - nb);
    }
    e = obj->optab[w >> 22];
    n = e >> 4;
    x = e & 0xF;
    if (n != 0) {
        t = (s32)(w << x) >> 1;
        t ^= 0x80000000;
        v = ((s32)t >> 31) + ((s32)t >> (31 - n));
    } else {
        v = 0;
    }
    SKIP(x + n);
    sum = obj->sum;
    *sum += v;
    obj->out[0] = ctx->coef[0] * (f32)*sum;
    obj->first = 0;
    obj->idx = 0;
    p = ctx->tab;
'''


def _template_for(unit):
    """fn_801BE2FC keeps the VLC prologue; the other two get their own."""
    pre = PREAMBLE.get(unit)
    if pre is None:
        return TEMPLATE
    return _HEAD + pre + _LOOP

def _emit_text(unit, base, g=None, words=None, order="addr"):
    if g is None:
        g, words = table(unit, base)
    lines=[]
    done=set()
    # the loop head is the terminator most case bodies branch to; every other
    # terminator leaves the loop (the shared epilogue).
    freq={}
    for b in g.values():
        if b['term']: freq[b['term']]=freq.get(b['term'],0)+1
    loop_t = max(freq, key=freq.get) if freq else None

    def isbrk(b): return bool(b['term']) and b['term'] != loop_t

    if order == "addr":
        # retail lays the case bodies out in address order; mwcc follows source
        # order, so emitting them in retail's physical order is a real lever.
        seq = sorted(g.items(), key=lambda kv: words[kv[1]['ops'][0]])
    else:
        seq = sorted(g.items(), key=lambda kv: (isbrk(kv[1]), -min(kv[1]['ops'])))
    for t,b in seq:
        ops=b['ops']
        head='        case ' + ': case '.join(str(o) for o in ops) + ':'
        lines.append(head)
        key=None
        for k in SPECIAL:
            if k in ops:
                key=k; break
        if key is not None:
            lines.append(SPECIAL[key])
            lines.append('            goto out;' if isbrk(b) else '            break;')
            continue
        lines.extend(simple_case(b, isbrk(b)))
    tpl = _template_for(unit)
    src = tpl.replace('/*CASES*/', '\n'.join(lines)).replace('FNNAME', unit)
    return src

def _emit(unit, base, g, words, outpath):
    src = _emit_text(unit, base, g, words)
    Path(outpath).write_text(src)
    print(f"wrote {outpath}")



import argparse, sqlite3
DB = ROOT / "scratch" / "data" / "project.db"


def store(unit, g, words, base):
    con = sqlite3.connect(DB)
    con.execute("""CREATE TABLE IF NOT EXISTS interp_case (
        unit TEXT NOT NULL, op INTEGER NOT NULL, body TEXT NOT NULL,
        terminator TEXT, bits INTEGER, notes TEXT,
        PRIMARY KEY (unit, op))""")
    con.execute("DELETE FROM interp_case WHERE unit = ?", (unit,))
    rows = []
    for t, b in g.items():
        for op in b["ops"]:
            rows.append((unit, op, "0x%08X" % words[g[t]["ops"][0]],
                         b["term"] or "loop", b["nbits"],
                         ";".join("%d,%s,%d" % (n["off"], n.get("mul", 1), n.get("neg", 0))
                                  for n in b["notes"])))
    con.executemany("INSERT INTO interp_case VALUES (?,?,?,?,?,?)", rows)
    con.commit()
    print("stored %d rows for %s" % (len(rows), unit))


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True, help="main:<fn_name>")
    ap.add_argument("--base", help="text base address (hex); default from symbols.txt")
    ap.add_argument("--emit", help="write the regenerated C source here")
    ap.add_argument("--compare", help="candidate .o: per-body word counts vs retail")
    ap.add_argument("--body", type=int, help="dump one retail case body")
    ap.add_argument("--store", action="store_true", help="record the table in project.db")
    a = ap.parse_args(argv)
    unit = a.unit.rpartition(":")[2] or a.unit
    base = int(a.base, 16) if a.base else None
    if base is None:
        sys.path.insert(0, str(ROOT / "tools"))
        import jumptable as J
        base = J.symbols(ROOT / "config" / "GF7E01" / "symbols.txt")[unit][1]
    g, words = table(unit, base)
    if a.store:
        store(unit, g, words, base)
    if a.emit:
        _emit(unit, base, g, words, a.emit)
    if a.compare:
        compare(unit, base, a.compare, store_rows=a.store)
        return 0
    if a.body is not None:
        dump_body(unit, a.body, base)
        return 0
    if not a.store and not a.emit:
        for t, b in g.items():
            print("ops %s  body 0x%08X  bits=%s  %s" % (
                b["ops"], words[b["ops"][0]], b["nbits"], b["term"] or "loop"))
            for n in b["notes"]:
                print("    offset=%d mul=%s sign=%s" % (n["off"], n.get("mul", 1),
                                                        "-" if n.get("neg") else "+"))


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
