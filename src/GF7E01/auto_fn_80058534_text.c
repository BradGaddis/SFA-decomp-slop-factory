#include "types.h"

f32 fn_8015EFD0(s32);                               /* extern */

__declspec(section ".data") extern M2C_UNK lbl_802995E0;
extern f32 lbl_80385AF8;
extern const f32 lbl_80387A98;
extern const f32 lbl_80387A9C;
extern const f32 lbl_80387AA0;
extern const f32 lbl_80387AA4;
extern const f32 lbl_80387AA8;
extern const f32 lbl_80387AAC;
extern const f32 lbl_80387AB0;
extern const f32 lbl_80387AB4;
extern const f32 lbl_80387AB8;
extern const f32 lbl_80387ABC;

void fn_80058534(u8 *arg0) {
    void *temp_r3_2;
    s32 temp_r3_3;
    u32 temp_r3_4;
    f32 temp_ret;

    temp_r3_2 = *(void **) (arg0 + 0x10);
    if (*(u32 *) ((u8 *) temp_r3_2 + 0x40) == 0U) {
        *(f32 *) (arg0 + 0x60) = lbl_80387AA0;
        *(f32 *) (arg0 + 0x64) = lbl_80387AA4;
        *(s32 *) (arg0 + 0x6C) = 0;
        *(f32 *) (arg0 + 0x70) = lbl_80387A9C;
        *(f32 *) (arg0 + 0x74) = lbl_80387A9C;
        *(f32 *) (arg0 + 0x78) = lbl_80387A9C;
        *(f32 *) (arg0 + 0x7C) = lbl_80387A9C;
        *(f32 *) (arg0 + 0xCC) = lbl_80387A9C;
        *(f32 *) (arg0 + 0x11C) = lbl_80387A9C;
        *(f32 *) (arg0 + 0x16C) = lbl_80387A9C;
        *(u32 *) (arg0 + 0x180) = 0U;
        *(s32 *) (arg0 + 0x184) = -1;
        return;
    }
    if (*(s32 *) (arg0 + 0x184) != *(s32 *) ((u8 *) temp_r3_2 + 0x44)) {
        *(s32 *) (arg0 + 0x184) = *(s32 *) ((u8 *) temp_r3_2 + 0x44);
        *(u32 *) (arg0 + 0x180) = 0U;
    }
    *(f32 *) (arg0 + 0x7C) = lbl_80387AA8;
    *(f32 *) (arg0 + 0xCC) = lbl_80387A98;
    if (*(s8 *) ((u8 *) &lbl_802995E0 + 0x1D) == 1) {
        *(f32 *) (arg0 + 0x11C) = lbl_80387A98;
    } else {
        *(f32 *) (arg0 + 0x11C) = lbl_80387A9C;
    }
    temp_r3_4 = *(u32 *) (arg0 + 0x180) + (s32) (lbl_80387AB0 * (lbl_80387AB4 / lbl_80385AF8));
    *(u32 *) (arg0 + 0x180) = temp_r3_4;
    temp_ret = fn_8015EFD0(temp_r3_4);
    *(f32 *) (arg0 + 0x16C) = (lbl_80387AAC * temp_ret) + lbl_80387AAC;
    if (*(s32 *) (arg0 + 0x184) == 0) {
        *(f32 *) (arg0 + 0x130) = lbl_80387AB8;
        return;
    }
    *(f32 *) (arg0 + 0x130) = lbl_80387ABC;
}
