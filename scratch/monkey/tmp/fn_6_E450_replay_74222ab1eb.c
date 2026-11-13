#include "types.h"

M2C_UNK fn_6_C108(M2C_UNK, s32, M2C_UNK *);         /* extern */
u64 fn_6_C1B8(s32, s32, M2C_UNK, M2C_UNK *);        /* extern */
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
__declspec(section ".data") extern f32 lbl_6_rodata_7C4;
__declspec(section ".data") extern f32 lbl_6_rodata_7C8;
__declspec(section ".data") extern f32 lbl_6_rodata_7CC;
__declspec(section ".data") extern f32 lbl_6_rodata_7F0;
__declspec(section ".data") extern f32 lbl_6_rodata_7F4;
__declspec(section ".data") extern f32 lbl_6_rodata_7F8;
__declspec(section ".data") extern f32 lbl_6_rodata_7FC;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_800;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_80C;
__declspec(section ".data") extern f32 lbl_6_rodata_834;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_838;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_86C;
__declspec(section ".data") extern f32 lbl_6_rodata_874;
__declspec(section ".data") extern f32 lbl_6_rodata_878;
__declspec(section ".data") extern f32 lbl_6_rodata_87C;
__declspec(section ".data") extern f32 lbl_6_rodata_880;
__declspec(section ".data") extern f32 lbl_6_rodata_884;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_888;
__declspec(section ".data") extern f32 lbl_6_rodata_894;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_898;
__declspec(section ".data") extern f32 lbl_6_rodata_8A4;
__declspec(section ".data") extern f32 lbl_6_rodata_8A8;
__declspec(section ".data") extern f32 lbl_6_rodata_8AC;
__declspec(section ".data") extern f32 lbl_6_rodata_8B0;
__declspec(section ".data") extern f32 lbl_6_rodata_8B4;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_8B8;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_8C4;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_8CC;
extern M2C_UNK lbl_802A2D0C;

void fn_6_E450(void *arg0) {
    M2C_UNK sp14;
    M2C_UNK sp8;
    M2C_UNK *var_r5;
    f32 *var_r3_2;
    f32 *var_r4;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f29_3;
    f32 temp_f29_4;
    f32 temp_f29_5;
    f32 temp_f29_6;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f31;
    f32 var_f1;
    s32 *var_r27;
    s32 *var_r29;
    s32 temp_r25;
    s32 temp_r25_2;
    s32 temp_r26;
    s32 temp_r27;
    s32 temp_r29;
    s32 temp_r29_2;
    s32 temp_r30;
    s32 var_r25;
    s32 var_r25_2;
    s32 var_r26;
    s32 var_r28;
    u32 temp_ret;
    u8 temp_r0;
    u8 temp_r3;
    u8 var_r3;

    M2C_FIELD((M2C_FIELD(M2C_FIELD(arg0, void **, 0x1D4), s32 *, 0x10) + (M2C_FIELD(arg0, s32 *, 0x98) * 0x10)), s8 *, 8) = 1;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x88) == 1) {
        fn_801775E4();
        fn_8017703C(lbl_6_rodata_790, lbl_6_rodata_790, lbl_6_rodata_794, lbl_6_rodata_798, lbl_6_rodata_790, lbl_6_rodata_79C);
        fn_800A7134((s32) &lbl_6_rodata_79C, (s32) (u32) (u64) fn_80180218(0x2000U, lbl_6_rodata_7A0, lbl_6_rodata_7A4, lbl_6_rodata_7A8, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */)), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
        fn_800A7134((s32) &lbl_6_rodata_79C, (s32) (u32) fn_6_C1B8(0, 9, 0x280, &lbl_6_rodata_7AC), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
        temp_r0 = M2C_FIELD(arg0, u8 *, 0x50);
        if ((s32) temp_r0 < 0x4F) {
            if ((s32) temp_r0 < 0x4D) {

            } else {
                fn_800A70F4((s32) &lbl_6_rodata_79C, (s32) (u32) fn_6_C1B8(0xCD, 0x36, 0xF0, &lbl_6_rodata_86C));
                fn_800A719C(0x1B, 0x37);
                fn_800A70F4((s32) &lbl_6_rodata_79C, (s32) (u32) (u64) fn_800A6CF4(0x96U, M2C_BITWISE(f32, fn_8001C924((u32) (s8) M2C_FIELD(arg0, u8 *, 0x2FD))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                fn_800A8DF0((s32) &lbl_6_rodata_79C, M2C_ERROR(/* Read from unset register $r4 */));
                var_r4 = &lbl_6_rodata_878;
                temp_r30 = fn_8001CAB4((s32) (s8) M2C_FIELD(arg0, u8 *, 0x2FD));
                temp_f31 = lbl_6_rodata_87C;
                *((s32 *) &temp_f30) = lbl_6_rodata_878;
                var_r28 = 0;
                temp_r29 = (s32) lbl_6_rodata_874;
                do {
                    if (var_r28 == (s32) M2C_FIELD(arg0, u8 *, 0x301)) {
                        var_r4 = (f32 *) (u32) (u64) fn_800A0FF0(0x10020083U, (u32) temp_r29, (u32) (s32) ((((f32) var_r28 * lbl_6_rodata_87C) + lbl_6_rodata_878) - lbl_6_rodata_7F8), 0x10020000U, M2C_ERROR(/* Read from unset register $r7 */), M2C_FIELD(arg0, f32 *, 0xB4), lbl_6_rodata_880, lbl_6_rodata_79C, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
                    }
                    var_r3 = 0;
                    if ((var_r28 == 0) || ((s8) M2C_FIELD(temp_r30, u8 *, 0x13) >= 1)) {
                        var_r3 = 1;
                    }
                    if (var_r3 != 0) {
                        var_r3_2 = &lbl_6_rodata_79C;
                    } else {
                        var_r3_2 = &lbl_6_rodata_884;
                    }
                    fn_800A7134((s32) var_r3_2, (s32) var_r4, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
                    fn_801F7320((u32) &sp14, (u32) &lbl_6_rodata_888, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    var_r4 = (f32 *) (u32) fn_6_C1B8(temp_r29, (s32) (((f32) var_r28 * temp_f31) + temp_f30), 0x96, &sp14);
                    var_r28 += 1;
                } while (var_r28 < 2);
                fn_800A7134((s32) &lbl_6_rodata_79C, (s32) var_r4, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
                fn_800A8E04((s32) &lbl_6_rodata_79C, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
                var_r27 = &lbl_6_data_B7C;
                var_r25 = 0;
                var_r29 = &lbl_6_data_B68;
                do {
                    fn_800A719C(*var_r29, *var_r27);
                    fn_800A6738(M2C_BITWISE(f32, fn_8001C644((u32) (s8) M2C_FIELD(arg0, u8 *, 0x2FD), (4 - var_r25) & ~-((var_r25 == 0) & 1), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    var_r25 += 1;
                    var_r29 += 4;
                    var_r27 += 4;
                } while (var_r25 < 4);
                fn_800A719C(M2C_FIELD(&lbl_6_data_B68, s32 *, 0x10), M2C_FIELD(&lbl_6_data_B7C, s32 *, 0x10));
                temp_f1 = M2C_BITWISE(f32, fn_800A6738(M2C_BITWISE(f32, fn_8001C51C((u32) (s8) M2C_FIELD(arg0, u8 *, 0x2FD), -1U)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                temp_r3 = M2C_FIELD(arg0, u8 *, 0x301);
                if ((temp_r3 == 0) || ((s8) M2C_FIELD(temp_r30, u8 *, 0x13) < 0xA)) {
                    if (temp_r3 == 0) {

                    }
                    temp_f29 = lbl_6_rodata_894;
                    fn_801F7320((u32) &sp14, (u32) &lbl_6_rodata_838, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    fn_6_C1B8(0xCD, 0x62, 0x190, &sp14);
                    temp_f29_2 = temp_f29 + lbl_6_rodata_834;
                    temp_r26 = (s32) temp_f29_2;
                    fn_801F7320((u32) &sp14, (u32) &lbl_6_rodata_898, M2C_BITWISE(f32, fn_800A8E6C(0xCD, temp_r26)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    temp_f1_2 = M2C_BITWISE(f32, fn_6_C1B8(0xCD, temp_r26, 0x190, &sp14));
                    if ((u8) M2C_FIELD(arg0, u8 *, 0x301) == 1) {
                        temp_f29_3 = temp_f29_2 + lbl_6_rodata_834 + lbl_6_rodata_834;
                        fn_801F7320((u32) &sp14, (u32) &lbl_6_rodata_800, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                        temp_r29_2 = (s32) temp_f29_3;
                        fn_6_C108(0x115, temp_r29_2, &sp14);
                        temp_ret = fn_800A8E98(M2C_FIELD(arg0, u32 *, 0x4C), (u32) &sp14, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
                        temp_f29_4 = lbl_6_rodata_8A4 + (lbl_6_rodata_8A8 + (lbl_6_rodata_8AC + (f32) fn_800A8534(temp_ret, (u32) (u64) temp_ret, M2C_ERROR(/* Read from unset register $r5 */), M2C_BITWISE(f32, temp_ret), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */))));
                        fn_800A1160(0x1002007BU, (u32) (s32) temp_f29_4, (u32) temp_r29_2, (u32) &lbl_6_rodata_8A4, 0x10020000U, lbl_6_rodata_79C, lbl_6_rodata_8A8, lbl_6_rodata_8A4, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
                        fn_800A719C((s32) (lbl_6_rodata_8B0 + temp_f29_4), temp_r29_2);
                        fn_800A6738(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    }
                } else {
                    temp_f29_5 = lbl_6_rodata_894;
                    temp_f29_6 = temp_f29_5 + lbl_6_rodata_834;
                    fn_801F7320((u32) &sp14, (u32) &lbl_6_rodata_800, M2C_BITWISE(f32, fn_6_C1B8(0xCD, (s32) lbl_6_rodata_8B4, 0x190, &lbl_6_rodata_8B8)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    fn_6_C1B8(0xCD, (s32) temp_f29_6, 0x190, &sp14);
                    temp_r25 = (s32) (temp_f29_6 + lbl_6_rodata_834);
                    fn_800A1160(0x1002007BU, 0x174U, (u32) temp_r25, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), lbl_6_rodata_79C, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
                    fn_800A719C(0x196, temp_r25);
                    fn_800A6738(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                }
                if ((u8) M2C_FIELD(arg0, u8 *, 0x50) != 0x4E) {
                    var_r5 = &lbl_6_rodata_8CC;
                    if ((u8) M2C_FIELD(arg0, u8 *, 0x301) == 0) {
                        var_r5 = &lbl_6_rodata_8C4;
                    }
                    fn_6_C108(0x1B, 0x17B, var_r5);
                }
            }
        }
        if ((s32) M2C_FIELD(arg0, u8 *, 0x50) != 0x4E) {

        } else {
            temp_r25_2 = (s32) lbl_6_rodata_7C4;
            fn_800A1160(0x10020081U, (u32) temp_r25_2, (u32) (s32) lbl_6_rodata_7C8, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), lbl_6_rodata_79C, M2C_BITWISE(f32, (s32) lbl_6_rodata_7C4), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
            fn_800A719C(temp_r25_2, (s32) lbl_6_rodata_7CC);
            if ((u8) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 1) {

            }
            fn_800A6CF4(0xB4U, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            temp_f2 = lbl_6_rodata_7F4 + (f32) (M2C_FIELD(arg0, u8 *, 0x303) * 0x24);
            var_f1 = M2C_BITWISE(f32, fn_800A1160(0x10020083U, (u32) (s32) lbl_6_rodata_7F0, (u32) (s32) (temp_f2 - lbl_6_rodata_7F8), (u32) &lbl_6_rodata_7F4, M2C_ERROR(/* Read from unset register $r7 */), M2C_FIELD(arg0, f32 *, 0xB4), temp_f2, lbl_6_rodata_7F4, M2C_BITWISE(f32, (s32) lbl_6_rodata_7F0), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */)));
            var_r25_2 = 0;
            temp_f30_2 = lbl_6_rodata_7F4;
            var_r26 = 0;
            temp_r27 = (s32) lbl_6_rodata_7FC;
            do {
                fn_801F7320((u32) &sp8, (u32) &lbl_6_rodata_800, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                var_f1 = M2C_BITWISE(f32, fn_6_C1B8(temp_r27, (s32) (temp_f30_2 + (f32) var_r26), 0xD8, &sp8));
                var_r25_2 += 1;
                var_r26 += 0x24;
            } while (var_r25_2 < 3);
            fn_801F7320((u32) &sp14, (u32) &lbl_6_rodata_80C, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            fn_6_C108(0x1B, 0x17B, &sp14);
        }
        fn_80177604();
    }
}
