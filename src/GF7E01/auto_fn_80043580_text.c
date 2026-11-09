#include "types.h"

void fn_800406C8(u8 *, u8 *, s32, f32);
void fn_80043784(void);
extern u8 *lbl_802272B8[];
extern const f32 lbl_80387650;

void fn_80043580(u8 *arg0) {
    u8 *base;
    f32 *v0;
    f32 *v1;
    f32 *v2;
    f32 z;
    u32 fp;

    base = (u8 *) lbl_802272B8;
    fn_800406C8(arg0 + 0x17C, base + 0xA0, 0, lbl_80387650);
    v0 = (f32 *) (base + 0x104);
    v1 = (f32 *) (base + 0x110);
    v2 = (f32 *) (base + 0x11C);
    fp = (u32) &fn_80043784;
    z = lbl_80387650;
    *(f32 *) (arg0 + 0x2C0) = z;
    *(f32 *) (arg0 + 0x2BC) = z;
    *(f32 *) (arg0 + 0x2B8) = z;
    *(f32 *) (arg0 + 0x2C4) = v0[0];
    *(f32 *) (arg0 + 0x2C8) = v0[1];
    *(f32 *) (arg0 + 0x2CC) = v0[2];
    *(f32 *) (arg0 + 0x2D0) = v1[0];
    *(f32 *) (arg0 + 0x2D4) = v1[1];
    *(f32 *) (arg0 + 0x2D8) = v1[2];
    *(f32 *) (arg0 + 0x2DC) = v2[0];
    *(f32 *) (arg0 + 0x2E0) = v2[1];
    *(f32 *) (arg0 + 0x2E4) = v2[2];
    M2C_FIELD(arg0, u32 *, 0x20) = fp;
}
