#include "types.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;

typedef struct Obj9C {
    u8 pad0[0x34];
    s32 state;
    u8 pad38[0x48];
    Vec3 pos;
    u8 pad8C[0x74];
    Vec3 tgt;
    u8 pad10C[0x14];
    u8 unk120[0x50];
    f32 timer;
    u8 *unk174;
    u32 unk178;
    u8 *unk17C;
    u32 unk180;
    s16 unk184;
    s16 unk186;
} Obj9C;

typedef struct Ref9C {
    u8 pad0[0x80];
    Vec3 pos;
    u8 pad8C[0x5E];
    s16 unkEA;
} Ref9C;

extern void fn_800208FC(Obj9C *, Vec3 *, Vec3 *, Vec3 *);
extern void fn_8001F770(Obj9C *);
extern u32 fn_800203E4(s32);
extern f32 fn_8015F068(u32);
extern f32 fn_8015EFD0(u32);
extern void fn_8015E8A8(Vec3 *, Vec3 *, Vec3 *);
extern f32 fn_80020510(Vec3 *, Vec3 *);
extern f32 fn_8015ECBC(u8 *, Vec3 *);
extern void fn_800469A8(Ref9C *);
extern void fn_8010B150(Vec3 *, s16);
extern void fn_800FE83C(f32, f32, f32, u32, s16);
extern Vec3 lbl_802A2B50;
extern f32 lbl_16_rodata_23C;
extern f64 lbl_16_rodata_250;
extern f32 lbl_16_rodata_264;
extern f32 lbl_16_rodata_270;
extern f32 lbl_16_rodata_27C;
extern f32 lbl_16_rodata_280;
extern f32 lbl_16_rodata_284;
extern f32 lbl_16_rodata_248;
extern f32 lbl_80385B08;

void fn_16_99C(Obj9C *arg0) {
    Ref9C *p;
    Ref9C *q;
    Vec3 v30 __attribute__((aligned(16)));
    Vec3 v20 __attribute__((aligned(16)));
    Vec3 v10 __attribute__((aligned(16)));
    f32 f31;
    u32 n;

    p = (Ref9C *)arg0->unk17C;
    if (p != NULL && *(u32 *)p == arg0->unk180) {
        p = (Ref9C *)p;
    } else {
        p = NULL;
    }
    if (p != NULL) {
        v30.x = p->pos.x;
        v30.y = p->pos.y;
        v30.z = p->pos.z;
        v30.y = v30.y + lbl_16_rodata_27C;
    } else {
        v30.x = lbl_802A2B50.x;
        v30.y = lbl_802A2B50.y;
        v30.z = lbl_802A2B50.z;
    }
    fn_800208FC(arg0, &arg0->tgt, &arg0->tgt, &v10);
    fn_8001F770(arg0);
    switch (arg0->state) {
    case 0:
        n = fn_800203E4(0x1000) << 4;
        arg0->tgt.x = v30.x + lbl_16_rodata_270 * fn_8015F068(n);
        arg0->tgt.y = v30.y + (lbl_16_rodata_280 + (f32)fn_800203E4(0x28));
        arg0->tgt.z = v30.z + lbl_16_rodata_270 * fn_8015EFD0(n);
        arg0->state = arg0->state + 1;
        break;
    case 1:
        if (v10.x > lbl_16_rodata_264) {
            break;
        }
        if (p->unkEA == 1) {
            arg0->state = 0;
            break;
        }
        arg0->state = 2;
        arg0->tgt.x = v30.x;
        arg0->tgt.y = v30.y;
        arg0->tgt.z = v30.z;
        break;
    case 2:
        arg0->tgt.x = v30.x;
        arg0->tgt.y = v30.y;
        arg0->tgt.z = v30.z;
        if (arg0->pos.y < lbl_16_rodata_284 || p->unkEA != 0) {
        } else {
            break;
        }
        n = fn_800203E4(0x1000) << 4;
        arg0->tgt.x = v30.x + lbl_16_rodata_270 * fn_8015F068(n);
        arg0->tgt.y = v30.y + lbl_16_rodata_270;
        arg0->tgt.z = v30.z + lbl_16_rodata_270 * fn_8015EFD0(n);
        arg0->state = 1;
        break;
    }
    fn_8015E8A8(&v20, &v30, &arg0->pos);
    fn_80020510(&v20, &v20);
    f31 = fn_8015ECBC(arg0->unk120, &v20);
    if (f31 > fn_8015EFD0(0x1000)) {
        arg0->timer = arg0->timer - lbl_80385B08;
        if (arg0->timer <= lbl_16_rodata_23C) {
            q = (Ref9C *)arg0->unk174;
            if (q != NULL && *(u32 *)q == arg0->unk178) {
                q = (Ref9C *)q;
            } else {
                q = NULL;
            }
            if (q != NULL) {
                fn_800469A8(q);
                arg0->timer = lbl_16_rodata_248;
            }
        }
    }
    q = (Ref9C *)arg0->unk174;
    if (q != NULL && *(u32 *)q == arg0->unk178) {
    } else {
        q = NULL;
    }
    if (q != NULL) {
        *(f32 *)((u8 *)q + 0x80) = arg0->pos.x;
        *(f32 *)((u8 *)q + 0x84) = arg0->pos.y;
        *(f32 *)((u8 *)q + 0x88) = arg0->pos.z;
        *(u32 *)((u8 *)q + 0x90) = *(u32 *)((u8 *)arg0 + 0x90);
        *(u32 *)((u8 *)q + 0x94) = *(u32 *)((u8 *)arg0 + 0x94);
        *(u32 *)((u8 *)q + 0x98) = *(u32 *)((u8 *)arg0 + 0x98);
        fn_8010B150(&arg0->pos, arg0->unk184);
        fn_800FE83C(arg0->pos.x, arg0->pos.y, arg0->pos.z, *(u32 *)((u8 *)arg0 + 0x94), arg0->unk186);
    }
}
