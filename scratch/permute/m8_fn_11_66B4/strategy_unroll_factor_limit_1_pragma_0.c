#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern f32 fn_11_38D38();                      /* extern */
extern s32 fn_11_3D880();                           /* extern */
extern s32 fn_11_3D8E0();                               /* extern */
extern void fn_11_615C();
extern void fn_11_620C();
__declspec(section ".data") extern f32 lbl_11_rodata_770;
__declspec(section ".data") extern const f32 lbl_11_rodata_784;
__declspec(section ".data") extern f32 lbl_11_rodata_788;
__declspec(section ".data") extern f32 lbl_11_rodata_7A0;
__declspec(section ".data") extern f32 lbl_11_rodata_7A4;
extern M2C_UNK lbl_80223480;
extern f32 lbl_80385B08;

void fn_11_66B4(u32 arg0, void * __restrict arg1, f32 farg0, f32 farg1) {
    void *self = arg1;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f2;

    fn_8002010C(arg0, 1U, 0U, farg0, farg1);
    M2C_FIELD(arg0, s8 *, 0xAC) = 2;
    if ((u32) M2C_FIELD(arg0, u32 *, 0x144) != 0U) {
        goto block_2;
    }
    M2C_FIELD(arg0, s32 *, 0xA8) = 0x5F3;
    goto block_3;
block_2:
    M2C_FIELD(arg0, s32 *, 0xA8) = fn_11_3D880(1);
block_3:
    temp_f2 = M2C_FIELD(self, f32 *, 0);
    M2C_FIELD(arg0, M2C_UNK **, 0x20) = (int *) (&fn_11_620C);
    temp_f1 = M2C_FIELD(self, f32 *, 4);
    M2C_FIELD(arg0, M2C_UNK **, 0x2C) = (int *) (&fn_11_615C);
    temp_f0 = M2C_FIELD(self, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x80) = temp_f2;
    M2C_FIELD(arg0, f32 *, 0x84) = temp_f1;
    M2C_FIELD(arg0, f32 *, 0x88) = temp_f0;
    M2C_FIELD(arg0, f32 *, 0xD0) = temp_f2;
    M2C_FIELD(arg0, f32 *, 0xD4) = temp_f1;
    M2C_FIELD(arg0, f32 *, 0xD8) = temp_f0;
    M2C_FIELD(arg0, s32 *, 0xC0) = 0;
    M2C_FIELD(arg0, f32 *, 0xF0) = (f32) lbl_11_rodata_7A0;
    M2C_FIELD(arg0, f32 *, 0x100) = (f32) M2C_FIELD(&lbl_80223480, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x104) = (f32) M2C_FIELD(&lbl_80223480, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x108) = (f32) M2C_FIELD(&lbl_80223480, f32 *, 8);
    fn_80020BC4(arg0 + 0xE0);
    if ((u32) M2C_FIELD(arg0, u32 *, 0x144) == 0U) {
        goto block_16;
    }
    temp_f1_2 = fn_11_38D38(7U);
    if (!(temp_f1_2 < lbl_11_rodata_770)) {
        goto block_8;
    }
    M2C_FIELD(arg0, f32 *, 0xF8) = (f32) lbl_11_rodata_770;
    goto block_9;
block_8:
    M2C_FIELD(arg0, f32 *, 0xF8) = temp_f1_2;
block_9:
    temp_f1_3 = fn_11_38D38(M2C_FIELD(arg0, u32 *, 0x144), 6);
    ((s32)0);
    if (!(temp_f1_3 > lbl_11_rodata_770)) {
        goto block_11;
    }
    M2C_FIELD(arg0, f32 *, 0xF4) = (f32) lbl_11_rodata_7A4;
    goto block_12;
block_11:
    M2C_FIELD(arg0, f32 *, 0xF4) = temp_f1_3;
block_12:
    temp_f1_4 = fn_11_38D38(M2C_FIELD(arg0, u32 *, 0x144), 9);
    ((s32)0);
    if (!(temp_f1_4 > lbl_11_rodata_770)) {
        goto block_14;
    }
    M2C_FIELD(arg0, s32 *, 0x110) = 0x200;
    goto block_15;
block_14:
    M2C_FIELD(arg0, s32 *, 0x110) = (s32) ((lbl_11_rodata_784 * temp_f1_4 * lbl_80385B08) / lbl_11_rodata_788);
block_15:
    M2C_FIELD(arg0, s32 *, 0x114) = 0x10;
    M2C_FIELD(arg0, s32 *, 0x148) = fn_11_3D8E0(M2C_FIELD(arg0, u32 *, 0x144));
block_16:
    return;
}
