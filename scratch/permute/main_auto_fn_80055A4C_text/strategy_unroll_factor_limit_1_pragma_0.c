#pragma ppc_unroll_factor_limit 1
#include "types.h"
extern u32 fn_80095280();

f32 fn_8004A61C(u32);                               /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;

u32 fn_80055A4C(u32 arg0) {
    M2C_UNK sp10;
    f32 temp_f1;
    s32 temp_r0;
    void *temp_r3;
    void *temp_r4;

    u32 saved_reg_lr;
    u32 saved_reg_r31;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, -4) = (s32) saved_reg_r31;
    fn_80016560(2U, 0U, -0x100U);
    if (((s32) M2C_FIELD(arg0, s32 *, 0x34) == 3) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) > 6U)) {
        fn_8003CE84((u32) &lbl_802B2900, arg0);
        fn_8003CFD0((u32) &lbl_802B2900, arg0);
    } else {
        M2C_FIELD(arg0, s16 *, 0x262) = 0;
        if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 4) {
            temp_r4 = M2C_FIELD(arg0, void **, 0x338);
            if ((u8) M2C_FIELD(temp_r4, u8 *, 0x180) == 0) {
                M2C_FIELD(temp_r4, u8 *, 0x180) = 1U;
                M2C_FIELD(M2C_FIELD(arg0, void **, 0x338), u8 *, 0x181) = (u8) M2C_FIELD(arg0, u8 *, 0x156);
                M2C_FIELD(M2C_FIELD(arg0, void **, 0x338), u8 *, 0x182) = (u8) M2C_FIELD(arg0, u8 *, 0x157);
                M2C_FIELD(arg0, u8 *, 0x156) = 0U;
                M2C_FIELD(arg0, u8 *, 0x157) = 0U;
                fn_8004827C((s32) arg0);
            }
            goto block_19;
        }
        temp_r3 = M2C_FIELD(arg0, void **, 0x338);
        if ((u8) M2C_FIELD(temp_r3, u8 *, 0x180) != 0) {
            M2C_FIELD(temp_r3, u8 *, 0x180) = 0U;
            M2C_FIELD(arg0, u8 *, 0x156) = (u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x338), u8 *, 0x181);
            M2C_FIELD(arg0, u8 *, 0x157) = (u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x338), u8 *, 0x182);
        }
        fn_800481A4((void *) arg0, 1);
        temp_f1 = fn_8004A61C(arg0);
        temp_r0 = M2C_FIELD(arg0, s32 *, 0x34);
        switch (temp_r0) {                          /* irregular */
        case 2:
            fn_80056C4C(arg0);
            break;
        case 3:
            fn_800562F0(arg0, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
            break;
        case 4:
            fn_80055C4C(arg0);
            break;
        }
        if ((u32) (M2C_FIELD(arg0, s32 *, 0) + 0x10000) != -1U) {
            fn_80045A1C((void *) arg0);
            fn_80047DF4(arg0);
block_19:
            fn_8008C92C(arg0 + 0x80, arg0 + 0x2F8, arg0 + 0x31C, (u32) &sp10, arg0, 6U, 1U, M2C_BITWISE(f32, fn_8008C92C(arg0 + 0x80, arg0 + 0x2E0, arg0 + 0x310, arg0 + 0x2D0, arg0, 6U, 0U, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
            fn_80046568(arg0);
            if ((u8) M2C_FIELD(arg0, u8 *, 0x156) != 0) {
                fn_8008E61C(M2C_FIELD(arg0, u32 *, 0xA8));
            }
        }
    }
    return fn_80016388(2U, 0U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
}
