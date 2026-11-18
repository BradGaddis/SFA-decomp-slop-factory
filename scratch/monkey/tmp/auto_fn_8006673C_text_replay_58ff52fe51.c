#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2F30;
__declspec(section ".data") extern M2C_UNK lbl_802B3A70;
extern u32 lbl_80385D84;
extern s32 lbl_80385D88;
extern s32 lbl_80385D8C;
extern s16 lbl_80385D98;
extern const f32 lbl_80387DA4;

u32 fn_8006673C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0) {
    f32 temp_f1;
    s16 temp_r0;
    s32 temp_r3;
    s32 temp_r4;
    s32 temp_r4_2;
    void *temp_r5;
    void *temp_r6;
    s16 phi_r0;
    s16 phi_r0_2;
    f32 phi_f1;
    f32 phi_f31;
    s32 phi_r0_3;

    f32 __m2c_bw1;
    lbl_80385D84 = -1U;
    lbl_80385D88 = -1;
    lbl_80385D8C = -1;
    phi_f1 = farg0;
    phi_f31 = farg0;
    if ((arg0 >= 0) && ((s32) arg0 < 0x200) && ((temp_r5 = (u8 *)&lbl_802B3A70 + (arg0 * 0x24), ((arg3 == 0) != 0)) || ((u32) M2C_FIELD(temp_r5, u32 *, 0xC) != arg3))) {
        temp_r3 = M2C_FIELD(temp_r5, s16 *, 0x1A) & arg4;
        if (!(temp_r3 & 0x3000) && (temp_r3 & 0xFFF)) {
            __m2c_bw1 = (fn_80066988((u32) M2C_FIELD(temp_r5, s16 *, 0x18), M2C_FIELD(temp_r5, u32 *, 4), M2C_FIELD(temp_r5, u32 *, 8), arg1, 0U, farg0, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
            temp_f1 = (*( f32 *)(void *)&__m2c_bw1);
            phi_f1 = temp_f1;
            phi_f31 = temp_f1;
        }
    }
    if ((s32) lbl_80385D88 >= 0) {
        lbl_80385D84 = arg0;
    }
    if (arg2 != 0) {
        M2C_FIELD(arg2, s16 *, 0) = (s16) lbl_80385D84;
        M2C_FIELD(arg2, s16 *, 4) = (s16) lbl_80385D88;
        if (((s32) lbl_80385D84 < 0) || ((s32) lbl_80385D84 >= 0x200) || (temp_r4 = lbl_80385D84 * 0x24, (((u32) *((u8 *)&lbl_802B3A70 + temp_r4) == 0U) != 0))) {
            phi_r0 = -1;
        } else {
            phi_r0 = M2C_FIELD(((u8 *)&lbl_802B3A70 + temp_r4), s16 *, 0x20);
        }
        M2C_FIELD(arg2, s16 *, 2) = phi_r0;
        if (((s32) arg0 < 0) || ((s32) arg0 >= 0x200)) {
            phi_r0_2 = lbl_80385D98;
        } else {
            temp_r0 = M2C_FIELD(((u8 *)&lbl_802B3A70 + (arg0 * 0x24)), s16 *, 0x18);
            if ((temp_r0 < 0) || (temp_r0 >= 0x2D0)) {
                phi_r0_2 = lbl_80385D98;
            } else {
                temp_r6 = (void *) (*((u8 *)&lbl_802B2F30 + (temp_r0 * 4)));
                if (temp_r6 == NULL) {
                    phi_r0_2 = lbl_80385D98;
                } else if (((s32) lbl_80385D88 < 0) || ((s32) lbl_80385D88 >= (s16) M2C_FIELD(temp_r6, s16 *, 0x20))) {
                    phi_r0_2 = lbl_80385D98;
                } else {
                    phi_r0_2 = (s16) (s8) *(M2C_FIELD(temp_r6, u8 ***, 0x50) + ((lbl_80385D88 * 0x10) + 8));
                }
            }
        }
        M2C_FIELD(arg2, s16 *, 6) = phi_r0_2;
        fn_80067098(arg0, (u32) lbl_80385D88, arg2 + 8, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), phi_f1, ((s32)0));
        M2C_FIELD(arg2, f32 *, 0x14) = (f32) M2C_FIELD(arg1, f32 *, 0);
        M2C_FIELD(arg2, f32 *, 0x18) = phi_f31;
        M2C_FIELD(arg2, f32 *, 0x1C) = (f32) M2C_FIELD(arg1, f32 *, 8);
        M2C_FIELD(arg2, f32 *, 0x2C) = (f32) lbl_80387DA4;
        fn_80066F38(arg2 + 0x20, (s32) lbl_80385D84);
        if (((s32) lbl_80385D84 < 0) || ((s32) lbl_80385D84 >= 0x200) || (temp_r4_2 = lbl_80385D84 * 0x24, (((u32) *((u8 *)&lbl_802B3A70 + temp_r4_2) == 0U) != 0))) {
            phi_r0_3 = 0;
        } else {
            phi_r0_3 = M2C_FIELD(((u8 *)&lbl_802B3A70 + temp_r4_2), s32 *, 0xC);
        }
        M2C_FIELD(arg2, s32 *, 0x30) = phi_r0_3;
    }
    return (*( u32 *)(void *)&(phi_f31));
}
