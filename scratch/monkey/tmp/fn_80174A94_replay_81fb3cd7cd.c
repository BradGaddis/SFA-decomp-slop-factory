#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FA0A0;
__declspec(section ".data") extern M2C_UNK lbl_802FB018;
__declspec(section ".sdata") extern u32 lbl_80385790;
__declspec(section ".sdata") extern u32 lbl_803869C4;
__declspec(section ".sdata") extern M2C_UNK lbl_803869C8;
extern const f32 lbl_8038ADB8;

void fn_80174A94(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    u32 *p = (u32 *) &lbl_802FB018;
    f32 *q = (f32 *) &lbl_802FA0A0;
    u32 temp_r0;
    u32 temp_r31;
    u32 temp_r0_2;
    u32 mult;

    temp_r0 = arg0 & ~0xFFFFFCFF;
    p[5] = (arg0 >> 4U) & 3;
    p[6] = arg1;
    p[7] = arg3;
    p[8] = arg2;
    switch (temp_r0) {
    case 0x0:
        p[0] = 0x140U;
        break;
    case 0x100:
        p[0] = 0x280U;
        break;
    case 0x200:
        p[0] = 0x200U;
        break;
    }
    temp_r0_2 = arg0 & ~0xFFFFF3FF;
    switch (temp_r0_2) {
    case 0x0:
        p[1] = 0xE0U;
        mult = 0xE0;
        break;
    case 0x400:
        p[1] = 0x1C0U;
        mult = 0x1E0;
        break;
    case 0x800:
        p[1] = 0x1C0U;
        mult = 0x200;
        break;
    case 0xC00:
        p[1] = 0x1C0U;
        mult = 0x240;
        break;
    }
    temp_r31 = (((u16) p[0] + 0xF) & 0xFFF0) * mult * 2;
    q[0] = lbl_8038ADB8 - (f32) (p[0] >> 1U);
    q[1] = lbl_8038ADB8 - (f32) (p[1] >> 1U);
    q[2] = (f32) p[0];
    q[3] = (f32) p[1];
    M2C_FIELD(&lbl_803869C8, u32 *, 0) = fn_8012E820(lbl_80385790, temp_r31);
    M2C_FIELD(&lbl_803869C8, u32 *, 4) = fn_8012E820(lbl_80385790, temp_r31);
    lbl_803869C4 = M2C_FIELD(&lbl_803869C8, u32 *, 0);
    fn_80176068();
}
