#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;
extern const f32 lbl_8038A80C;
extern const f32 lbl_8038A81C;
extern f32 lbl_8038A854;
extern f32 lbl_8038A858;

    extern M2C_UNK __m2c_bw1;
void fn_801235FC(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    f32 __m2c_bw1;
    u8 sp_frame[224] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(s32 *)(sp_frame - 0xC))
#define arg_sp18 (*(s16 *)(sp_frame - 0x8))
#define arg_sp1C (*(s16 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp3C (*(s16 *)(sp_frame + 0x1C))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp4C (*(f32 *)(sp_frame + 0x2C))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))
#define arg_sp70 (*(M2C_UNK *)(sp_frame + 0x50))
#define arg_spA0 (*(f32 *)(sp_frame + 0x80))
#define arg_spA4 (*(f32 *)(sp_frame + 0x84))
#define arg_spA8 (*(f32 *)(sp_frame + 0x88))
#define arg_spAC (*(f32 *)(sp_frame + 0x8C))
#define arg_spB4 (*(f32 *)(sp_frame + 0x94))
#define arg_spC0 (*(s32 *)(sp_frame + 0xA0))
#define arg_spC4 (*(s32 *)(sp_frame + 0xA4))
#define arg_spC8 (*(s32 *)(sp_frame + 0xA8))
#define arg_sp10C (*(s32 *)(sp_frame + 0xEC))
#define arg_sp110 (*(f32 *)(sp_frame + 0xF0))
#define arg_sp128 (*(s32 *)(sp_frame + 0x108))
#define arg_sp12C (*(s32 *)(sp_frame + 0x10C))

    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    s32 temp_r3_2;
    s32 temp_r3_3;
    u32 temp_r3;
    u8 *temp_r3_4;

    fn_80106FBC(&arg_spA0);
    if ((s32) M2C_FIELD(arg0, u8 *, 0xFE) != 1) {
        M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (M2C_FIELD(arg0, f32 *, 0x11C) + lbl_80385B08);
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x11C);
        if ((temp_f1 > M2C_FIELD(arg0, f32 *, 0x114)) && ((s32) M2C_FIELD(arg0, u16 *, 8) < (s8) M2C_FIELD(arg0, u8 *, 0x118))) {
            arg_sp14 = arg_sp10C;
            arg_sp10 = arg_sp110;
            __m2c_bw1 = (fn_80068B94(0U, temp_f1));
            temp_r3 = fn_800F9BA4((u32) &arg_sp14, (u32) &arg_sp10, 0U, 1U, (*( f32 *)(void *)&__m2c_bw1), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            if (((s32) ~((temp_r3 - 1) | (1 - temp_r3)) >> 0x1F) == 0) {
                fn_80106DE0((s32) &arg_spA0, arg_sp14, ((s32)0));
            }
            if (arg_sp10C >= (s32) M2C_FIELD(arg0, s32 *, 0x100)) {
                if ((arg_sp10C < (s32) M2C_FIELD(arg0, s32 *, 0x104)) || (((s32)0), ((arg_sp110 == M2C_FIELD(arg0, f32 *, 0x108)) == 0))) {
                    arg_sp18 = (s16) arg_spC0;
                    arg_sp18 = (s16) arg_spC4;
                    arg_sp1C = (s16) arg_spC8;
                    fn_8001295C((s32) &arg_sp70, (s32) &arg_sp18, 4);
                    if ((s8) M2C_FIELD(arg0, u8 *, 0x119) != 1) {
                        temp_r3_2 = fn_80015AB8(3);
                        arg_sp30 = arg_spAC * fn_8015EFD0(temp_r3_2);
                        temp_f1_2 = arg_spB4 * fn_8015F068(temp_r3_2);
                        arg_sp38 = lbl_8038A80C;
                        arg_sp34 = temp_f1_2;
                        fn_800131C4(&arg_sp30, &arg_sp30, &arg_sp70);
                        arg_sp30 += arg_spA0;
                        arg_sp34 += arg_spA4;
                        arg_sp38 += arg_spA8;
                    } else {
                        arg_sp30 = lbl_8038A854 * (f32) (fn_80015AFC(3) - 0x80);
                        temp_r3_3 = fn_80015AFC(3) - 0x80;
                        arg_sp12C = temp_r3_3 ^ 0x80000000;
                        arg_sp128 = 0x43300000;
                        arg_sp38 = lbl_8038A858;
                        arg_sp34 = lbl_8038A854 * (f32) temp_r3_3;
                        fn_800131C4(&arg_sp30, &arg_sp30, &arg_sp70);
                        temp_f3 = arg_sp34;
                        temp_f4 = arg_sp30 + arg_spA0;
                        temp_f2 = temp_f3 + arg_spA4;
                        arg_sp30 = temp_f4;
                        arg_sp34 = temp_f2;
                        arg_sp38 += arg_spA8;
                        fn_80061EE4(lbl_8038A81C, temp_f2, temp_f3, temp_f4, ((s32)0), ((s32)0));
                        if (arg_sp3C >= 0) {
                            arg_sp20 = arg_sp44;
                            arg_sp24 = arg_sp48;
                            arg_sp28 = arg_sp4C;
                            fn_8015E8DC(&arg_sp20, &arg_sp20, ((s32)0));
                            arg_sp30 = arg_sp50 + arg_sp20;
                            arg_sp34 = arg_sp54 + arg_sp24;
                            arg_sp38 = arg_sp58 + arg_sp28;
                        }
                    }
                    M2C_FIELD(arg0, f32 *, 0x130) = arg_sp30;
                    M2C_FIELD(arg0, f32 *, 0x134) = arg_sp34;
                    M2C_FIELD(arg0, f32 *, 0x138) = arg_sp38;
                    M2C_FIELD(arg0, s32 *, 0x140) = (s32) arg_sp18;
                    M2C_FIELD(arg0, s32 *, 0x144) = (s32) arg_sp18;
                    M2C_FIELD(arg0, s32 *, 0x148) = (s32) arg_sp1C;
                    M2C_FIELD(arg0, s16 *, 0x14C) = (s16) arg_sp10C;
                    M2C_FIELD(arg0, f32 *, 0x154) = arg_sp110;
                    temp_r3_4 = M2C_FIELD(arg0, void *(**)(u32, s32), 0x110)(arg0, arg0 + 0x120);
                    if (temp_r3_4 != NULL) {
                        M2C_FIELD(temp_r3_4, s8 *, 0xFE) = 1;
                    }
                    M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_8038A80C;
                    return;
                }
                goto block_15;
            }
        }
    } else {
block_15:
        if ((u16) M2C_FIELD(arg0, u16 *, 8) == 0) {
            fn_8003CFD0((u32) &lbl_802B2900, arg0);
        }
    }
}
