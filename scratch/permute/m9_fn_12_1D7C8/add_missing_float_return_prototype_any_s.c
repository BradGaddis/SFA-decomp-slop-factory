#include "types.h"

extern M2C_UNK fn_80011CCC();                      /* extern */
extern M2C_UNK fn_80014854();       /* extern */
extern void fn_12_1D2C0();
extern void fn_12_1D310();
extern void fn_12_1D314();
extern void fn_12_1D47C();
extern void fn_12_1D4A8();
__declspec(section ".data") extern f32 lbl_12_rodata_BB4;
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_BD0;
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_BDC;
__declspec(section ".data") extern f32 lbl_12_rodata_BE8;
__declspec(section ".data") extern f32 lbl_12_rodata_BEC;
__declspec(section ".data") extern f32 lbl_12_rodata_BF0;
extern M2C_UNK lbl_802B2900;

u32 fn_12_1D7C8(s32 arg0, void *arg1, void *arg2, u8 *arg3, f32 farg0, f32 farg1, f32 farg2) {
    f32 sp34;
    f32 sp30;
    f32 sp2C;
    u8 *phi_r31;
    f32 temp_f1;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f31;
    s32 temp_r22;
    s32 temp_r23;
    s32 temp_r25;
    s32 temp_r27;
    s32 phi_r27;
    s32 temp_r4;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_ret;
    void *temp_r26;
    u8 *phi_r26;
    s32 temp_r3_3;
    M2C_UNK sp8;
    u8 *phi_r30;
    u8 *phi_r29;
    s32 phi_r22;
    s32 phi_r23;
    s32 phi_r25;
    u8 *phi_r28;
    u8 *phi_r26_3;
    void *phi_r26_2;
    u8 *phi_r27_2;

    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x400);
    temp_r3 = temp_ret;
    if (temp_r3 != 0) {
        fn_8002010C(temp_r3, 2U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
        M2C_FIELD(temp_r3, s16 *, 0xE) = 0x3F0;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x1C) = &lbl_12_rodata_BDC;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_12_1D4A8);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x24) = (int *) (&fn_12_1D47C);
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_12_1D314);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *) (&fn_12_1D310);
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 2);
        M2C_FIELD(temp_r3, f32 *, 0x110) = (f32) M2C_FIELD(arg1, f32 *, 0);
        M2C_FIELD(temp_r3, f32 *, 0x114) = (f32) M2C_FIELD(arg1, f32 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0x118) = (f32) M2C_FIELD(arg1, f32 *, 8);
        M2C_FIELD(temp_r3, s16 *, 0x11C) = (s16) M2C_FIELD(arg2, s16 *, 0);
        M2C_FIELD(temp_r3, s16 *, 0x11E) = (s16) M2C_FIELD(arg2, s16 *, 2);
        M2C_FIELD(temp_r3, s16 *, 0x120) = (s16) M2C_FIELD(arg2, s16 *, 4);
        fn_800139B8(temp_r3 + 0xE0, temp_r3 + 0x11C, 4, temp_r3 + 0x110);
        M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(arg1, f32 *, 0);
        M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(arg1, f32 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(arg1, f32 *, 8);
        M2C_FIELD(temp_r3, s32 *, 0x90) = (s32) M2C_FIELD(arg2, s16 *, 0);
        M2C_FIELD(temp_r3, s32 *, 0x94) = (s32) M2C_FIELD(arg2, s16 *, 2);
        M2C_FIELD(temp_r3, s32 *, 0x98) = (s32) M2C_FIELD(arg2, s16 *, 4);
        fn_80011CCC(temp_r3 + 0x40, temp_r3 + 0xE0);
        M2C_FIELD(temp_r3, s16 *, 0x124) = 0;
        M2C_FIELD(temp_r3, f32 *, 0x130) = farg0;
        M2C_FIELD(temp_r3, f32 *, 0x134) = farg1;
        M2C_FIELD(temp_r3, f32 *, 0x138) = farg2;
        M2C_FIELD(temp_r3, s16 *, 0x122) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x128) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x12C) = 0;
        phi_r26 = (void *) temp_r3;
        phi_r27 = 0;
        do {
            /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_r3_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x400);
            if (temp_r3_2 != 0) {
                M2C_FIELD(temp_r3_2, s16 *, 0xE) = 0x218;
                M2C_FIELD(temp_r3_2, M2C_UNK **, 0x1C) = &lbl_12_rodata_BD0;
            }
            temp_r27 = phi_r27 + 1;
            M2C_FIELD(phi_r26, u32 *, 0x3DC) = temp_r3_2;
            phi_r26 += 4;
            phi_r27 = temp_r27;
        } while (temp_r27 < 5);
        temp_f28 = lbl_12_rodata_BB4;
        temp_f29 = lbl_12_rodata_BEC;
        temp_f31 = lbl_12_rodata_BF0;
        temp_f27 = lbl_12_rodata_BE8;
        phi_r22 = 0;
        phi_r25 = 0;
        phi_r28 = (void *) temp_r3;
        phi_r27_2 = arg3;
        phi_r26_2 = (void *) temp_r3;
        phi_r26_3 = (void *) temp_r3;
        do {
            phi_r31 = phi_r28;
            phi_r30 = phi_r27_2;
            phi_r29 = phi_r26_2;
            phi_r23 = 0;
loop_7:
            M2C_FIELD(phi_r31, s8 *, 0x145) = 0;
            M2C_FIELD(phi_r31, f32 *, 0x13C) = temp_f28;
            M2C_FIELD(phi_r31, f32 *, 0x140) = temp_f28;
            M2C_FIELD(phi_r31, s16 *, 0x146) = -1;
            M2C_FIELD(phi_r31, u8 *, 0x144) = (u8) *phi_r30;
            temp_r4 = M2C_FIELD(phi_r29, s32 *, 0x3DC);
            M2C_FIELD(phi_r31, s32 *, 0x148) = (s32) (temp_r4 + ((phi_r22 * 0x30) + 0x38));
            fn_80014854(&sp8, temp_r4, -1);
            temp_r3_3 = phi_r23 - 3;
            sp34 = temp_f28;
            temp_f1 = temp_f29 * (f32) temp_r3_3;
            sp2C = temp_f1;
            sp30 = (temp_f31 * (f32) (temp_r3_3 & 1)) + (temp_f27 * (f32) (3 - phi_r25));
            fn_800134B4(temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            temp_r22 = phi_r22 + 1;
            phi_r22 = temp_r22;
            phi_r22 = temp_r22;
            if (temp_r22 >= 0xA) {
                temp_r26 = phi_r26_3 + 4;
                phi_r29 += 4;
                phi_r22 = 0;
                phi_r22 = 0;
                phi_r26_2 = temp_r26;
                phi_r26_3 = temp_r26;
                phi_r26_3 = temp_r26;
            }
            temp_r23 = phi_r23 + 1;
            phi_r31 += 0x10;
            phi_r30 += 1;
            phi_r23 = temp_r23;
            if (temp_r23 < 7) {
                goto loop_7;
            }
            temp_r25 = phi_r25 + 1;
            phi_r25 = temp_r25;
            phi_r28 += 0x70;
            phi_r27_2 += 7;
        } while (temp_r25 < 6);
        M2C_FIELD(temp_r3, M2C_UNK **, 0xC4) = (int *) (&fn_12_1D2C0);
        M2C_FIELD(temp_r3, s16 *, 0xC8) = 0x20;
    }
    return temp_r3;
}
