#include "types.h"

typedef struct S_auto_fn_80024560_text_0 {
    s32 f_000;
    s32 f_004;
    s32 f_008;
    s32 f_00C;
    s32 f_010;
    s32 f_014;
    s32 f_018;
    s32 f_01C;
    s32 f_020;
    s32 f_024;
    u16 f_028;
    u8 f_02A;
    u8 pad_02B[0x99];
    s32 f_0C4;
} S_auto_fn_80024560_text_0;
typedef struct S_auto_fn_80024560_text_1 {
    u8 * f_000;
    f32 f_004;
    f32 f_008;
    f32 f_00C;
    f32 f_010;
    f32 f_014;
    f32 f_018;
    f32 f_01C;
    u8 f_020;
} S_auto_fn_80024560_text_1;
extern f32 fn_80061F84();
extern s32 fn_8002478C();
extern void fn_80020510();
extern void fn_8015E8A8();
extern void fn_8015E8DC();
extern const f32 lbl_80387088;

s32 fn_80024560(S_auto_fn_80024560_text_0 *arg0, S_auto_fn_80024560_text_1 *arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12) {
    f32 __m2c_bw1;
    u8 sp_frame[96] __attribute__((aligned(16)));
#define arg_sp0 (*(f32 *)(sp_frame - 0x20))
#define arg_sp4 (*(f32 *)(sp_frame - 0x1C))
#define arg_sp8 (*(f32 *)(sp_frame - 0x18))
#define arg_spC (*(f32 *)(sp_frame - 0x14))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp1C (*(f32 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp2C (*(f32 *)(sp_frame + 0xC))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp3C (*(f32 *)(sp_frame + 0x1C))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp4C (*(f32 *)(sp_frame + 0x2C))
#define arg_sp50 (*(u8* *)(sp_frame + 0x30))
#define arg_sp54 (*(s32 *)(sp_frame + 0x34))
#define arg_sp58 (*(s32 *)(sp_frame + 0x38))
#define arg_sp5C (*(s32 *)(sp_frame + 0x3C))
#define arg_sp60 (*(s32 *)(sp_frame + 0x40))
#define arg_sp64 (*(s32 *)(sp_frame + 0x44))
#define arg_sp68 (*(s32 *)(sp_frame + 0x48))
#define arg_sp6C (*(s32 *)(sp_frame + 0x4C))
#define arg_sp70 (*(s32 *)(sp_frame + 0x50))
#define arg_sp74 (*(s32 *)(sp_frame + 0x54))
#define arg_sp78 (*(s32 *)(sp_frame + 0x58))
#define arg_sp7C (*(u16 *)(sp_frame + 0x5C))

    M2C_UNK (*temp_r12)(S_auto_fn_80024560_text_0 *, S_auto_fn_80024560_text_1 *);
    f32 temp_f0;
    f32 temp_f30;
    f32 var_f1;
    s32 temp_r10;
    s32 temp_r6;
    s32 temp_r7;
    s32 temp_r8;
    s32 temp_r9;
    u16 temp_r5;
    u8 *temp_r3;

    fn_8015E8A8(&arg_sp10, &arg0->f_010, &arg0->f_004);
    fn_80020510(&arg_sp10, &arg_sp10);
    temp_f0 = M2C_ERROR(/* Read from unset register $f1 */);
    __m2c_bw1 = (arg0->f_01C);
    var_f1 = fn_80061F84((s32) &arg0->f_004, (s32) &arg_sp10, (s32) &arg_sp20, arg0->f_000, 0x2810, (*( f32 *)(void *)&__m2c_bw1), temp_f0);
    temp_f30 = var_f1;
    if (!(temp_f30 >= lbl_80387088)) {
                return 1;
            }
                temp_r10 = arg0->f_014;
                temp_r9 = arg0->f_018;
                temp_r8 = arg0->f_01C;
                temp_r7 = arg0->f_020;
                temp_r6 = arg0->f_024;
                temp_r5 = arg0->f_028;
                arg_sp54 = arg0->f_000;
                arg_sp58 = arg0->f_004;
                arg_sp5C = arg0->f_008;
                arg_sp60 = arg0->f_00C;
                arg_sp64 = arg0->f_010;
                arg_sp68 = temp_r10;
                arg_sp6C = temp_r9;
                arg_sp70 = temp_r8;
                arg_sp74 = temp_r7;
                arg_sp78 = temp_r6;
                arg_sp7C = temp_r5;
                arg_sp7C = arg0->f_02A;
                fn_8015E8DC((s32) &arg_sp64, (s32) &arg_sp10, (s32) temp_r5, temp_r6, temp_r7, temp_r8, temp_r9, temp_r10);
                var_f1 = (*( f32 *)(void *)&(arg_sp6C));
                arg_sp64 = (*( f32 *)(void *)&(arg_sp64)) + (*( f32 *)(void *)&(arg_sp58));
                arg_sp68 = (*( f32 *)(void *)&(arg_sp68)) + (*( f32 *)(void *)&(arg_sp5C));
                arg_sp6C = var_f1 + (*( f32 *)(void *)&(arg_sp60));
                }
                if (fn_8002478C((s32) arg0, (s32) arg1, var_f1) == 0) {
                if (temp_f30 >= lbl_80387088) {
                arg1->f_000 = arg_sp50;
                arg1->f_008 = arg_sp34;
                arg1->f_00C = arg_sp38;
                arg1->f_010 = arg_sp3C;
                arg1->f_014 = arg_sp28;
                arg1->f_018 = arg_sp2C;
                arg1->f_01C = arg_sp30;
                arg1->f_004 = (temp_f0 - arg_sp4C) / temp_f0;
                arg1->f_020 = (u8) (*( s16 *)(void *)&(arg_sp24));
                temp_r3 = arg1->f_000;
                if ((temp_r3 != NULL) && (M2C_FIELD(temp_r3, u8 *, 5) & 2) && ((u32) (M2C_FIELD(temp_r3, s32 *, 0) + 0x10000) != 0xFFFF)) {
                temp_r12 = M2C_FIELD(temp_r3, M2C_UNK (**)(S_auto_fn_80024560_text_0 *, S_auto_fn_80024560_text_1 *), 0xC4);
                if ((temp_r12 != NULL) && ((u16) arg0->f_028 < 0xA8U)) {
                temp_r12(arg0, arg1);
                }
        }
        return 0;
    }
    return 1;
}
