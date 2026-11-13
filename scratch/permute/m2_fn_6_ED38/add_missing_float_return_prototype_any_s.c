#include "types.h"

M2C_UNK fn_6_C108(M2C_UNK, M2C_UNK, M2C_UNK *);     /* extern */
u64 fn_6_C1B8(s32, s32, s32, M2C_UNK *);            /* extern */
__declspec(section ".data") extern s32 lbl_6_data_B68;
__declspec(section ".data") extern s32 lbl_6_data_B7C;
__declspec(section ".data") extern f32 lbl_6_rodata_790;
__declspec(section ".data") extern f32 lbl_6_rodata_794;
__declspec(section ".data") extern f32 lbl_6_rodata_798;
__declspec(section ".data") extern f32 lbl_6_rodata_79C;
__declspec(section ".data") extern f32 lbl_6_rodata_7A0;
__declspec(section ".data") extern f32 lbl_6_rodata_7A4;
__declspec(section ".data") extern f32 lbl_6_rodata_7A8;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_7AC;
__declspec(section ".data") extern f32 lbl_6_rodata_7F8;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_820;
__declspec(section ".data") extern f32 lbl_6_rodata_874;
__declspec(section ".data") extern f32 lbl_6_rodata_87C;
__declspec(section ".data") extern f32 lbl_6_rodata_880;
__declspec(section ".data") extern f32 lbl_6_rodata_884;
__declspec(section ".data") extern f32 lbl_6_rodata_8E0;
__declspec(section ".data") extern f32 lbl_6_rodata_8E4;
__declspec(section ".data") extern f32 lbl_6_rodata_8E8;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_8EC;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_8F8;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_900;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_908;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_910;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_918;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_920;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_928;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_930;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_938;

void fn_6_ED38(void *__restrict arg0) {
    M2C_UNK sp8;
    f32 *var_r3;
    f32 temp_f30;
    f32 temp_f31;
    s32 *var_r25;
    s32 *var_r28;
    s32 temp_r28;
    s32 temp_r29;
    s32 var_r23;
    s32 var_r27;
    s32 var_r30;
    u32 temp_r0_3;
    u32 var_ctr;
    u32 var_ctr_2;
    u32 var_r3_2;
    u64 temp_ret;
    u8 temp_r0;
    u8 temp_r0_2;
    void *__restrict temp_r3;

    M2C_FIELD((M2C_FIELD(M2C_FIELD(arg0, void **, 0x1D4), s32 *, 0x10) + (M2C_FIELD(arg0, s32 *, 0x98) * 0x10)), s8 *, 8) = 1;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x88) == 1) {
        fn_801775E4();
        fn_8017703C(lbl_6_rodata_790, lbl_6_rodata_790, lbl_6_rodata_794, lbl_6_rodata_798, lbl_6_rodata_790, lbl_6_rodata_79C);
        fn_800A7134((s32) &lbl_6_rodata_79C, (s32) (u32) (u64) fn_80180218(0x2000U, lbl_6_rodata_7A0, lbl_6_rodata_7A4, lbl_6_rodata_7A8, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */)), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
        fn_800A7134((s32) &lbl_6_rodata_79C, (s32) (u32) fn_6_C1B8(0, 9, 0x280, &lbl_6_rodata_7AC), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
        if ((s32) M2C_FIELD(arg0, u8 *, 0x50) != 0x4A) {

        } else {
            fn_800A70F4((s32) &lbl_6_rodata_79C, M2C_ERROR(/* Read from unset register $r4 */));
            temp_r29 = (s32) lbl_6_rodata_874;
            fn_800A719C(temp_r29, (s32) lbl_6_rodata_8E0);
            temp_r28 = (s32) lbl_6_rodata_8E4;
            fn_800A70F4((s32) &lbl_6_rodata_79C, (s32) (u32) (u64) fn_800A6CF4((u32) temp_r28, M2C_BITWISE(f32, fn_8001C924((u32) (s8) M2C_FIELD(arg0, u8 *, 0x2FD))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
            temp_r3 = (void *)(fn_8001CAB4((s32) (s8) M2C_FIELD(arg0, u8 *, 0x2FD)));
            temp_r0 = M2C_FIELD(temp_r3, u8 *, 0x14);
            if ((s8) temp_r0 >= 0xA) {
                var_r30 = 3;
            } else {
                var_r30 = ((s8) temp_r0 >= 1) + 1;
            }
            temp_f30 = lbl_6_rodata_87C;
            temp_f31 = lbl_6_rodata_8E8;
            var_r27 = 0;
            do {
                if (var_r27 == (s32) M2C_FIELD(arg0, u8 *, 0x300)) {
                    fn_800A0FF0(0x10020083U, (u32) temp_r29, (u32) (s32) ((((f32) lbl_6_rodata_87C * var_r27) + lbl_6_rodata_8E8) - lbl_6_rodata_7F8), 0x10020000U, M2C_ERROR(/* Read from unset register $r7 */), M2C_FIELD(arg0, f32 *, 0xB4), lbl_6_rodata_880, lbl_6_rodata_79C, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
                }
                if (var_r27 < var_r30) {
                    var_r3 = &lbl_6_rodata_79C;
                } else {
                    var_r3 = &lbl_6_rodata_884;
                }
                fn_800A7134((s32) var_r3, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
                fn_801F7320((u32) &sp8, (u32) &lbl_6_rodata_8EC, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                /* add `extern f32 fn_6_C1B8(s32);` at file scope if retail shows a bare `bl` with no conversion */
                temp_ret = fn_6_C1B8(temp_r29, (s32) (((f32) var_r27 * temp_f30) + temp_f31), temp_r28, &sp8);
                fn_800A7134(temp_ret, (s32) (u32) temp_ret, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
                var_r27 += 1;
            } while (var_r27 < 3);
            var_r25 = &lbl_6_data_B7C;
            var_r23 = 0;
            var_r28 = &lbl_6_data_B68;
            do {
                fn_800A719C(*var_r28, *var_r25);
                fn_800A6738(M2C_BITWISE(f32, fn_8001C644((u32) (s8) M2C_FIELD(arg0, u8 *, 0x2FD), (4 - var_r23) & ~-((var_r23 == 0) & 1), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                var_r23 += 1;
                var_r28 += 4;
                var_r25 += 4;
            } while (var_r23 < 4);
            fn_800A719C(M2C_FIELD(&lbl_6_data_B68, s32 *, 0x10), M2C_FIELD(&lbl_6_data_B7C, s32 *, 0x10));
            fn_800A6738(M2C_BITWISE(f32, fn_8001C51C((u32) (s8) M2C_FIELD(arg0, u8 *, 0x2FD), -1U)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            temp_r0_2 = M2C_FIELD(arg0, u8 *, 0x300);
            switch ((s32) temp_r0_2) {              /* irregular */
            case 0:
                fn_6_C1B8(0xCD, 0x36, 0xF0, &lbl_6_rodata_8F8);
                if ((s8) M2C_FIELD(temp_r3, u8 *, 0x14) == 0) {
                    fn_6_C1B8(0xCD, 0x5F, 0x190, &lbl_6_rodata_900);
                } else {
                    fn_6_C1B8(0xCD, 0x5F, 0x190, &lbl_6_rodata_908);
                    fn_800A719C(0xCD, 0x80);
                    if ((u16) M2C_FIELD(temp_r3, u16 *, 0x62) != 0) {
                        fn_800A7134((s32) &lbl_6_rodata_79C, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
                    } else {
                        fn_800A7134((s32) &lbl_6_rodata_79C, (s32) &lbl_6_rodata_884, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
                    }
                    fn_800A7134((s32) &lbl_6_rodata_79C, (s32) (u32) (u64) fn_800A6CF4(0x190U, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
                }
                fn_6_C108(0x1B, 0x17B, &lbl_6_rodata_910);
                break;
            case 1:
                fn_6_C1B8(0xCD, 0x36, 0xF0, &lbl_6_rodata_820);
                var_r3_2 = 0xA - 0;
                if (0 < 0xA) {
                    temp_r0_3 = var_r3_2 >> 3U;
                    var_ctr = temp_r0_3;
                    if (temp_r0_3 != 0) {
                        do {
                            var_ctr -= 1;
                        } while (var_ctr != 0);
                        var_r3_2 &= 7;
                        if (var_r3_2 != 0) {
                            goto block_32;
                        }
                    } else {
block_32:
                        var_ctr_2 = var_r3_2;
                        do {
                            var_ctr_2 -= 1;
                        } while (var_ctr_2 != 0);
                    }
                }
                fn_6_C1B8(0xCD, 0x5F, 0x190, &lbl_6_rodata_918);
                fn_800A719C(0xCD, 0x80);
                if ((u16) M2C_FIELD(temp_r3, u16 *, 0x64) != 0) {
                    fn_800A7134((s32) &lbl_6_rodata_79C, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
                } else {
                    fn_800A7134((s32) &lbl_6_rodata_79C, (s32) &lbl_6_rodata_884, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
                }
                fn_800A7134((s32) &lbl_6_rodata_79C, (s32) (u32) (u64) fn_800A6CF4(0x190U, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
                fn_6_C108(0x1B, 0x17B, &lbl_6_rodata_920);
                break;
            case 2:
                fn_6_C1B8(0xCD, 0x36, 0xF0, &lbl_6_rodata_928);
                if ((s8) M2C_FIELD(temp_r3, u8 *, 0x6D) == 0) {
                    fn_6_C1B8(0xCD, 0x5F, 0x190, &lbl_6_rodata_900);
                } else {
                    fn_6_C1B8(0xCD, 0x5F, 0x190, &lbl_6_rodata_930);
                    fn_800A719C(0xCD, 0x80);
                    if ((u16) M2C_FIELD(temp_r3, u16 *, 0x66) != 0) {
                        fn_800A7134((s32) &lbl_6_rodata_79C, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
                    } else {
                        fn_800A7134((s32) &lbl_6_rodata_79C, (s32) &lbl_6_rodata_884, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
                    }
                    fn_800A7134((s32) &lbl_6_rodata_79C, (s32) (u32) (u64) fn_800A6CF4(0x190U, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
                }
                fn_6_C108(0x1B, 0x17B, &lbl_6_rodata_938);
                break;
            }
        }
        fn_80177604();
    }
}
