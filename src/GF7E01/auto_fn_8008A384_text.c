#include "types.h"

typedef struct {
    s16 f0;
    s16 f2;
    s16 f4;
    s16 f6;
    u8 pad8[8];
} CfgEntry;

typedef struct {
    u8 pad000[0x04];
    u8 f04;
    u8 pad005[0x01];
    u16 f06;
    u8 pad008[0x06];
    s16 f00E;
    u8 pad010[0x0C];
    void *f01C;
    void *f020;
    void *f024;
    void *f028;
    void *f02C;
    u8 pad030[0x10];
    u8 mtx[0x84];
    void *f0C4;
    u16 f0C8;
    u8 pad0CA[0x16];
    s16 f0E0;
    s16 f0E2;
    s16 f0E4;
    s16 f0E6;
    s16 f0E8;
    s8 f0EA;
    s8 f0EB;
    s8 f0EC;
    u8 pad0ED[0x01];
    s16 f0EE;
    s16 f0F0;
    s16 f0F2;
    s16 f0F4;
    s16 f0F6;
    u8 node[0x38];
    f32 f130;
    f32 f134;
    f32 f138;
    f32 f13C;
    f32 f140;
    f32 f144;
    f32 f148;
    f32 f14C;
} Res;

extern CfgEntry lbl_8022C9B0[];
extern u8 lbl_802B2900[];
extern u8 lbl_802C0328[];
extern s32 lbl_80385AFC;
extern f32 lbl_80385B00;
extern const f32 lbl_80388478;
extern const f32 lbl_8038847C;
extern const f32 lbl_80388498;
extern const f32 lbl_8038849C;
extern const f32 lbl_803884A0;
extern const f32 lbl_803884A4;

extern f32 fn_80089F7C(void);
extern void fn_800139B8(void *, void *, u32, void *);
extern void fn_800134B4(void *, void *, void *);
extern void fn_80013454(void *, void *, void *);
extern void fn_800969D0(u32, void *);
extern void fn_800D335C(void *, u32, u32, f32, s16, void *, u32, u32, u32);
extern void fn_8009145C(u32, void *, u32, u32, f32, f32);
extern void fn_80022CFC(void *, s32);
extern void fn_80160E14(u32, s32, f32 *);
extern void fn_80067A14(s32);
extern void fn_8003CFD0(u8 *, Res *);

void fn_8008A384(Res *r) {
    CfgEntry *cfg;
    f32 sp34[12];
    f32 sp28[3];
    f32 sp18[4];
    s16 sp10[3];
    u32 sp8[2];
    s16 temp_r0;
    s16 temp_r4;
    s32 ctr;
    u8 temp_r3;
    u8 temp_r3_2;
    u8 temp_r3_3;

    cfg = &lbl_8022C9B0[r->f0E0];
    if (cfg->f6 & 4) {
        sp10[0] = 0;
        sp10[1] = 0;
        sp28[0] = lbl_80388478;
        sp28[1] = lbl_80388478;
        sp10[2] = (s16)(lbl_80388498 * (lbl_8038849C * (f32)lbl_80385AFC * lbl_803884A0));
        sp28[2] = lbl_80388498 * (lbl_80385B00 * -fn_80089F7C());
        fn_800139B8(sp34, sp10, 0, sp28);
        fn_800134B4((void *)((u8 *)r + 0xf8), (void *)((u8 *)r + 0xf8), sp34);
        if (*(f32 *)((u8 *)r + 0x124) < -r->f148) {
            fn_8003CFD0(lbl_802B2900, r);
            return;
        }
    }
    temp_r3 = r->f0EA;
    if ((s8)temp_r3 > 0) {
        r->f0EA = (u8)(temp_r3 - (lbl_80385AFC >> 8));
        if ((s8)r->f0EA <= 0) {
            r->f0EA = 0;
        }
    }
    fn_80013454(&r->f13C, &r->f130, (void *)((u8 *)r + 0xf8));
    if ((s8)r->f0EB <= 0) {
        goto block_29;
    }
    r->f06 = r->f06 & 0xFFFFFFFD;
    if (r->f0EB != 0x3C) {
        goto block_24;
    }
    temp_r3_2 = *(u8 *)((u8 *)cfg + 8);
    sp28[0] = r->f13C;
    sp28[1] = r->f140;
    sp28[2] = r->f144;
    if (temp_r3_2 != 0) {
        fn_800969D0(temp_r3_2, sp28);
        temp_r3_3 = *(u8 *)((u8 *)cfg + 9);
        if (temp_r3_3 != 0) {
            fn_800969D0(temp_r3_3, sp28);
        }
        r->f0EB = 0;
    }
    temp_r0 = *(s16 *)((u8 *)cfg + 0xa);
    if (temp_r0 >= 0) {
        fn_800D335C(sp8, 0, 0, *(f32 *)((u8 *)cfg + 0xc), temp_r0, sp28, 0, 0, 1);
    }
    fn_8009145C(0x82, sp28, 0, 0, lbl_8038847C, lbl_80388478);
    temp_r0 = r->f0E0;
    switch (temp_r0) {
    case 0x15:
    case 0x16:
    case 0x18:
        goto do_common;
    case 0x17:
        sp28[1] -= lbl_803884A4;
        fn_80022CFC(sp28, 0x18);
        goto do_common;
    default:
        goto set_ec1;
    }
do_common:
    r->f0EE = 0x1477;
    sp18[0] = lbl_80388478;
    sp18[1] = lbl_80388478;
    sp18[2] = lbl_80388478;
    sp18[3] = lbl_8038847C;
    fn_80160E14(0x1477, -1, sp18);
    r->f130 = sp18[0];
    r->f134 = sp18[1];
    r->f138 = sp18[2];
    r->f148 = sp18[3];
    r->f0F6 = r->f0F6 | 2;
    r->f0EC = 0;
    goto block_23;
set_ec1:
    r->f0EC = 1;
block_23:
    fn_80067A14(r->f0F2);
    fn_80067A14(r->f0F4);
block_24:
    if ((s8)r->f0EC == 0) {
        goto block_29;
    }
    r->f0EB = (u8)(r->f0EB - (lbl_80385AFC >> 8));
    if ((s8)r->f0EB > 0) {
        goto block_29;
    }
    temp_r4 = r->f0E4;
    if (temp_r4 >= 0) {
        ctr = temp_r4 >> 3;
        lbl_802C0328[ctr] = lbl_802C0328[ctr] | (1 << (temp_r4 & 7));
    }
    fn_8003CFD0(lbl_802B2900, r);
block_29:
    ;
}
