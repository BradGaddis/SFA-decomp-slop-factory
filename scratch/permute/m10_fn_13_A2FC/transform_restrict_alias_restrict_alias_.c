#include "types.h"

extern u8 lbl_13_bss_478[];
extern const f32 lbl_13_rodata_724;

typedef struct {
    u8 pad0[2];
    s16 f02;
    u8 pad1[4];
    f32 f08;
    f32 f0C;
    f32 f10;
    s16 f14;
    s16 f16;
    s16 f18;
    s16 f1A;
} In;

typedef struct {
    u32 f00;
    u32 f04;
    f32 f08;
    f32 f0C;
    s16 f10;
    s16 f12;
    s16 f14;
} Slot;

extern u32 fn_80030E00(f32);

s32 fn_13_A2FC(void * __restrict arg0, In * __restrict arg1) {
    void *self = arg0;
    u8 *base;
    Slot *e;
    s16 n;
    s16 *cnt;

    base = lbl_13_bss_478;
    n = arg1->f02;
    if ((n < 0) != 0) {
        return 0;
    }
    if (n > 0x14) {
        return 0;
    }
    if (*(s16 *) (base + 0x2D8) >= 0x96) {
        return 0;
    }
    e = (Slot *) (base + 0x2DC + *(s16 *) (base + 0x2D8) * 0x18);
    e->f00 = fn_80030E00(arg1->f08);
    e->f04 = fn_80030E00(arg1->f0C);
    e->f08 = arg1->f10;
    e->f0C = (f32) arg1->f14 / lbl_13_rodata_724;
    e->f10 = arg1->f16;
    e->f12 = arg1->f18;
    e->f14 = arg1->f1A;
    *(s16 *) (base + 0x2D8) = *(s16 *) (base + 0x2D8) + 1;
    cnt = (s16 *) (base + 0x2B0);
    if (cnt[n] == 0) {
        *(u32 *) (base + 0x260 + n * 4) = (u32) e;
    }
    cnt[n] = cnt[n] + 1;
    return 0;
}
