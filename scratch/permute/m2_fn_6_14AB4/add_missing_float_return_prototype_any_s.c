#include "types.h"

M2C_UNK fn_6_C108(M2C_UNK, M2C_UNK, M2C_UNK *);     /* extern */
u64 fn_6_C1B8(M2C_UNK, s32, M2C_UNK, M2C_UNK *);    /* extern */
__declspec(section ".data") extern f32 lbl_6_rodata_A00;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_BB4;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_C40;
__declspec(section ".data") extern f32 lbl_6_rodata_C58;
__declspec(section ".data") extern f32 lbl_6_rodata_C5C;
__declspec(section ".data") extern f32 lbl_6_rodata_C60;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_C8C;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_CAC;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_CB4;
__declspec(section ".data") extern f32 lbl_6_rodata_CC0;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_CC4;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_CCC;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_CD4;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_CDC;

void fn_6_14AB4(void *arg0, s32 arg2, s32 arg3) {
    M2C_UNK sp18;
    M2C_UNK sp8;
    f32 temp_f1;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    f32 var_f1;
    f32 var_f25;
    s32 temp_r0;
    s32 temp_r24;
    s32 temp_ret;
    s32 var_r25;
    s32 var_r26;
    s32 var_r4;
    s8 var_ctr_2;
    s8 var_r4_2;
    u32 temp_r0_2;
    u32 temp_ret_3;
    u32 var_ctr;
    u64 temp_ret_2;
    u8 var_r3;
    u8 var_r3_2;
    u8 var_r3_3;
    void *temp_r3;

    fn_800A7134((s32) arg0, (s32) &lbl_6_rodata_A00, arg2, arg3);
    fn_800A7134((s32) &lbl_6_rodata_A00, (s32) (u32) fn_6_C1B8(0, 9, 0x280, &lbl_6_rodata_CC4), ((s32)0), ((s32)0));
    fn_6_C108(0x46, 0x36, &lbl_6_rodata_C40);
    if (fn_8001CC7C() != 0) {
        if ((s32) M2C_FIELD(arg0, u8 *, 0x50) != 0x70) {
            return;
        }
        fn_800A719C(0x168, 0x36);
        fn_800A6CF4(0xA0U, M2C_BITWISE(f32, fn_8001C924((u32) (s8) M2C_FIELD(arg0, u8 *, 0x151))), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        if (fn_8001CC7C() >= 2) {
            fn_800A1160(0x10020010U, 0x14AU, 0x37U, ((s32)0), ((s32)0), M2C_FIELD(arg0, f32 *, 0xB4), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            fn_800A1160(0x10020011U, 0x208U, 0x37U, ((s32)0), ((s32)0), M2C_FIELD(arg0, f32 *, 0xB4), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        }
        fn_6_C1B8(0x1E, 0x6A, 0x168, &lbl_6_rodata_C8C);
        fn_6_C1B8(0x19C, 0x6A, 0xC2, &lbl_6_rodata_CCC);
        temp_ret = fn_8001CAB4((s32) (s8) M2C_FIELD(arg0, u8 *, 0x151));
        var_f1 = M2C_BITWISE(f32, temp_ret);
        temp_r3 = (void *) (temp_ret);
        if ((s8) M2C_FIELD(arg0, u8 *, 0x152) > 0) {
            var_f1 = M2C_BITWISE(f32, fn_800A1160(0x10020084U, 0xBEU, 0x80U, ((s32)0), ((s32)0), M2C_FIELD(arg0, f32 *, 0xB4), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
        }
        if ((s32) ((s8) M2C_FIELD(arg0, u8 *, 0x152) + 7) < (s32) ((s8) M2C_FIELD(temp_r3, u8 *, 0x14) + 3)) {
            var_f1 = M2C_BITWISE(f32, fn_800A1160(0x10020085U, 0xBEU, 0x184U, ((s32)0), ((s32)0), M2C_FIELD(arg0, f32 *, 0xB4), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
        }
        var_r25 = (s8) M2C_FIELD(arg0, u8 *, 0x152) + 1;
        temp_f27 = lbl_6_rodata_C5C;
        temp_f29 = lbl_6_rodata_C58;
        temp_f30 = lbl_6_rodata_C60;
        var_r26 = 0;
        temp_f31 = lbl_6_rodata_CC0;
loop_41:
        var_r4 = 7;
        temp_r0 = (s8) M2C_FIELD(temp_r3, u8 *, 0x14) + 3;
        if (temp_r0 <= 7) {
            var_r4 = temp_r0;
        }
        if (var_r26 < var_r4) {
            if (var_r25 == 1) {
                fn_801F7320((u32) &sp18, (u32) &lbl_6_rodata_BB4, M2C_BITWISE(f32, fn_801FA8E4((u32) &sp8, (u32) &lbl_6_rodata_CD4, ((s32)0), ((s32)0))), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                var_r3 = 0;
                var_f25 = (f32) fn_800A6FE8(&sp18);
                if (((s8) M2C_FIELD(temp_r3, u8 *, 0x14) == 0) || ((u16) M2C_FIELD(temp_r3, u16 *, 0x62) != 0)) {
                    var_r3 = 1;
                }
                if (var_r3 != 0) {

                }
            } else if (var_r25 == 2) {
                fn_801F7320((u32) &sp18, (u32) &lbl_6_rodata_BB4, M2C_BITWISE(f32, fn_801FA8E4((u32) &sp8, (u32) &lbl_6_rodata_CDC, ((s32)0), ((s32)0))), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                var_r3_2 = 0;
                var_f25 = (f32) fn_800A6FE8(&sp18);
                if (((s8) M2C_FIELD(temp_r3, u8 *, 0x6D) == 0) || ((u16) M2C_FIELD(temp_r3, u16 *, 0x66) != 0)) {
                    var_r3_2 = 1;
                }
                if (var_r3_2 != 0) {

                }
            } else if (var_r25 == temp_r0) {
  temp_f1 = M2C_BITWISE(f32, fn_801FA8E4((u32) &sp8, (u32) &lbl_6_rodata_CAC, ((s32)0), ((s32)0)));
   var_r4_2 = (s8) M2C_FIELD(temp_r3, u8 *, 0x14);
                if (var_r4_2 > 0) {
                    temp_r0_2 = (u32) var_r4_2 >> 3U;
                    var_ctr = temp_r0_2;
                    if (temp_r0_2 != 0) {
                        do {
                            var_ctr -= 1;
                        } while (var_ctr != 0);
                        var_r4_2 &= 7;
                        if (var_r4_2) {
                            goto block_29;
                        }
                    } else {
block_29:
                        var_ctr_2 = var_r4_2;
                        do {
                            var_ctr_2 -= 1;
                        } while (var_ctr_2 != 0);
                    }
                }
                fn_801F7320((u32) &sp18, (u32) &lbl_6_rodata_BB4, temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                var_r3_3 = 0;
                var_f25 = (f32) fn_800A6FE8(&sp18);
                if (((s8) M2C_FIELD(temp_r3, u8 *, 0x14) == 0) || ((u16) M2C_FIELD(temp_r3, u16 *, 0x64) != 0)) {
                    var_r3_3 = 1;
                }
                if (var_r3_3 != 0) {

                }
            } else {
                fn_801F7320((u32) &sp18, (u32) &lbl_6_rodata_BB4, M2C_BITWISE(f32, fn_801F7320((u32) &sp8, (u32) &lbl_6_rodata_CB4, var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0))), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                var_f25 = (f32) fn_800A6FE8(&sp18);
                if (M2C_FIELD(temp_r3, u16 *, 0x64) & (1 << (var_r25 - 3))) {

                }
            }
            temp_f26 = (temp_f27 * (f32) var_r26) + temp_f29;
            temp_r24 = (s32) temp_f26;
            temp_ret_2 = fn_6_C1B8(0x1E, temp_r24, 0x172, &sp8);
            fn_800A7134(temp_ret_2, (s32) (u32) temp_ret_2, ((s32)0), ((s32)0));
            fn_800A719C((s32) (temp_f30 - var_f25), temp_r24);
            /* add `extern f32 fn_800A6738(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_ret_3 = fn_800A6738(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            fn_800A7134(temp_ret_3, (s32) (u32) (u64) temp_ret_3, ((s32)0), ((s32)0));
            var_f1 = M2C_BITWISE(f32, fn_800A1160(0x1002007AU, 0x230U, (u32) (s32) (temp_f31 + temp_f26), ((s32)0), ((s32)0), lbl_6_rodata_A00, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
            var_r26 += 1;
            var_r25 += 1;
            goto loop_41;
        }
    }
}
