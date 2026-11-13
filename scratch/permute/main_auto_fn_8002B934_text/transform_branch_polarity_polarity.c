#include "types.h"
extern u32 sp30;
extern u32 sp2C;
extern u32 fn_8002BD38();
extern u32 fn_8002BDA0();

M2C_UNK fn_8015D214(s32, f32);                      /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80223470;
__declspec(section ".data") extern M2C_UNK lbl_80223480;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern volatile f32 lbl_80385B08;
extern const f32 lbl_803871EC;
extern const f32 lbl_803871F0;
extern const f32 lbl_80387200;
extern const f32 lbl_80387220;
extern f32 lbl_80387244;
extern const f32 lbl_80387248;
extern const f32 lbl_8038724C;

u32 fn_8002B934(u32 arg0) {
    f32 sp3C;
    f32 sp38;
    f32 sp34;
    f32 sp28;
    void *temp_r3;
    M2C_UNK sp8;
    M2C_UNK sp20;
    s32 sp14;
    s32 sp10;
    s32 sp1C;
    f32 temp_f1;
    f32 temp_f2;
    u32 *var_r3;
    u32 temp_ret;
    u32 temp_ret_2;
    s32 sp18;
    void *temp_r3_2;

    if ((u32) (M2C_FIELD(arg0, s32 *, 0) + 0x10000) == -1U) {
        return 0U;
    }
    var_r3 = M2C_FIELD(arg0, u32 **, 0xC0);
    if ((var_r3 != NULL) && ((u32) *var_r3 == (u32) M2C_FIELD(arg0, u32 *, 0xC4))) {

    } else {
        var_r3 = NULL;
    }
    if (!(var_r3 != NULL)) {
        return 0U;
    }
        return (u32) var_r3;
        }
        M2C_FIELD(arg0, u32 (**)(u32), 0x20) = fn_8002BDA0;
        M2C_FIELD(arg0, f32 *, 0xF0) = (f32) (lbl_80387244 * (f32) (fn_800203E4(0xA) - 5));
        M2C_FIELD(arg0, f32 *, 0xF4) = (f32) ((lbl_80387244 * (f32) fn_800203E4(0xA)) + lbl_803871F0);
        M2C_FIELD(arg0, f32 *, 0xF8) = (f32) (lbl_80387244 * (f32) (fn_800203E4(0xA) - 5));
        M2C_FIELD(arg0, f32 *, 0xFC) = (f32) ((lbl_80387248 * (f32) fn_800203E4(5)) + lbl_80387220);
        M2C_FIELD(arg0, s32 *, 0x120) = (s32) (lbl_80385B08 * (f32) (fn_800203E4(0x1000) - 0x800));
        M2C_FIELD(arg0, s32 *, 0x124) = (s32) (lbl_80385B08 * (f32) (fn_800203E4(0x1000) - 0x800));
        temp_f1 = (f32) (fn_800203E4(0x1000) - 0x800);
        M2C_FIELD(arg0, s32 *, 0x128) = (s32) (lbl_80385B08 * temp_f1);
        fn_8015D214(arg0 + 0x40, temp_f1);
        sp34 = M2C_FIELD(&lbl_80223470, f32 *, 0);
        sp38 = M2C_FIELD(&lbl_80223470, f32 *, 4);
        sp3C = M2C_FIELD(&lbl_80223470, f32 *, 8);
        fn_8015EAE8(arg0 + 0x110, &sp34);
        sp34 = M2C_FIELD(&lbl_80223480, f32 *, 0);
        sp38 = M2C_FIELD(&lbl_80223480, f32 *, 4);
        sp3C = M2C_FIELD(&lbl_80223480, f32 *, 8);
        fn_8015EAE8(arg0 + 0x100, &sp34);
        M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x70);
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x74);
        M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x78);
        M2C_FIELD(arg0, u8 *, 0xB0) = (u8) (M2C_FIELD(arg0, u8 *, 0xB0) & ~0x80);
        M2C_FIELD(arg0, void (**)(void *), 0x24) = (void (*)(void *))(fn_8002BD38);
        fn_800D31D8(arg0 + 0x12C, 0U, lbl_803871EC, M2C_ERROR(/* Read from unset register $f2 */));
        fn_800D335C((u32) &sp20, arg0 + 0x12C, arg0, 0x16U, 0U, 0U, 0U, 1U, lbl_80387200);
        sp18 = M2C_FIELD(arg0, s32 *, 0x12C);
        sp1C = M2C_FIELD(arg0, s32 *, 0x130);
        fn_800D2DF8(&sp18, arg0 + 0x40);
        sp10 = M2C_FIELD(arg0, s32 *, 0x12C);
        sp14 = M2C_FIELD(arg0, s32 *, 0x130);
        fn_800D2D78(&sp10, arg0 + 0x80);
        temp_f2 = M2C_FIELD(arg0, f32 *, 0xFC);
        M2C_FIELD(arg0, f32 *, 0xFC) = (f32) (temp_f2 - lbl_80385B08);
        if (M2C_FIELD(arg0, f32 *, 0xFC) < lbl_803871EC) {
        fn_800D31D8(arg0 + 0x12C, 1U, lbl_803871EC, temp_f2);
        fn_800D335C((u32) &sp8, 0U, 0U, 0x17U, arg0 + 0x80, 0U, 0U, 1U, lbl_80387200);
        fn_8003CFD0((u32) &lbl_802B2900, arg0);
        } else {
        M2C_FIELD(arg0, f32 *, 0xF4) = (f32) -((lbl_8038724C * lbl_80385B08) - M2C_FIELD(arg0, f32 *, 0xF4));
        fn_8015E8DC(&sp28, arg0 + 0xF0, M2C_ERROR(/* Read from unset register $r5 */));
        M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + sp28);
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + sp2C);
        M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + sp30);
        fn_8015D1C4();
        temp_ret = fn_8015D2A4((u32) M2C_FIELD(arg0, s32 *, 0x120), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        temp_ret_2 = fn_8015D484((u32) M2C_FIELD(arg0, s32 *, 0x124), (u32) (u64) temp_ret, M2C_ERROR(/* Read from unset register $r5 */), M2C_BITWISE(f32, temp_ret), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        fn_8015D660((u32) M2C_FIELD(arg0, s32 *, 0x128), (u32) (u64) temp_ret_2, M2C_ERROR(/* Read from unset register $r5 */), M2C_BITWISE(f32, temp_ret_2), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        temp_r3 = (void *)(arg0 + 0x110);
        fn_8015EAE8(temp_r3, temp_r3);
        temp_r3_2 = (void *)(arg0 + 0x100);
        fn_8015EAE8(temp_r3_2, temp_r3_2);
}
