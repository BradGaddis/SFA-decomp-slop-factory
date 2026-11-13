#include "types.h"

extern M2C_UNK fn_800FAF2C();            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8025EC50;
__declspec(section ".data") extern M2C_UNK lbl_8025EDB0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802DC610;
__declspec(section ".data") extern M2C_UNK lbl_802DCA10;
extern s32 lbl_80385B14;
extern const f32 lbl_8038A09C;
extern const f32 lbl_8038A0A0;
extern const f32 lbl_8038A0A4;
extern const f32 lbl_8038A0A8;
extern const f32 lbl_8038A0AC;
extern const f32 lbl_8038A0B0;
extern const f32 lbl_8038A0B4;
extern const f32 lbl_8038A0B8;
extern f32 lbl_8038A0BC;
extern f32 lbl_8038A0C0;
extern f32 lbl_8038A0C4;

void fn_8010A0BC(u32 arg0, f32 farg0) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))

    M2C_UNK *var_r28;
    M2C_UNK *var_r28_2;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f30;
    f32 temp_f4;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f2;
    s32 var_r27;
    s32 var_r29;

    __typeof__(fn_8015ECE4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))) __m2c_bw1;
    if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 0x10) && (a = (s32) lbl_80385B14;   /* once, before the first call that uses it */ <= 4)) {
        temp_f31 = lbl_8038A0A4;
        var_r28 = &lbl_802DC610;
        M2C_FIELD(arg0, f32 *, 0xA0) = (f32) *((u8 *)&lbl_8025EC50 + (M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) * 8));
        var_r27 = 0;
        M2C_FIELD(arg0, f32 *, 0xA4) = (f32) M2C_FIELD(((u8 *)&lbl_8025EC50 + (M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) * 8)), f32 *, 4);
loop_12:
        if (var_r27 < (s32) M2C_FIELD(arg0, s32 *, 0x94)) {
            fn_8001DA20(0U, (u32) &arg_sp10);
            fn_8015E8A8(&arg_sp10, &arg_sp10, var_r28);
            __m2c_bw1 = (fn_8015ECE4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
            temp_f30 = (*( f32 *)(void *)&__m2c_bw1);
            fn_8015D1C4();
            fn_8015EB54((u32) (var_r28 + 0x10), (u32) var_r28, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
            if ((M2C_FIELD(var_r28, f32 *, 0x18) < temp_f31) && (temp_f30 < M2C_FIELD(arg0, f32 *, 0xA4)) && (temp_f30 > M2C_FIELD(arg0, f32 *, 0xA0))) {
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0xD) || ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0x15)) {

                }
                fn_800FADE0(M2C_FIELD(var_r28, f32 *, 0x10) - lbl_8038A0A8, lbl_8038A0A8 + M2C_FIELD(var_r28, f32 *, 0x14), lbl_8038A0AC, lbl_8038A09C, lbl_8038A0A0);
                fn_800FAF2C(arg0 + 0x40, arg0 + 0x44, arg0 + 0x60, arg0 + 0x64);
                fn_8016F89C(arg0 + 0x40);
                temp_f4 = lbl_8038A0B4 + M2C_FIELD(var_r28, f32 *, 0x10);
                temp_f3 = lbl_8038A0B8 + M2C_FIELD(var_r28, f32 *, 0x14);
                temp_f1 = temp_f4 + (lbl_8038A0B0 * M2C_FIELD(var_r28, f32 *, 0x1C));
                temp_f2 = lbl_8038A0AC + M2C_FIELD(var_r28, f32 *, 0x18);
                M2C_FIELD(&lbl_8025EDB0, f32 *, 0) = temp_f4;
                temp_f0 = lbl_8038A0BC + temp_f3;
                M2C_FIELD(&lbl_8025EDB0, f32 *, 4) = temp_f3;
                M2C_FIELD(&lbl_8025EDB0, f32 *, 8) = temp_f2;
                M2C_FIELD(&lbl_8025EDB0, f32 *, 0x30) = temp_f1;
                M2C_FIELD(&lbl_8025EDB0, f32 *, 0x34) = temp_f3;
                M2C_FIELD(&lbl_8025EDB0, f32 *, 0x38) = temp_f2;
                M2C_FIELD(&lbl_8025EDB0, f32 *, 0x60) = temp_f1;
                M2C_FIELD(&lbl_8025EDB0, f32 *, 0x64) = temp_f0;
                M2C_FIELD(&lbl_8025EDB0, f32 *, 0x68) = temp_f2;
                M2C_FIELD(&lbl_8025EDB0, f32 *, 0x90) = temp_f4;
                M2C_FIELD(&lbl_8025EDB0, f32 *, 0x94) = temp_f0;
                M2C_FIELD(&lbl_8025EDB0, f32 *, 0x98) = temp_f2;
                M2C_FIELD(&lbl_8025EDB0, f32 *, 0xC0) = temp_f4;
                M2C_FIELD(&lbl_8025EDB0, f32 *, 0xC4) = temp_f3;
                M2C_FIELD(&lbl_8025EDB0, f32 *, 0xC8) = temp_f2;
                fn_80171A34((u32) &lbl_8025EDB0, 5U, 0x10000EC4U, 4U);
            }
            var_r28 += 0x20;
            var_r27 += 1;
            goto loop_12;
        }
        var_r29 = 0;
        var_r28_2 = &lbl_802DCA10;
        do {
            if ((u32) M2C_FIELD(var_r28_2, u32 *, 0x30) != 0U) {
                fn_8015D1C4();
                fn_8015EB54((u32) (var_r28_2 + 0x10), (u32) var_r28_2, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
                if (M2C_FIELD(var_r28_2, f32 *, 0x18) < lbl_8038A0A4) {
                    fn_800FADE0(M2C_FIELD(var_r28_2, f32 *, 0x10), M2C_FIELD(var_r28_2, f32 *, 0x14), lbl_8038A0AC, lbl_8038A0C0, lbl_8038A0C4);
                    M2C_FIELD(arg0, f32 *, 0x60) = (f32) M2C_FIELD(var_r28_2, f32 *, 0x20);
                    M2C_FIELD(arg0, f32 *, 0x64) = (f32) M2C_FIELD(var_r28_2, f32 *, 0x24);
                    M2C_FIELD(arg0, f32 *, 0x7C) = (f32) M2C_FIELD(var_r28_2, f32 *, 0x28);
                    fn_8016F89C(arg0 + 0x40);
                }
            }
            var_r29 += 1;
            var_r28_2 += 0x40;
        } while (var_r29 < 4);
    }
}
