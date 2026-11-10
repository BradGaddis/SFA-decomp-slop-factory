#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec;

typedef struct {
    u8 pad[4];
    s32 count;
} Entry;

typedef struct {
    u8 pad0[0x80];
    f32 x;
    f32 y;
    f32 z;
    u8 pad1[0x04];
    u32 m0;
    u32 m1;
    u32 m2;
    u8 pad2[0x44];
    Entry *p0;
    u8 *p1;
    u8 *p2;
    u8 pad3[0xD4];
    u32 idx;
    u8 pad4[0x08];
    f32 f0;
    f32 f1;
    u8 pad5[0x58];
    s8 b0;
    s8 b1;
    s8 b2;
    u8 pad6[0x01];
    u32 u;
    u8 pad7[0x0C];
    u32 q0;
    u32 q1;
    u32 q2;
} Glob;

extern Glob *lbl_80386360;
extern const f32 lbl_80389F70;
extern const f32 lbl_80389F8C;

extern void fn_80106A28(Glob *g);
extern u32 fn_800FA944(void *dst, void *a, void *b, void *c, void *d, f32 w);
extern void fn_8015E8A8(Vec *dst, const Vec *a, const Vec *b);
extern void fn_800F98F0(Vec *dst, f32 *m);
extern u8 *fn_801072C4(s32 i);
extern u8 fn_8010740C(void);
extern s8 fn_801073A0(u32 id);

u32 fn_8010712C(u32 id) {
    Vec v30 __attribute__((aligned(16)));
    Vec v20 __attribute__((aligned(16)));
    Vec v10 __attribute__((aligned(16)));
    u8 *p;
    u8 r;
    u32 rv;

    rv = id;
    if (lbl_80386360 == NULL) {
        goto out;
    }
    if ((s32) id < 0) {
        goto out;
    }
    if ((s32) id >= lbl_80386360->p0->count) {
        rv = (u32) lbl_80386360->p0;
        goto out;
    }
    lbl_80386360->idx = id;
    lbl_80386360->f0 = lbl_80389F70;
    lbl_80386360->f1 = lbl_80389F70;
    fn_80106A28(lbl_80386360);
    p = lbl_80386360->p1 + lbl_80386360->idx * 0x6C;
    fn_800FA944(&v20, p, p + 0xC, p + 0x18, p + 0x24, lbl_80389F70);
    lbl_80386360->x = v20.x;
    lbl_80386360->y = v20.y;
    lbl_80386360->z = v20.z;
    fn_800FA944(&v10, p, p + 0xC, p + 0x18, p + 0x24, lbl_80389F8C);
    fn_8015E8A8(&v30, &v10, &v20);
    fn_800F98F0(&v30, (f32 *) &lbl_80386360->m0);
    lbl_80386360->q0 = lbl_80386360->m0;
    lbl_80386360->q1 = lbl_80386360->m1;
    lbl_80386360->q2 = lbl_80386360->m2;
    lbl_80386360->p2 = fn_801072C4(0);
    r = fn_8010740C();
    lbl_80386360->b1 = r;
    if (lbl_80386360->b1) {
        lbl_80386360->b0 = 1;
    } else {
        lbl_80386360->b0 = 0;
    }
    lbl_80386360->b2 = fn_801073A0(id);
    rv = (u32) lbl_80386360;
    lbl_80386360->u = 0;
out:
    return rv;
}
