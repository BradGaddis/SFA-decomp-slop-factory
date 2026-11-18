#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802498B4;
extern f32 lbl_803868F8;
extern f32 lbl_803868FC;
extern f32 lbl_80386900;
extern f32 lbl_80386904;
extern f32 lbl_80388FE0;
extern f32 lbl_80388FE4;
extern f32 lbl_80388FE8;
extern f64 lbl_80389058;
extern f32 lbl_80389094;
extern f32 lbl_80389098;
extern f32 lbl_8038909C;
extern f32 lbl_803890A0;
extern f32 lbl_803890A4;
extern f32 lbl_803890A8;
extern f32 lbl_803890AC;
extern f32 lbl_803890B0;
extern f32 lbl_803890B4;

u32 fn_800B3B38(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    u8 sp_frame[76] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0xA0))
#define arg_sp8 (*(s32 *)(sp_frame - 0x98))
#define arg_sp10 (*(f32 *)(sp_frame - 0x90))
#define arg_sp14 (*(f32 *)(sp_frame - 0x8C))
#define arg_sp18 (*(f32 *)(sp_frame - 0x88))
#define arg_sp1C (*(f32 *)(sp_frame - 0x84))
#define arg_sp20 (*(f32 *)(sp_frame - 0x80))
#define arg_sp24 (*(f32 *)(sp_frame - 0x7C))
#define arg_sp30 (*(f32 *)(sp_frame - 0x70))
#define arg_sp34 (*(f32 *)(sp_frame - 0x6C))
#define arg_sp38 (*(f32 *)(sp_frame - 0x68))
#define arg_sp40 (*(f32 *)(sp_frame - 0x60))
#define arg_sp44 (*(f32 *)(sp_frame - 0x5C))
#define arg_sp48 (*(f32 *)(sp_frame - 0x58))
#define arg_sp50 (*(f32 *)(sp_frame - 0x50))
#define arg_sp54 (*(f32 *)(sp_frame - 0x4C))
#define arg_sp58 (*(f32 *)(sp_frame - 0x48))

    f32 temp_f25;
    f32 __attribute__((aligned(16))) temp_f28;
    f32 __attribute__((aligned(16))) temp_f30;
    f32 temp_f29;
    f32 temp_f31;
    f32 temp_f4;
    s32 temp_r26;
    s32 temp_r28;
    u32 temp_ret;
    u8 *temp_r30;

    temp_f31 = lbl_80386904;
    temp_f30 = lbl_80386900;
    temp_f29 = lbl_803868FC;
    temp_f28 = lbl_803868F8;
    fn_80176FD8(&arg_sp24, &arg_sp20, &arg_sp1C, &arg_sp18, &arg_sp14, &arg_sp10);
    fn_801966C4((s32) arg3);
    temp_ret = fn_80176098(lbl_80388FE8, lbl_80388FE8, lbl_80388FE8, lbl_80388FE8);
    fn_801761A8(temp_ret, (s32) (u32) (u64) temp_ret, M2C_ERROR(/* Read from unset register $r5 */));
    if ((s32) arg6 == 0) {
        goto block_2;
    }
    fn_801775E4();
    fn_80176218(3U, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
    fn_80177604();
block_2:
    if ((s32) arg1 < 0) {
        goto block_12;
    }
    fn_8015CD34();
    fn_8015D1C4();
    fn_80177EF0(0, (s32) (u32) (u64) fn_80177EC8(0, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */)), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */));
    fn_80177DE8(0, 1);
    fn_80177E7C(0, (s32) (u32) (u64) fn_80177E2C(0, 1), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
    fn_80177F18(0, 0x40);
    fn_80177F38(M2C_ERROR(/* Read from unset register $r3 */), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
    fn_8017703C(lbl_80388FE8, lbl_80388FE8, (f32) arg4, (f32) arg5, lbl_80388FE8, lbl_80388FE4);
    temp_f25 = (f32) arg4 / (f32) arg5;
    fn_80180218(0xCCCU, temp_f25, lbl_80389094, lbl_80389098, (f32) lbl_80389058, M2C_ERROR(/* Read from unset register $f5 */));
    fn_8017703C(lbl_80388FE8, lbl_80388FE8, (f32) arg4, (f32) arg5, lbl_80388FE8, lbl_80388FE4);
    fn_80180218(0xCCCU, temp_f25, lbl_80389094, lbl_80389098, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
    arg_sp50 = lbl_8038909C * farg1;
    arg_sp54 = lbl_803890A0 * farg1;
    arg_sp58 = lbl_803890A4 * farg1;
    arg_sp40 = lbl_80388FE8;
    arg_sp44 = lbl_80388FE8;
    arg_sp48 = lbl_80388FE8;
    arg_sp30 = lbl_80388FE8;
    arg_sp34 = lbl_80388FE4;
    *((s32 *) &arg_sp38) = lbl_80388FE8;
    fn_801800C4((u32) &arg_sp50, (u32) &arg_sp40, (u32) &arg_sp30);
    /* add `extern f32 fn_800A16AC(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r26 = fn_800A16AC();
    fn_800A16B4(0);
    fn_801775E4();
    arg_sp8 = 0x01000714;
    fn_800A1460(0x10003A28U, 0U, 0U, 0x20U, 0x3CU, 0x88U, 0U, 0U, lbl_80388FE0, farg0, (f32) arg4 * lbl_803890A8, (f32) arg5 * lbl_803890A8, lbl_80388FE8, lbl_80388FE8, lbl_803890AC, lbl_803890AC);
    fn_80177604();
    fn_800A16B4(temp_r26);
    fn_801775E4();
    temp_r28 = arg1 * 0x18;
    fn_8015D8DC((s32) ((u8 *)&lbl_802498B4 + temp_r28), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
    fn_80162108();
    temp_r30 = (u8 *)&lbl_802498B4 + temp_r28;
    if ((s32) M2C_FIELD(temp_r30, s32 *, 4) < 0) {
        goto block_11;
    }
    if (!arg0) {
        goto block_6;
    }
    fn_800C3D54(arg0);
    goto block_7;
block_6:
block_7:
    if ((s32) arg2 != 0) {
        goto block_9;
    }
    fn_80160D18(0, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
    goto block_10;
block_9:
    fn_80160D18(0, (s32) ((u8 *)&lbl_802498B4 + temp_r28), M2C_ERROR(/* Read from unset register $r5 */));
block_10:
    fn_8016213C(M2C_FIELD(temp_r30, s32 *, 4), M2C_FIELD(((u8 *)&lbl_802498B4 + temp_r28), s32 *, 8), M2C_ERROR(/* Read from unset register $r5 */));
block_11:
    fn_80177604();
    fn_8015CD98();
block_12:
    fn_801966B8(0, 0);
    fn_80196720();
    fn_8017703C(arg_sp24, arg_sp20, arg_sp1C, arg_sp18, arg_sp14, arg_sp10);
    temp_f4 = lbl_803890B0 * temp_f29;
    return fn_80180218((u32) (s32) (temp_f4 / lbl_803890B4), temp_f28, temp_f31, temp_f30, temp_f4, M2C_ERROR(/* Read from unset register $f5 */));
}
