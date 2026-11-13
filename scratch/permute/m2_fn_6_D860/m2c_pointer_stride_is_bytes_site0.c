#include "types.h"

M2C_UNK fn_6_C108(M2C_UNK, M2C_UNK, M2C_UNK *);     /* extern */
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
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_7B4;
__declspec(section ".data") extern f32 lbl_6_rodata_7C4;
__declspec(section ".data") extern f32 lbl_6_rodata_7C8;
__declspec(section ".data") extern f32 lbl_6_rodata_7CC;
__declspec(section ".data") extern f32 lbl_6_rodata_7F0;
__declspec(section ".data") extern f32 lbl_6_rodata_7F4;
__declspec(section ".data") extern f32 lbl_6_rodata_7F8;
__declspec(section ".data") extern f32 lbl_6_rodata_7FC;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_800;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_80C;
extern M2C_UNK lbl_802A2D0C;

void fn_6_D860(void *arg0) {
    M2C_UNK sp14;
    M2C_UNK sp8;
    f32 temp_f2;
    f32 temp_f30;
    f32 var_f1;
    s32 *var_r26;
    s32 *var_r27;
    s32 temp_r26;
    s32 var_r28;
    s32 var_r30;
    s32 temp_r27;
    s32 var_r26_2;

    M2C_FIELD((M2C_FIELD(M2C_FIELD(arg0, void **, 0x1D4), s32 *, 0x10) + (M2C_FIELD(arg0, s32 *, 0x98) * 0x10)), s8 *, 8) = 1;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x88) == 1) {
        fn_801775E4();
        fn_8017703C(lbl_6_rodata_790, lbl_6_rodata_790, lbl_6_rodata_794, lbl_6_rodata_798, lbl_6_rodata_790, lbl_6_rodata_79C);
        fn_800A7134((s32) &lbl_6_rodata_79C, (s32) (u32) (u64) fn_80180218(0x2000U, lbl_6_rodata_7A0, lbl_6_rodata_7A4, lbl_6_rodata_7A8, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */)), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
        fn_800A7134((s32) &lbl_6_rodata_79C, (s32) (u32) fn_6_C1B8(0, 9, 0x280, &lbl_6_rodata_7AC), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
        if ((s32) M2C_FIELD(arg0, u8 *, 0x50) != 0x56) {

        } else {
            fn_800A70F4((s32) &lbl_6_rodata_79C, (s32) (u32) fn_6_C1B8(0xCD, 0x36, 0xF0, &lbl_6_rodata_7B4));
            fn_800A719C(0x1B, 0x37);
            fn_800A70F4((s32) &lbl_6_rodata_79C, (s32) (u32) (u64) fn_800A6CF4(0x96U, M2C_BITWISE(f32, fn_8001C924((u32) (s8) M2C_FIELD(arg0, u8 *, 0x2FD))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
            fn_8001CAB4((s32) (s8) M2C_FIELD(arg0, u8 *, 0x2FD));
            var_r27 = &lbl_6_data_B7C;
            var_r30 = 0;
            var_r26 = &lbl_6_data_B68;
            do {
                fn_800A719C(*var_r26, *var_r27);
                fn_800A6738(M2C_BITWISE(f32, fn_8001C644((u32) (s8) M2C_FIELD(arg0, u8 *, 0x2FD), (4 - var_r30) & ~-((var_r30 == 0) & 1), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                var_r30 += 1;
                var_r26 += 4;
                var_r27 += 4;
            } while (var_r30 < 4);
            fn_800A719C(M2C_FIELD(&lbl_6_data_B68, s32 *, 0x10), M2C_FIELD(&lbl_6_data_B7C, s32 *, 0x10));
            fn_800A6738(M2C_BITWISE(f32, fn_8001C51C((u32) (s8) M2C_FIELD(arg0, u8 *, 0x2FD), -1U)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            temp_r26 = (s32) lbl_6_rodata_7C4;
            fn_800A1160(0x10020081U, (u32) temp_r26, (u32) (s32) lbl_6_rodata_7C8, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), lbl_6_rodata_79C, M2C_BITWISE(f32, (s32) lbl_6_rodata_7C4), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
            fn_800A719C(temp_r26, (s32) lbl_6_rodata_7CC);
            if ((u8) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 1) {

            }
            fn_800A6CF4(0xB4U, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            temp_f2 = lbl_6_rodata_7F4 + (f32) (M2C_FIELD(arg0, u8 *, 0x303) * 0x24);
            var_f1 = M2C_BITWISE(f32, fn_800A1160(0x10020083U, (u32) (s32) lbl_6_rodata_7F0, (u32) (s32) (temp_f2 - lbl_6_rodata_7F8), (u32) &lbl_6_rodata_7F4, M2C_ERROR(/* Read from unset register $r7 */), M2C_FIELD(arg0, f32 *, 0xB4), temp_f2, lbl_6_rodata_7F4, M2C_BITWISE(f32, (s32) lbl_6_rodata_7F0), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */)));
            var_r28 = 0;
            temp_f30 = lbl_6_rodata_7F4;
            var_r26_2 = 0;
            temp_r27 = (s32) lbl_6_rodata_7FC;
            do {
                fn_801F7320((u32) &sp8, (u32) &lbl_6_rodata_800, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                var_f1 = M2C_BITWISE(f32, fn_6_C1B8(temp_r27, (s32) (temp_f30 + (f32) var_r26_2), 0xD8, &sp8));
                var_r28 += 1;
                var_r26_2 = (u8 *) var_r26_2 + 0x24;
            } while (var_r28 < 3);
            fn_801F7320((u32) &sp14, (u32) &lbl_6_rodata_80C, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            fn_6_C108(0x1B, 0x17B, &sp14);
        }
        fn_80177604();
    }
}
