#include "types.h"

extern M2C_UNK fn_11_42A34(); /* extern */
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_DA0;
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_DAC;
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_DB8;
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_DC8;
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_E88;
__declspec(section ".data") extern f32 lbl_11_rodata_E90;
__declspec(section ".data") extern f32 lbl_11_rodata_E98;
__declspec(section ".data") extern f32 lbl_11_rodata_EA4;
__declspec(section ".data") extern f32 lbl_11_rodata_EA8;
__declspec(section ".data") extern f32 lbl_11_rodata_EB0;
__declspec(section ".data") extern f32 lbl_11_rodata_EB4;
__declspec(section ".data") extern f32 lbl_11_rodata_EC0;
__declspec(section ".data") extern f32 lbl_11_rodata_EC4;
__declspec(section ".data") extern f32 lbl_11_rodata_EC8;
__declspec(section ".data") extern f32 lbl_11_rodata_ECC;
__declspec(section ".data") extern f32 lbl_11_rodata_ED0;
__declspec(section ".data") extern f32 lbl_11_rodata_ED4;
__declspec(section ".data") extern f32 lbl_11_rodata_ED8;
__declspec(section ".data") extern f32 lbl_11_rodata_EDC;

void fn_11_185F4(u8 const *arg0, void *arg1, s32 arg2, s32 arg3, u32 arg4, u32 arg5, u32 arg6) {
    u8 sp_frame[464] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(u32* *)(sp_frame - 0xC))
#define arg_sp18 (*(s32 *)(sp_frame - 0x8))
#define arg_sp1C (*(u32* *)(sp_frame - 0x4))
#define arg_sp20 (*(s32 *)(sp_frame + 0x0))
#define arg_sp24 (*(u32* *)(sp_frame + 0x4))
#define arg_sp28 (*(s32 *)(sp_frame + 0x8))
#define arg_sp2C (*(u32* *)(sp_frame + 0xC))
#define arg_sp30 (*(s32 *)(sp_frame + 0x10))
#define arg_sp34 (*(M2C_UNK *)(sp_frame + 0x14))
#define arg_sp3C (*(s32 *)(sp_frame + 0x1C))
#define arg_sp40 (*(s32 *)(sp_frame + 0x20))
#define arg_sp44 (*(M2C_UNK *)(sp_frame + 0x24))
#define arg_sp4C (*(s32 *)(sp_frame + 0x2C))
#define arg_sp50 (*(s32 *)(sp_frame + 0x30))
#define arg_sp54 (*(M2C_UNK *)(sp_frame + 0x34))
#define arg_sp5C (*(s32 *)(sp_frame + 0x3C))
#define arg_sp60 (*(s32 *)(sp_frame + 0x40))
#define arg_sp64 (*(u32* *)(sp_frame + 0x44))
#define arg_sp68 (*(u32 *)(sp_frame + 0x48))
#define arg_sp6C (*(s16 *)(sp_frame + 0x4C))
#define arg_sp70 (*(u16 *)(sp_frame + 0x50))
#define arg_sp74 (*(s32 *)(sp_frame + 0x54))
#define arg_sp78 (*(s32 *)(sp_frame + 0x58))
#define arg_sp7C (*(s32 *)(sp_frame + 0x5C))
#define arg_sp80 (*(s32 *)(sp_frame + 0x60))
#define arg_sp84 (*(s32 *)(sp_frame + 0x64))
#define arg_sp88 (*(s32 *)(sp_frame + 0x68))
#define arg_sp8C (*(s32 *)(sp_frame + 0x6C))
#define arg_sp90 (*(s32 *)(sp_frame + 0x70))
#define arg_sp94 (*(s32 *)(sp_frame + 0x74))
#define arg_sp98 (*(s32 *)(sp_frame + 0x78))
#define arg_spA0 (*(f32 *)(sp_frame + 0x80))
#define arg_spA4 (*(f32 *)(sp_frame + 0x84))
#define arg_spA8 (*(f32 *)(sp_frame + 0x88))
#define arg_spB0 (*(M2C_UNK *)(sp_frame + 0x90))
#define arg_spC0 (*(M2C_UNK *)(sp_frame + 0xA0))
#define arg_spFC (*(M2C_UNK *)(sp_frame + 0xDC))
#define arg_sp100 (*(M2C_UNK *)(sp_frame + 0xE0))

    f32 temp_f21;
    f32 temp_f23;
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    s32 temp_r0;
    s32 temp_r26;
    s32 temp_r3;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 temp_ret;
    u32 temp_r27;
    u8 *temp_r25;
    u8 phi_r4;
    s32 *phi_r28;
    u8 phi_r4_2;
    s32 phi_r26;
    u32 *phi_r5;
    s32 phi_r5_2;
    u32 phi_r27;

    if ((s32) M2C_FIELD(arg0, s32 *, 0x348) == -1) {
        M2C_FIELD(arg0, s32 *, 0x348) = fn_800911D4(0x28U, (u32) (arg0 + 0x80), 0U, (u32) arg0, arg4, arg5, arg6, lbl_11_rodata_E90, lbl_11_rodata_E98);
    }
    M2C_FIELD(arg0, f32 *, 0x34C) = (f32) lbl_11_rodata_EB4;
    fn_8015D214(arg2);
    arg_sp80 = M2C_FIELD(&lbl_11_rodata_DA0, s32 *, 0);
    arg_sp84 = M2C_FIELD(&lbl_11_rodata_DA0, s32 *, 4);
    arg_sp88 = M2C_FIELD(&lbl_11_rodata_DA0, s32 *, 8);
    fn_8015EAE8(&arg_spB0, &arg_sp80);
    fn_8015E8DC(&arg_spA0, &arg_spB0, (s32) &lbl_11_rodata_EC0);
    temp_f3 = arg_spA4;
    temp_f2 = arg_spA8;
    arg_spA0 += M2C_FIELD(arg1, f32 *, 0);
    arg_spA4 = temp_f3 + M2C_FIELD(arg1, f32 *, 4);
    arg_spA8 = temp_f2 + M2C_FIELD(arg1, f32 *, 8);
    fn_11_42A34(arg0, &arg_spA0, &arg_spB0, arg3, lbl_11_rodata_E90, temp_f2, temp_f3);
    arg_sp6C = (s16) M2C_FIELD(arg2, s32 *, 0x50);
    temp_r0 = M2C_FIELD(arg2, s32 *, 0x54);
    arg_sp6C = (s16) temp_r0;
    arg_sp70 = (s16) M2C_FIELD(arg2, s32 *, 0x58);
    arg_sp6C = (s16) temp_r0 + 0x4000;
    fn_800D335C((u32) &arg_sp54, (u32) (arg0 + 0x350), 0U, 0x91U, (u32) &arg_spA0, (u32) &arg_sp6C, 2U, 1U, lbl_11_rodata_EA4);
    temp_r6 = M2C_FIELD(arg0, s32 *, 0x350);
    arg_sp4C = temp_r6;
    arg_sp50 = M2C_FIELD(arg0, s32 *, 0x354);
    fn_800D32DC(&arg_sp4C, 0, (s32) &lbl_11_rodata_EA4, temp_r6);
    arg_sp74 = M2C_FIELD(&lbl_11_rodata_DAC, s32 *, 0);
    arg_sp78 = M2C_FIELD(&lbl_11_rodata_DAC, s32 *, 4);
    arg_sp7C = M2C_FIELD(&lbl_11_rodata_DAC, s32 *, 8);
    fn_8015EAE8(&arg_spB0, &arg_sp74);
    fn_8015E8DC(&arg_spA0, &arg_spB0, (s32) &lbl_11_rodata_EC0);
    temp_f3_2 = arg_spA4;
    temp_f2_2 = arg_spA8;
    arg_spA0 += M2C_FIELD(arg1, f32 *, 0);
    arg_spA4 = temp_f3_2 + M2C_FIELD(arg1, f32 *, 4);
    arg_spA8 = temp_f2_2 + M2C_FIELD(arg1, f32 *, 8);
    fn_11_42A34(arg0, &arg_spA0, &arg_spB0, arg3, lbl_11_rodata_E90, temp_f2_2, temp_f3_2);
    arg_sp6C += 0x8000;
    fn_800D335C((u32) &arg_sp44, (u32) (arg0 + 0x358), 0U, 0x91U, (u32) &arg_spA0, (u32) &arg_sp6C, 2U, 1U, lbl_11_rodata_EA4);
    temp_r6_2 = M2C_FIELD(arg0, s32 *, 0x358);
    arg_sp3C = temp_r6_2;
    arg_sp40 = M2C_FIELD(arg0, s32 *, 0x35C);
    fn_800D32DC(&arg_sp3C, 0, (s32) &lbl_11_rodata_EA4, temp_r6_2);
    arg_sp8C = M2C_FIELD(&lbl_11_rodata_DB8, s32 *, 0);
    arg_sp90 = M2C_FIELD(&lbl_11_rodata_DB8, s32 *, 4);
    arg_sp94 = M2C_FIELD(&lbl_11_rodata_DB8, s32 *, 8);
    arg_sp98 = M2C_FIELD(&lbl_11_rodata_DB8, s32 *, 0xC);
    M2C_STRUCT_COPY((s32) &arg_spFC + 4, (s32) (&lbl_11_rodata_DC8 - 4) + 4, 0xC0);
    arg_sp64 = NULL;
    arg_sp68 = -1U;
    fn_8015D214(arg2);
  temp_f26 = lbl_11_rodata_ECC;
     temp_f25 = lbl_11_rodata_EC8;
    temp_f27 = lbl_11_rodata_EC4;
    *((s32 *) &temp_f28) = lbl_11_rodata_ED0;
    temp_f29 = lbl_11_rodata_ED8;
    temp_f30 = lbl_11_rodata_ED4;
    *((s32 *) &temp_f31) = lbl_11_rodata_EDC;
    phi_r27 = 0U;
    do {
        temp_ret = fn_801F9500();
        fn_8015D2A4((u32) (s32) (temp_f28 * (temp_f27 + ((temp_f25 * (f32) temp_ret) / temp_f26))), (u32) (u64) temp_ret, M2C_ERROR(/* Read from unset register $r5 */), (*( f32 *)(void *)&(temp_ret)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        fn_8015D25C(&arg_spC0);
        temp_f23 = temp_f30 + ((temp_f29 * (f32) fn_801F9500()) / temp_f26);
        /* add `extern f32 fn_801F9500(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_r3 = fn_801F9500();
        arg_sp5C = M2C_FIELD(&lbl_11_rodata_E88, s32 *, 0);
        arg_sp60 = M2C_FIELD(&lbl_11_rodata_E88, s32 *, 4);
        phi_r28 = &arg_sp5C;
        phi_r26 = 0;
loop_7:
        fn_800D335C((u32) &arg_sp34, (u32) &arg_sp64, 0U, 0x2A0U, 0U, 0U, 0U, 1U, lbl_11_rodata_E90);
        phi_r4 = 0U;
        if ((arg_sp64 != NULL) && ((u32) *arg_sp64 == arg_sp68)) {
            phi_r4 = 1U;
        }
        if (phi_r4 != 0) {
            arg_sp2C = arg_sp64;
            arg_sp30 = arg_sp68;
            fn_800D2A50(&arg_sp2C, (s32) arg1);
            arg_sp24 = arg_sp64;
            arg_sp28 = arg_sp68;
            fn_800D2828((u32) &arg_sp24, (u32) &arg_spC0);
            arg_sp10 = *phi_r28;
            arg_sp1C = arg_sp64;
            arg_sp20 = arg_sp68;
            fn_800D1834(&arg_sp1C, &arg_sp10, -1);
            arg_sp14 = arg_sp64;
            arg_sp18 = arg_sp68;
            fn_800D2718(&arg_sp14, (s32) arg_sp64);
            phi_r4_2 = 0U;
            phi_r5 = arg_sp64;
            phi_r5_2 = (s32) arg_sp64;
            if ((arg_sp64 != NULL) && ((u32) *arg_sp64 == arg_sp68)) {
                phi_r4_2 = 1U;
            }
            if (phi_r4_2 != 0) {

            } else {
                phi_r5 = NULL;
                phi_r5_2 = 0;
            }
            temp_r25 = M2C_FIELD(phi_r5, void **, 0x1D8);
            if (phi_r26 != 0) {
                fn_801F9500();
                phi_r5_2 = (s32) &lbl_11_rodata_EB0;
            }
            fn_800EFBD0(temp_r25, phi_r26 + 2, phi_r5_2, M2C_ERROR(/* Read from unset register $r6 */));
            fn_800EFAA0((u32) temp_r25, 4U, (u32) &arg_sp8C, (u32) &arg_sp100, M2C_ERROR(/* Read from unset register $r7 */));
            temp_f21 = lbl_11_rodata_EA8 + ((lbl_11_rodata_E90 * (f32) fn_801F9500()) / lbl_11_rodata_ECC);
            fn_800EF830((u32) temp_r25, lbl_11_rodata_EB0 + ((lbl_11_rodata_ED8 * (f32) fn_801F9500()) / lbl_11_rodata_ECC), temp_f21);
        }
        temp_r26 = phi_r26 + 1;
        phi_r28 += 4;
        phi_r26 = temp_r26;
        if (temp_r26 < 2) {
            goto loop_7;
        }
        temp_r27 = phi_r27 + 1;
        phi_r27 = temp_r27;
    } while (temp_r27 < 4U);
}
