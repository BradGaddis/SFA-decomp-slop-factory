#include "types.h"

extern f32 fn_11_38D38();                      /* extern */
extern M2C_UNK fn_11_3A398(); /* extern */
extern M2C_UNK fn_11_3C948();   /* extern */
extern u32 fn_11_416B8();                     /* extern */
__declspec(section ".data") extern const f32 lbl_11_rodata_B74;
__declspec(section ".data") extern const f32 lbl_11_rodata_B78;
__declspec(section ".data") extern f32 lbl_11_rodata_B7C;
__declspec(section ".data") extern f32 lbl_11_rodata_B80;
__declspec(section ".data") extern f32 lbl_11_rodata_B84;
__declspec(section ".data") extern f32 lbl_11_rodata_B88;
__declspec(section ".data") extern f32 lbl_11_rodata_B8C;
__declspec(section ".data") extern f32 lbl_11_rodata_B90;
extern M2C_UNK lbl_80223480;
extern u32 lbl_80385AFC;
extern f32 lbl_80385B08;

void fn_11_10FFC(u8 *arg0) {
    u8 sp_frame[32] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(s32 *)(sp_frame - 0xC))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x0))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x10))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))

    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    s32 temp_r0;
    s32 var_r5;
    s32 var_r5_2;
    u16 var_r3;
    u32 temp_ret;
    u32 temp_ret_2;

    f32 __m2c_bw1;
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_r0 == 1) {
        goto block_11;
    }
    if (temp_r0 >= 1) {
        goto block_34;
    }
    if (temp_r0 >= 0) {
        goto block_4;
    }
    return;
block_4:
    fn_11_3C948(M2C_FIELD(arg0, s32 *, 0x100), arg0 + 0x140, arg0 + 0x14C, arg0 + 0x150);
    M2C_FIELD(arg0, f32 *, 0x158) = fn_11_38D38(M2C_FIELD(arg0, s32 *, 0x100), 4);
    M2C_FIELD(arg0, f32 *, 0x154) = fn_11_38D38(M2C_FIELD(arg0, s32 *, 0x100), 3);
    M2C_FIELD(arg0, f32 *, 0x120) = fn_11_38D38(M2C_FIELD(arg0, s32 *, 0x100), 1);
    if (lbl_11_rodata_B74 != M2C_FIELD(arg0, f32 *, 0x120)) {
        goto block_6;
    }
    M2C_FIELD(arg0, f32 *, 0x120) = (f32) lbl_11_rodata_B78;
block_6:
    M2C_FIELD(arg0, f32 *, 0x128) = fn_11_38D38(M2C_FIELD(arg0, s32 *, 0x100), 6);
    if (lbl_11_rodata_B74 != M2C_FIELD(arg0, f32 *, 0x128)) {
        goto block_8;
    }
    M2C_FIELD(arg0, f32 *, 0x128) = (f32) lbl_11_rodata_B7C;
block_8:
    M2C_FIELD(arg0, f32 *, 0x130) = fn_11_38D38(M2C_FIELD(arg0, s32 *, 0x100), 7);
    if (lbl_11_rodata_B74 != M2C_FIELD(arg0, f32 *, 0x130)) {
        goto block_10;
    }
    M2C_FIELD(arg0, f32 *, 0x130) = (f32) lbl_11_rodata_B80;
block_10:
    M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_11_rodata_B84;
    M2C_FIELD(arg0, f32 *, 0x124) = (f32) lbl_11_rodata_B84;
    M2C_FIELD(arg0, f32 *, 0x12C) = (f32) lbl_11_rodata_B84;
    fn_11_3A398(arg0 + 0x140, arg0 + 0x110, &lbl_11_rodata_B84, M2C_FIELD(arg0, f32 *, 0x14C), M2C_FIELD(arg0, f32 *, 0x150));
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
    return;
block_11:
    fn_801269FC(NULL, arg0 + 0x110);
    arg_sp40 = M2C_FIELD(arg0, f32 *, 0x110) - M2C_FIELD(arg0, f32 *, 0x80);
    arg_sp44 = M2C_FIELD(arg0, f32 *, 0x114) - M2C_FIELD(arg0, f32 *, 0x84);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x118);
    arg_sp48 = temp_f1 - M2C_FIELD(arg0, f32 *, 0x88);
    __m2c_bw1 = (fn_80020510(temp_f1, M2C_ERROR(/* Read from unset register $f2 */)));
    temp_f1_2 = (*( f32 *)(void *)&__m2c_bw1);
    fn_800319F0((u32) &arg_sp14, (u32) &arg_sp10, (u32) &arg_sp40, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
    if (!(temp_f1_2 < M2C_FIELD(arg0, f32 *, 0x154))) {
        goto block_15;
    }
    if (!(M2C_FIELD(arg0, f32 *, 0x12C) < lbl_11_rodata_B74)) {
        goto block_15;
    }
    if (!(M2C_FIELD(arg0, f32 *, 0x124) < lbl_11_rodata_B74)) {
        goto block_15;
    }
    M2C_FIELD(arg0, f32 *, 0x124) = (f32) M2C_FIELD(arg0, f32 *, 0x128);
    fn_8015D1C4();
    temp_ret = fn_8015D484(M2C_FIELD(arg0, u32 *, 0x94), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    fn_8015D2A4(M2C_FIELD(arg0, u32 *, 0x90), (u32) (u64) temp_ret, M2C_ERROR(/* Read from unset register $r5 */), (*( f32 *)(void *)&(temp_ret)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    fn_8015EAE8(&arg_sp30, &lbl_80223480);
    fn_800284DC((u32) arg0, (u32) (arg0 + 0x80), (u32) &arg_sp30, 0x69U);
    M2C_FIELD(arg0, f32 *, 0x11C) = (f32) M2C_FIELD(arg0, f32 *, 0x120);
block_15:
    if (!(temp_f1_2 < M2C_FIELD(arg0, f32 *, 0xEC))) {
        goto block_17;
    }
    fn_8001F548((u32) arg0, 0U);
block_17:
    if ((s16) M2C_FIELD(arg0, s16 *, 0xF4) == 0xB) {
        goto block_21;
    }
    M2C_FIELD(arg0, u32 *, 0x94) = (u32) (M2C_FIELD(arg0, u32 *, 0x94) + 0x200);
    var_r3 = (u16) M2C_FIELD(arg0, u32 *, 0x94);
    if ((s32) var_r3 < 0x8000) {
        goto block_20;
    }
    var_r3 += 0xFFFF0000;
block_20:
    M2C_FIELD(arg0, u32 *, 0x94) = (u32) var_r3;
block_21:
    var_r5 = (s32) ((lbl_11_rodata_B88 * (lbl_80385B08 * fn_11_38D38(M2C_FIELD(arg0, s32 *, 0x100), 0xA))) / lbl_11_rodata_B8C);
    if (var_r5 != 0) {
        goto block_23;
    }
    var_r5 = (s32) (((u32) lbl_80385AFC >> 0x1FU) + lbl_80385AFC) >> 1;
block_23:
    M2C_FIELD(arg0, u32 *, 0x90) = fn_11_416B8(M2C_FIELD(arg0, u32 *, 0x90), arg_sp14, var_r5);
    var_r5_2 = (s32) ((lbl_11_rodata_B88 * (lbl_80385B08 * fn_11_38D38(M2C_FIELD(arg0, s32 *, 0x100), 9))) / lbl_11_rodata_B8C);
    if (var_r5_2 != 0) {
        goto block_25;
    }
    var_r5_2 = (s32) (((u32) lbl_80385AFC >> 0x1FU) + lbl_80385AFC) >> 1;
block_25:
    M2C_FIELD(arg0, u32 *, 0x94) = fn_11_416B8(M2C_FIELD(arg0, u32 *, 0x94), arg_sp10, var_r5_2);
    temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x124);
    if (!(temp_f1_3 > lbl_11_rodata_B74)) {
        goto block_31;
    }
    M2C_FIELD(arg0, f32 *, 0x124) = (f32) (temp_f1_3 - lbl_80385B08);
    if (!(M2C_FIELD(arg0, f32 *, 0x124) > lbl_11_rodata_B74)) {
        goto block_29;
    }
    M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (M2C_FIELD(arg0, f32 *, 0x11C) - lbl_80385B08);
    if (!(M2C_FIELD(arg0, f32 *, 0x11C) < lbl_11_rodata_B74)) {
        goto block_30;
    }
    fn_8015D1C4();
    /* add `extern f32 fn_8015D484(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret_2 = fn_8015D484(M2C_FIELD(arg0, u32 *, 0x94), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    fn_8015D2A4(M2C_FIELD(arg0, u32 *, 0x90), (u32) (u64) temp_ret_2, M2C_ERROR(/* Read from unset register $r5 */), (*( f32 *)(void *)&(temp_ret_2)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    fn_8015EAE8(&arg_sp20, &lbl_80223480);
    fn_800284DC((u32) arg0, (u32) (arg0 + 0x80), (u32) &arg_sp20, 0x69U);
    fn_800CF3D0((u32) arg0, 0x69U, (u32) (arg0 + 0x40), 0U, 1U, lbl_11_rodata_B90);
    M2C_FIELD(arg0, f32 *, 0x11C) = (f32) M2C_FIELD(arg0, f32 *, 0x120);
    goto block_30;
block_29:
    M2C_FIELD(arg0, f32 *, 0x124) = (f32) lbl_11_rodata_B84;
    M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_11_rodata_B84;
    M2C_FIELD(arg0, f32 *, 0x12C) = (f32) M2C_FIELD(arg0, f32 *, 0x130);
block_30:
    M2C_FIELD(arg0, s32 *, 0x134) = (s32) (M2C_FIELD(arg0, s32 *, 0x134) + (lbl_80385AFC * 2));
    return;
block_31:
    temp_f1_4 = M2C_FIELD(arg0, f32 *, 0x12C);
    if (!(temp_f1_4 > lbl_11_rodata_B74)) {
        goto block_34;
    }
    M2C_FIELD(arg0, f32 *, 0x12C) = (f32) (temp_f1_4 - lbl_80385B08);
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0x12C) != lbl_11_rodata_B74) {
        goto block_34;
    }
    M2C_FIELD(arg0, f32 *, 0x12C) = (f32) lbl_11_rodata_B84;
block_34:
    return;
}
