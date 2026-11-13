#include "types.h"

M2C_UNK memcpy(s32, s32, M2C_UNK);                  /* extern */
extern void *lbl_7_bss_10;
__declspec(section ".data") extern M2C_UNK lbl_7_data_4E0;
__declspec(section ".data") extern f32 lbl_7_rodata_1B4;
__declspec(section ".data") extern f32 lbl_7_rodata_1BC;
__declspec(section ".data") extern f32 lbl_7_rodata_1C0;
__declspec(section ".data") extern f32 lbl_7_rodata_1C4;
__declspec(section ".data") extern f32 lbl_7_rodata_1C8;
__declspec(section ".data") extern f32 lbl_7_rodata_1CC;
__declspec(section ".data") extern f32 lbl_7_rodata_1D0;
__declspec(section ".data") extern M2C_UNK lbl_7_rodata_1D4;
__declspec(section ".data") extern f32 lbl_7_rodata_1DC;
__declspec(section ".data") extern M2C_UNK lbl_7_rodata_1EC;
__declspec(section ".data") extern M2C_UNK lbl_7_rodata_1F0;
__declspec(section ".data") extern f32 lbl_7_rodata_1F4;
__declspec(section ".data") extern f32 lbl_7_rodata_1F8;
extern M2C_UNK lbl_8022BE28;
extern M2C_UNK lbl_802A2D0C;

void fn_7_4B4C(u8 *arg0) {
    M2C_UNK sp8;
    M2C_UNK *var_r3;
    M2C_UNK *var_r4;
    f32 temp_f1;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r22;
    s32 temp_r23;
    s32 var_r24;
    s32 var_r25;
    s32 var_r26;
    s32 var_r28;
    u32 temp_ret_2;
    u32 temp_ret;

    M2C_FIELD((M2C_FIELD(M2C_FIELD(arg0, void **, 0x2CC), s32 *, 0x10) + (M2C_FIELD(arg0, s32 *, 0xAC) * 0x10)), s8 *, 8) = 1;
    fn_801775E4();
    fn_8017703C(lbl_7_rodata_1BC, lbl_7_rodata_1BC, lbl_7_rodata_1C0, lbl_7_rodata_1C4, lbl_7_rodata_1BC, lbl_7_rodata_1B4);
    fn_800A7134((s32) &lbl_7_rodata_1B4, (s32) (u32) (u64) fn_801803D0(0x1555U, lbl_7_rodata_1C8, lbl_7_rodata_1CC, lbl_7_rodata_1D0), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
    fn_800A8E6C(0, 0xA);
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) != 1) {
        fn_800A8DA8(0x18);
        fn_800A8D94(0, 0);
    } else {
        fn_800A8DA8(0x25);
        fn_800A8D94(0, 0);
    }
    temp_ret = fn_800A8E98(M2C_FIELD(lbl_7_bss_10, u32 *, 0x210), (u32) &lbl_7_rodata_1D4, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
    fn_800A8278(0x280U, temp_ret, 3U, M2C_BITWISE(f32, temp_ret), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
    fn_8015D1C4();
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_r0 < 0xC) {
        if (temp_r0 != 1) {

        } else {
            goto block_8;
        }
    } else if ((temp_r0 < 0xF) != 0) {
block_8:
        fn_801800C4((u32) ((u8 *)&lbl_7_data_4E0 + 0x210), (u32) ((u8 *)&lbl_7_data_4E0 + 0x220), (u32) ((u8 *)&lbl_7_data_4E0 + 0x230));
        fn_80160D18(0, (s32) &lbl_7_rodata_1BC, M2C_ERROR(/* Read from unset register $r5 */));
        fn_801781FC(M2C_FIELD(arg0, u32 *, 0x200), (u32) (arg0 + 0x300), 0U);
        fn_8017A544(M2C_FIELD(arg0, s32 *, 0x204), (s32) M2C_FIELD(arg0, u32 *, 0x200), (s32) (arg0 + 0x300), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
        var_r24 = 0;
        var_r25 = 0;
        var_r26 = 0;
loop_10:
        if (var_r24 < (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x300), u16 *, 2)) {
            temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x204);
            memcpy(temp_r0_2 + var_r26, temp_r0_2 + (var_r25 + 0x40), 0x40);
            var_r25 += 0x80;
            var_r26 += 0x40;
            var_r24 += 1;
            goto loop_10;
        }
        fn_8015CD34();
        fn_8015D974(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */));
        fn_80162108();
        fn_8015CD98();
        fn_800AFD24((s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x300), u16 *, 2) >> 1, M2C_FIELD(arg0, s32 *, 0x208), M2C_FIELD(arg0, s32 *, 0x204));
        fn_8015CD34();
        fn_8015D974(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */));
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x224);
        if (temp_f1 < lbl_7_rodata_1CC) {
            fn_801621B0((s32) M2C_FIELD(&lbl_8022BE28, s16 *, 0x30), (s32) (&lbl_8022BE28 + 0x30));
        } else {
            fn_80162250((u32) M2C_FIELD(&lbl_8022BE28, s16 *, 0x30), (u32) M2C_FIELD((&lbl_8022BE28 + 0x30), s16 *, 2), temp_f1, lbl_7_rodata_1DC * M2C_FIELD(arg0, f32 *, 0x228));
        }
        fn_8015CD98();
        fn_80162418((s32) M2C_FIELD(&lbl_8022BE28, s16 *, 0), M2C_FIELD(arg0, s32 *, 0x204), M2C_ERROR(/* Read from unset register $r5 */));
    }
    temp_r0_3 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_r0_3 < 0xF) {
        if (temp_r0_3 < 0xD) {

        } else {
            var_r4 = &lbl_7_rodata_1EC;
            var_r3 = &lbl_7_rodata_1F0;
            var_r28 = 0;
loop_20:
            if (var_r28 < (s8) M2C_FIELD(arg0, u8 *, 0x272)) {
                fn_800A7134((s32) var_r3, (s32) var_r4, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
                temp_r22 = (var_r28 / 5) * 0x1A9;
                temp_r23 = (var_r28 % 5) * 0x3C;
                fn_800A719C(temp_r22 + 0x1E, temp_r23 + 0x55);
                fn_801F7320((u32) &sp8, (u32) &lbl_7_rodata_1EC, M2C_BITWISE(f32, fn_800A6738(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                fn_800A719C((temp_r22 + 0x96) - fn_800A6FE8((u32) &sp8), temp_r23 + 0x6F);
                temp_ret_2 = fn_800A6738(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                var_r3 = (int *)(temp_ret_2);
                var_r4 = (M2C_UNK *) (u32) (u64) temp_ret_2;
                var_r28 += 1;
                goto loop_20;
            }
        }
    }
    fn_80177604();
    fn_8018079C(lbl_7_rodata_1BC, lbl_7_rodata_1C0, lbl_7_rodata_1C4, lbl_7_rodata_1BC, lbl_7_rodata_1F4, lbl_7_rodata_1F8);
}
