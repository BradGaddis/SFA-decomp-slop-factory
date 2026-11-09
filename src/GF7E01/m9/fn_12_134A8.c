#include "types.h"

typedef struct Flags8 {
    u8 f7 : 1;
    u8 f6 : 1;
    u8 f5 : 1;
    u8 f4 : 1;
    u8 f3 : 1;
    u8 f2 : 1;
    u8 f1 : 1;
    u8 f0 : 1;
} Flags8;

void fn_12_13728();
void fn_12_13770();
void fn_12_13988();
void fn_801239BC();
void fn_80123974(void *, void *, u8);
void fn_80015884(void *, void *, void *);
void fn_8001F4C0(void *, s32, s32);
void fn_8002010C(void *, s32, s32);
void fn_8003CFD0(void *, void *);
u32 fn_800911D4(s32, void *, s32, s32, f32, f32);
void fn_800D2EF8(void *, void *);
void fn_800D32DC(void *, s32, f32, f32);
void fn_800D335C(void *, s32, void *, s32, void *, s32, s32, s32, f32);
void *fn_8003D1D4(void *, void *, s32, u32);

extern u32 lbl_12_rodata_854[];
extern f32 lbl_12_rodata_864;
extern f32 lbl_12_rodata_870;
extern f32 lbl_12_rodata_87C;
extern f32 lbl_12_rodata_88C;
extern f32 lbl_12_rodata_8AC;
extern u8 lbl_802B2900[];

u8 *fn_12_134A8(u8 *arg0, u8 *arg1, u8 *arg2) {
    u32 vec854[3];
    u32 out[2];
    u32 tmp[2];
    u32 tmp2[2];
    f32 f870;
    u8 *o;

    o = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x170);
    if (o == NULL) {
        goto fail;
    }
    fn_8002010C(o, 4, 0x86);
    M2C_FIELD(o, u16 *, 0xC8) = 0x8100;
    M2C_FIELD(o, u32 *, 0xC4) = (u32) fn_801239BC;
    M2C_FIELD(o, u32 *, 0x20) = (u32) fn_12_13770;
    M2C_FIELD(o, u32 *, 0x2C) = (u32) fn_12_13988;
    M2C_FIELD(o, u32 *, 0x28) = (u32) fn_12_13728;
    M2C_FIELD(o, u16 *, 0x100) = 0x9000;
    fn_8001F4C0(o, 0x12C, 1);
    ((Flags8 *) (o + 0xB0))->f7 = 1;
    M2C_FIELD(o, u16 *, 0xE4) = 1;
    M2C_FIELD(o, u32 *, 0xA8) = 0x3E2;
    M2C_FIELD(o, f32 *, 0x80) = *(f32 *) (arg1 + 0);
    M2C_FIELD(o, f32 *, 0x84) = *(f32 *) (arg1 + 4);
    M2C_FIELD(o, f32 *, 0x88) = *(f32 *) (arg1 + 8);
    M2C_FIELD(o, u32 *, 0x90) = *(u32 *) (arg2 + 0);
    M2C_FIELD(o, u32 *, 0x94) = *(u32 *) (arg2 + 4);
    M2C_FIELD(o, u32 *, 0x98) = *(u32 *) (arg2 + 8);
    M2C_FIELD(o, u8 *, 0xAC) = 2;
    fn_80123974(o + 0x120, o + 0x90, M2C_FIELD(o, u8 *, 0xAC));
    f870 = lbl_12_rodata_870;
    M2C_FIELD(o, f32 *, 0x110) = f870;
    M2C_FIELD(o, f32 *, 0x114) = f870;
    M2C_FIELD(o, f32 *, 0x118) = lbl_12_rodata_87C;
    M2C_FIELD(o, u32 *, 0x168) = (u32) arg0;
    M2C_FIELD(o, u32 *, 0x16C) = *(u32 *) arg0;
    vec854[0] = lbl_12_rodata_854[0];
    vec854[1] = lbl_12_rodata_854[1];
    vec854[2] = lbl_12_rodata_854[2];
    fn_800D335C(out, 0, o, 0x24C, vec854, 0, 0, 1, lbl_12_rodata_8AC);
    M2C_FIELD(o, u32 *, 0x150) = out[0];
    M2C_FIELD(o, u32 *, 0x154) = out[1];
    tmp[0] = M2C_FIELD(o, u32 *, 0x150);
    tmp[1] = M2C_FIELD(o, u32 *, 0x154);
    fn_800D2EF8(tmp, o + 0x40);
    tmp2[0] = M2C_FIELD(o, u32 *, 0x150);
    tmp2[1] = M2C_FIELD(o, u32 *, 0x154);
    fn_800D32DC(tmp2, 1, lbl_12_rodata_870, lbl_12_rodata_870);
    M2C_FIELD(o, f32 *, 0x158) = lbl_12_rodata_870;
    M2C_FIELD(o, f32 *, 0x15C) = lbl_12_rodata_864;
    M2C_FIELD(o, f32 *, 0x160) = lbl_12_rodata_88C;
    fn_80015884(o + 0x158, (void *) (o + 0x158), o + 0x40);
    M2C_FIELD(o, u32 *, 0x164) = fn_800911D4(0x19, o + 0x158, 0, 0, lbl_12_rodata_87C, lbl_12_rodata_870);
    goto done;
fail:
    fn_8003CFD0(lbl_802B2900, o);
done:
    return o;
}
