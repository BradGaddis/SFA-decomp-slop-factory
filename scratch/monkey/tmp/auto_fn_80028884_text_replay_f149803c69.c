#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80223A50;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A3050;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;
extern const f32 lbl_803870B8;
extern const f32 lbl_803870BC;
extern const f64 lbl_803870C0;
extern const f32 lbl_803870C8;
extern const f32 lbl_803870E4;
extern f32 lbl_803870E8;
extern const f32 lbl_803870F8;

    extern M2C_UNK fn_80027E64;
u32 fn_80028884(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    u8 sp_frame[208] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp20 (*(s16 *)(sp_frame + 0x0))
#define arg_sp24 (*(s16 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp2C (*(f32 *)(sp_frame + 0xC))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp3C (*(f32 *)(sp_frame + 0x1C))
#define arg_sp40 (*(s32 *)(sp_frame + 0x20))
#define arg_sp44 (*(s32 *)(sp_frame + 0x24))
#define arg_sp48 (*(s32 *)(sp_frame + 0x28))
#define arg_sp4C (*(f32 *)(sp_frame + 0x2C))
#define arg_sp50 (*(void* *)(sp_frame + 0x30))
#define arg_sp54 (*(s16 *)(sp_frame + 0x34))
#define arg_sp58 (*(s16 *)(sp_frame + 0x38))
#define arg_sp5C (*(f32 *)(sp_frame + 0x3C))
#define arg_sp60 (*(f32 *)(sp_frame + 0x40))
#define arg_sp64 (*(f32 *)(sp_frame + 0x44))
#define arg_sp68 (*(f32 *)(sp_frame + 0x48))
#define arg_sp6C (*(f32 *)(sp_frame + 0x4C))
#define arg_sp70 (*(f32 *)(sp_frame + 0x50))
#define arg_sp74 (*(s32 *)(sp_frame + 0x54))
#define arg_sp78 (*(s32 *)(sp_frame + 0x58))
#define arg_sp7C (*(s32 *)(sp_frame + 0x5C))
#define arg_sp80 (*(f32 *)(sp_frame + 0x60))
#define arg_sp84 (*(void* *)(sp_frame + 0x64))

    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f30;
    f32 var_f27;
    f32 var_f31;
    s16 temp_r0;
    s16 temp_r3_5;
    s16 temp_r3_6;
    s16 temp_r4;
    s16 temp_r5;
    s8 var_r28;
    u16 temp_r5_2;
    u32 temp_r3_2;
    u8 var_r29;
    u8 *temp_r31;
    u8 *temp_r3;
    u8 *temp_r3_3;
    u8 *temp_r3_4;

    f32 __m2c_bw1;
    var_r28 = 0;
    temp_r3 = (unsigned char *) (fn_8001F194((u32) (u16) arg5, arg1));
    temp_r31 = temp_r3;
    temp_f30 = (f32) M2C_FIELD(temp_r3, s16 *, 0x20) / lbl_803870E8;
    if ((arg1 != 0) && (M2C_FIELD(arg1, u8 *, 5) & 8)) {
        var_r29 = M2C_FIELD(arg1, u8 *, 0xE6);
    } else if ((arg1 != 0) && (M2C_FIELD(arg1, u8 *, 5) & 0x20)) {
        var_r29 = 5;
    } else {
        var_r29 = 6;
    }
    if ((s32) arg5 < 4) {
        if ((s32) arg5 < 1) {

        } else {
            var_r28 = 1;
        }
    }
    temp_r3_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x1D0);
    if (temp_r3_2 != 0) {
        M2C_FIELD(temp_r3_2, u32 (**)(u32), 0x20) = (unsigned int (*)(unsigned int)) (fn_80027E64);
        M2C_FIELD(temp_r3_2, s32 *, 0x24) = 0;
        M2C_FIELD(temp_r3_2, s8 *, 5) = 1;
        M2C_FIELD(temp_r3_2, f32 *, 0x80) = (f32) M2C_FIELD(arg2, f32 *, 0);
        M2C_FIELD(temp_r3_2, f32 *, 0x84) = (f32) M2C_FIELD(arg2, f32 *, 4);
        M2C_FIELD(temp_r3_2, f32 *, 0x88) = (f32) M2C_FIELD(arg2, f32 *, 8);
        M2C_FIELD(temp_r3_2, void **, 0xC0) = temp_r31;
        M2C_FIELD(temp_r3_2, u32 *, 0x15C) = arg5;
        temp_r5 = M2C_FIELD(temp_r31, s16 *, 0);
        M2C_FIELD(temp_r3_2, f32 *, 0x1C4) = (f32) ((f32) temp_r5 / lbl_803870BC);
        M2C_FIELD(temp_r3_2, f32 *, 0x1C8) = (f32) (M2C_FIELD(temp_r3_2, f32 *, 0x1C4) * lbl_80385B08);
        fn_8015E8DC(temp_r3_2 + 0xD0, (void *) arg3, (s32) temp_r5);
        M2C_FIELD(temp_r3_2, f32 *, 0x1C0) = (f32) M2C_FIELD(temp_r31, s16 *, 2);
        fn_800319F0(temp_r3_2 + 0x90, temp_r3_2 + 0x94, temp_r3_2 + 0xD0, (f32) lbl_803870C0, ((s32)0), ((s32)0), ((s32)0));
        M2C_FIELD(temp_r3_2, f32 *, 0xD0) = (f32) (M2C_FIELD(temp_r3_2, f32 *, 0xD0) + M2C_FIELD(arg4, f32 *, 0));
        M2C_FIELD(temp_r3_2, f32 *, 0xD4) = (f32) (M2C_FIELD(temp_r3_2, f32 *, 0xD4) + M2C_FIELD(arg4, f32 *, 4));
        M2C_FIELD(temp_r3_2, f32 *, 0xD8) = (f32) (M2C_FIELD(temp_r3_2, f32 *, 0xD8) + M2C_FIELD(arg4, f32 *, 8));
        fn_8015E904(&arg_sp10, temp_r3_2 + 0xD0);
        fn_8015E8DC(temp_r3_2 + 0xE0, temp_r3_2 + 0xD0, ((s32)0));
        M2C_FIELD(temp_r3_2, s16 *, 0x162) = (s16) var_r29;
        M2C_FIELD(temp_r3_2, s8 *, 0x165) = var_r28;
        temp_r5_2 = M2C_FIELD(temp_r3_2, u16 *, 6);
        M2C_FIELD(temp_r3_2, u16 *, 6) = (u16) (temp_r5_2 | 1);
        M2C_FIELD(temp_r3_2, s16 *, 0x114) = (s16) M2C_FIELD(temp_r3_2, u32 *, 0x15C);
        M2C_FIELD(temp_r3_2, u8 *, 0x116) = var_r29;
        M2C_FIELD(temp_r3_2, s8 *, 0x10C) = 3;
        M2C_FIELD(temp_r3_2, f32 *, 0x108) = (f32) ((f32) M2C_FIELD(M2C_FIELD(temp_r3_2, void **, 0xC0), s16 *, 0xC) / lbl_803870E8);
        temp_r0 = M2C_FIELD(temp_r31, s16 *, 0x1A);
        M2C_FIELD(temp_r3_2, s32 *, 0x110) = (s32) (~(temp_r0 | temp_r0) & 0x7F0);
        if ((u16) var_r29 < 4U) {
            M2C_FIELD(temp_r3_2, s32 *, 0x110) = (s32) (M2C_FIELD(temp_r3_2, s32 *, 0x110) & ~(1 << (u16) var_r29));
        } else if ((u16) var_r29 == 5) {
            M2C_FIELD(temp_r3_2, s32 *, 0x110) = (s32) (M2C_FIELD(temp_r3_2, s32 *, 0x110) & 0xFFFFFEFF);
        }
        M2C_FIELD(temp_r3_2, u32 *, 0xEC) = arg1;
        temp_f28 = (f32) M2C_FIELD(temp_r31, s16 *, 0x1E) / lbl_803870E8;
        temp_f29 = M2C_FIELD(temp_r3_2, f32 *, 0x1C0) - temp_f28;
        ((s32)0);
        if (temp_f29 == lbl_803870F8) {
            return (*( u32 *)(void *)&(temp_f30));
        }
        fn_8015E8DC(temp_r3_2 + 0x1A0, &arg_sp10, (s32) temp_r5_2);
        temp_r3_3 = (unsigned char *) (temp_r3_2 + 0x1A0);
        fn_8015E874(temp_r3_3, temp_r3_3, (void *) arg2);
        __m2c_bw1 = (fn_80061F84(temp_r3_2 + 0x1A0, (u32) &arg_sp10, (u32) &arg_sp54, 0U, 0x1010U, lbl_803870E4, temp_f29, ((s32)0), ((s32)0), ((s32)0)));
        var_f31 = (*( f32 *)(void *)&__m2c_bw1);
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0x1E) {
            var_f27 = lbl_803870B8;
            ((s32)0);
            if (var_f31 == var_f27) {
                var_f27 = var_f31;
            }
            fn_80076534();
            ((s32)0);
            if (((s32)0) == lbl_803870B8) {
                var_f31 = ((s32)0) + var_f27;
                arg_sp54 = arg_sp20;
                arg_sp54 = arg_sp20;
                arg_sp58 = arg_sp24;
                arg_sp58 = arg_sp24;
                arg_sp5C = arg_sp28;
                arg_sp60 = arg_sp2C;
                arg_sp64 = arg_sp30;
                arg_sp68 = arg_sp34;
                arg_sp6C = arg_sp38;
                arg_sp70 = arg_sp3C;
                arg_sp74 = arg_sp40;
                arg_sp78 = arg_sp44;
                arg_sp7C = arg_sp48;
                arg_sp80 = arg_sp4C;
                arg_sp84 = arg_sp50;
            }
        }
        ((s32)0);
        if (var_f31 == lbl_803870B8) {
            M2C_FIELD(temp_r3_2, s8 *, 0x1CC) = 1;
            fn_8015E8DC(temp_r3_2 + 0x140, &arg_sp10, ((s32)0));
            M2C_FIELD(temp_r3_2, f32 *, 0x140) = (f32) (M2C_FIELD(temp_r3_2, f32 *, 0x140) + arg_sp68);
            M2C_FIELD(temp_r3_2, f32 *, 0x144) = (f32) (M2C_FIELD(temp_r3_2, f32 *, 0x144) + arg_sp6C);
            M2C_FIELD(temp_r3_2, f32 *, 0x148) = (f32) (M2C_FIELD(temp_r3_2, f32 *, 0x148) + arg_sp70);
            M2C_FIELD(temp_r3_2, f32 *, 0x1B0) = (f32) M2C_FIELD(temp_r3_2, f32 *, 0x140);
            M2C_FIELD(temp_r3_2, f32 *, 0x1B4) = (f32) M2C_FIELD(temp_r3_2, f32 *, 0x144);
            M2C_FIELD(temp_r3_2, f32 *, 0x1B8) = (f32) M2C_FIELD(temp_r3_2, f32 *, 0x148);
            M2C_FIELD(temp_r3_2, f32 *, 0x1C0) = (f32) (M2C_FIELD(temp_r3_2, f32 *, 0x1C0) - var_f31);
            M2C_FIELD(temp_r3_2, f32 *, 0x150) = arg_sp5C;
            M2C_FIELD(temp_r3_2, f32 *, 0x154) = arg_sp60;
            M2C_FIELD(temp_r3_2, f32 *, 0x158) = arg_sp64;
            M2C_FIELD(temp_r3_2, s16 *, 0x160) = arg_sp58;
            if ((arg_sp84 != NULL) && (M2C_FIELD(arg_sp84, u8 *, 5) & 2)) {
                M2C_FIELD(temp_r3_2, void **, 0x168) = arg_sp84;
                if (arg_sp84 != NULL) {
                    M2C_FIELD(temp_r3_2, s32 *, 0x16C) = (s32) M2C_FIELD(arg_sp84, s32 *, 0);
                }
                M2C_FIELD(temp_r3_2, void **, 0x170) = arg_sp84;
                M2C_FIELD(temp_r3_2, f32 *, 0x178) = arg_sp68;
                M2C_FIELD(temp_r3_2, f32 *, 0x17C) = arg_sp6C;
                M2C_FIELD(temp_r3_2, f32 *, 0x180) = arg_sp70;
                M2C_FIELD(temp_r3_2, f32 *, 0x184) = arg_sp5C;
                M2C_FIELD(temp_r3_2, f32 *, 0x188) = arg_sp60;
                M2C_FIELD(temp_r3_2, f32 *, 0x18C) = arg_sp64;
                M2C_FIELD(temp_r3_2, f32 *, 0x174) = (f32) ((temp_f29 - arg_sp80) / temp_f29);
                M2C_FIELD(temp_r3_2, f32 *, 0x174) = (f32) (M2C_FIELD(temp_r3_2, f32 *, 0x174) - temp_f28);
                M2C_FIELD(temp_r3_2, s8 *, 0x190) = (s8) arg_sp58;
            }
        } else {
            fn_8015E8DC(temp_r3_2 + 0x1B0, &arg_sp10, ((s32)0));
            temp_r3_4 = (unsigned char *) (temp_r3_2 + 0x1B0);
            fn_8015E874(temp_r3_4, temp_r3_4, temp_r3_2 + 0x1A0);
        }
        fn_800CFAD4(temp_r3_2, arg5, temp_r3_2 + 0x40, temp_r3_2 + 0x80, arg4, 1U);
        if (var_r29 < 4U) {
            if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) && (var_r29 != 0)) {
                temp_r3_5 = *((u8 *)&lbl_80223A50 + (M2C_FIELD(((u8 *)&lbl_802A3050 + (arg5 * 0x28)), s16 *, 0x1C) * 2));
                if ((temp_r3_5 > 0) && (temp_r3_5 < 0x115)) {
                    fn_800911D4((u32) temp_r3_5, temp_r3_2 + 0x80, 0U, temp_r3_2, ((s32)0), ((s32)0), ((s32)0), lbl_803870C8, lbl_803870B8);
                }
            } else {
                temp_r4 = *((u8 *)&lbl_80223A50 + (M2C_FIELD(((u8 *)&lbl_802A3050 + (arg5 * 0x28)), s16 *, 0x1C) * 2));
                if ((temp_r4 > 0) && (temp_r4 < 0x115)) {
                    fn_80091A44((u32) var_r29, (u32) temp_r4, 0U, 0U, temp_r3_2, lbl_803870C8, lbl_803870B8, ((s32)0), ((s32)0));
                }
            }
        } else {
            temp_r3_6 = *((u8 *)&lbl_80223A50 + (M2C_FIELD(((u8 *)&lbl_802A3050 + (arg5 * 0x28)), s16 *, 0x1C) * 2));
            if ((temp_r3_6 > 0) && (temp_r3_6 < 0x115)) {
                fn_800911D4((u32) temp_r3_6, temp_r3_2 + 0x80, 0U, temp_r3_2, ((s32)0), ((s32)0), ((s32)0), lbl_803870C8, lbl_803870B8);
            }
        }
        goto block_42;
    }
block_42:
    return (*( u32 *)(void *)&(temp_f30));
}
