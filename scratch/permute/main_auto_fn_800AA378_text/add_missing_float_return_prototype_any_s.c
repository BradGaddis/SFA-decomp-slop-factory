#include "types.h"

extern u64 fn_8008D478();               /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802493F0;
__declspec(section ".data") extern M2C_UNK lbl_80249420;
__declspec(section ".data") extern M2C_UNK lbl_80249880;
__declspec(section ".data") extern M2C_UNK lbl_802A2D0C;
extern void *lbl_80386040;
extern u8 lbl_8038604C;
extern u8 lbl_8038604D;
extern void *lbl_80386068;
extern const f32 lbl_80388E88;
extern const f32 lbl_80388E8C;
extern const f32 lbl_80388E90;
extern const f32 lbl_80388E94;
extern const f32 lbl_80388EA0;
extern f32 lbl_80388EA4;
extern const f32 lbl_80388EA8;
extern const f32 lbl_80388EAC;
extern f32 lbl_80388EB4;
extern f32 lbl_80388EB8;
extern f32 lbl_80388EBC;
extern const f32 lbl_80388EC0;
extern const f32 lbl_80388EC4;
extern const f32 lbl_80388EC8;
extern f32 lbl_80388ED0;
extern const f32 lbl_80388ED4;
extern const f32 lbl_80388ED8;
extern const f32 lbl_80388EDC;
extern const f32 lbl_80388EE0;

void fn_800AA378(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    u8 sp_frame[36] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp2C (*(f32 *)(sp_frame + 0xC))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))

    f32 temp_f1;
    s32 *temp_r3;
    s32 *var_r29;
    s32 temp_r0;
    s32 temp_r4;
    s32 temp_r5;
    s32 var_r28;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 var_r3;
    u8 var_r28_2;

    __typeof__(fn_800ACD5C()) __m2c_bw1;
    if ((s8) lbl_8038604C != 0) {
        if ((s8) M2C_FIELD(arg0, u8 *, 0x76) != 0) {
            fn_8017703C(lbl_80388E88, lbl_80388E88, lbl_80388E90, lbl_80388E94, lbl_80388E88, lbl_80388E8C);
            fn_80180218(0x3555U, lbl_80388EA0, lbl_80388EA4, lbl_80388EA8, ((s32)0), ((s32)0));
        }
        if ((s8) M2C_FIELD(arg0, u8 *, 0x77) == 0) {
            if ((s8) M2C_FIELD(arg0, u8 *, 0x76) != 0) {
                fn_8015CD34();
                fn_8015D1C4();
                __m2c_bw1 = (fn_800ACD5C());
                temp_f1 = (*( f32 *)(void *)&__m2c_bw1);
                if ((s8) lbl_8038604D != 0) {
                    fn_800AAEF0(arg0, temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                }
                fn_8015CD98();
            }
            if ((u32) M2C_FIELD(lbl_80386068, u32 *, 0x38) != 0U) {
                temp_ret = fn_80177EC8(0, (s32) (u32) (u64) fn_80177E7C(0, (s32) (u32) fn_8008D478(&arg_sp2C, &arg_sp20, &arg_sp10), ((s32)0), ((s32)0)), ((s32)0), ((s32)0), ((s32)0));
                fn_80177F38(temp_ret, (s32) (u32) (u64) temp_ret, ((s32)0));
            } else {
                fn_80177E7C(0, (s32) &lbl_802493F0, ((s32)0), ((s32)0));
                /* add `extern f32 fn_80177EC8(s32);` at file scope if retail shows a bare `bl` with no conversion */
                temp_ret_2 = fn_80177EC8(0, (s32) &lbl_80249420, ((s32)0), ((s32)0), ((s32)0));
                fn_80177F38(temp_ret_2, (s32) (u32) (u64) temp_ret_2, ((s32)0));
            }
            fn_8015CD34();
            fn_8015D1C4();
            fn_800ACBC0();
            fn_8015CD98();
            if ((s8) M2C_FIELD(arg0, u8 *, 0x76) != 0) {
                fn_8003CA20(M2C_FIELD(lbl_80386040, u32 *, 0x40));
                fn_8003CA20(M2C_FIELD(lbl_80386040, u32 *, 0x48));
                if ((s8) M2C_FIELD(lbl_80386040, u8 *, 0x77) == 0) {
                    fn_8015CD34();
                    fn_8015D1C4();
                    fn_800ACA60();
                    fn_8015CD98();
                }
            }
            if ((u8) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) != 0) {
                temp_r4 = M2C_FIELD(arg0, s32 *, 0xE4);
                if (temp_r4 != 0) {
                    temp_r3 = (int *) (fn_800A9010(M2C_FIELD(arg0, void **, 0x58), temp_r4 - 1, M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1));
                    if (temp_r3 != NULL) {
                        fn_800B1088(0x305AU, 0U, lbl_80388EB8, lbl_80388EBC, lbl_80388EC0, lbl_80388EAC, lbl_80388EAC, lbl_80388E88, lbl_80388E88, lbl_80388EB4);
                        var_r28 = 0xB8;
                        do {
                            fn_800B1088(0x305BU, 0U, (f32) var_r28, lbl_80388EBC, lbl_80388EC4, lbl_80388EAC, lbl_80388EAC, lbl_80388E88, lbl_80388E88, lbl_80388EB4);
                            var_r28 += 8;
                        } while (var_r28 <= 0x200);
                        fn_800B1088(0x305CU, 0U, lbl_80388EC8, lbl_80388EBC, lbl_80388EC4, lbl_80388EAC, lbl_80388EAC, lbl_80388E88, lbl_80388E88, lbl_80388EB4);
                        if (!temp_r3) {
                            var_r28_2 = -1U;
                        } else {
                            fn_800A90E0(M2C_FIELD(lbl_80386040, s32 *, 0x5C));
                            temp_r0 = *temp_r3;
                            var_r29 = temp_r3;
  var_r28_2 = temp_r0 & 0x7FFF & ~((s32) ((temp_r5 - 0xA0000000) | (0xA0000000 - temp_r5)) >> 0x1F);
                             temp_r5 = temp_r0 & 0xE0000000;
loop_23:
                            if ((s16) *var_r29 != -1) {
                                var_r29 += 4;
                                goto loop_23;
                            }
                            if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) != 1) {
                                if (((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) >= 1) && ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) < 4)) {
                                    temp_ret_3 = fn_800A8E6C(0x6A, 0x162);
                                    fn_800A8DF0(temp_ret_3, (s32) (u32) (u64) temp_ret_3);
                                    fn_800A8E04(((s32)0), ((s32)0), ((s32)0), ((s32)0));
                                    fn_800A8DA8(0x18);
                                    fn_800A8D94(-1, 0);
                                }
                            } else {
                                temp_ret_4 = fn_800A8E6C(0x6D, 0x16F);
                                fn_800A8DF0(temp_ret_4, (s32) (u32) (u64) temp_ret_4);
                                fn_800A8E04(((s32)0), ((s32)0), ((s32)0), ((s32)0));
                                fn_800A8DA8(0x23);
                                fn_800A8D94(-1, 0);
                            }
                            fn_800A8774((u32) (var_r29 + 4), 3U, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                        }
                        M2C_FIELD(arg0, u8 *, 0x8C) = var_r28_2;
                        var_r3 = 0x2AFB;
                        if ((u8) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 1) {
                            var_r3 = 0x372D;
                        }
                        fn_800B1088(var_r3, 0U, lbl_80388ED0, lbl_80388ED4, lbl_80388EC4, lbl_80388EAC, lbl_80388ED8, lbl_80388E88, lbl_80388ED8 * (f32) (s8) *((u8 *)&lbl_80249880 + (s8) M2C_FIELD(arg0, u8 *, 0x8C)), lbl_80388E8C);
                        M2C_FIELD(arg0, f32 *, 0x348) = (f32) lbl_80388EDC;
                        M2C_FIELD(arg0, f32 *, 0x288) = (f32) lbl_80388EE0;
                        M2C_FIELD(arg0, f32 *, 0x378) = (f32) lbl_80388EDC;
                        M2C_FIELD(arg0, f32 *, 0x2B8) = (f32) lbl_80388EE0;
                        M2C_FIELD(arg0, f32 *, 0x3A8) = (f32) lbl_80388EDC;
                        M2C_FIELD(arg0, f32 *, 0x2E8) = (f32) lbl_80388EE0;
                        M2C_FIELD(arg0, f32 *, 0x3D8) = (f32) lbl_80388EDC;
                        M2C_FIELD(arg0, f32 *, 0x318) = (f32) lbl_80388EE0;
                        fn_80171A34(arg0 + 0x340, 4U, 0x10000002U, 0x01020214U);
                        fn_80171A34(arg0 + 0x280, 4U, 0x10100020U, 0x01020214U);
                        return;
                    }
                }
            }
            M2C_FIELD(arg0, u8 *, 0x8C) = -1U;
        }
    }
}
