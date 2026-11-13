#include "types.h"

extern u8 *lbl_803869E0;
extern u32 lbl_80386AA4;
extern s32 lbl_80386AA8;
extern u32 lbl_80386AAC;
extern u32 lbl_80386AB0;

s32 fn_8017AB90(void) {
    u16 s0;
    u32 temp_r30;
    u32 temp_r30_2;
    u32 temp_r3;
    u32 var_r31;
    u32 var_r3;

    if ((u32) lbl_80386AB0 == 2U) {
        lbl_80386AB0 = 1U;
    } else if ((u32) lbl_80386AB0 == 1U) {
        fn_8017E1E0(lbl_80386AA4, -0xFU);
        lbl_80386AB0 = 0U;
    }
    switch ((u32) lbl_80386AAC) {                   /* irregular */
    case 2:
        temp_r30 = lbl_80386AA4;
        temp_r3 = fn_8017C434(M2C_FIELD(temp_r30, s32 *, 0x10) + 0x90);
        var_r31 = temp_r3;
        if (temp_r3 == 0) {
            var_r31 = temp_r30 + 0x14;
        }
        if (M2C_FIELD(M2C_FIELD(var_r31, void **, 0), u32 (**)(u32), 0x24)(var_r31) != 0U) {
            lbl_80386AAC = 0U;
            return 0;
        }
        fn_80158E10(0U, 0U, 0U);
        fn_80158838(0U, 0U, (u32) M2C_FIELD(lbl_803869E0, u16 *, 4), (u32) M2C_FIELD(lbl_803869E0, u16 *, 6), M2C_ERROR(/* Read from unset register $r7 */));
        fn_801588E8((s32) M2C_FIELD(lbl_803869E0, u16 *, 4), (s32) M2C_FIELD(lbl_803869E0, u16 *, 6), M2C_FIELD(var_r31, s32 *, 4), 0);
        fn_80159194(M2C_FIELD(var_r31, u32 *, 0x1C), 0U);
        fn_80158E10((u32) M2C_FIELD(lbl_803869E0, u8 *, 0x19), (u32) (lbl_803869E0 + 0x1A), 1U);
        lbl_80386AA8 = 1;
        lbl_80386AAC = 1U;
block_16:
    default:
        return 1;
    case 1:
        temp_r30_2 = lbl_80386AA4;
        var_r3 = fn_8017C434(M2C_FIELD(temp_r30_2, s32 *, 0x10) + 0x90);
        if (var_r3 == 0) {
            var_r3 = temp_r30_2 + 0x14;
        }
        if (M2C_FIELD(M2C_FIELD(var_r3, M2C_UNK *, 0), u32 (**)(), 0x24)() != 0U) {
            lbl_80386AAC = 0U;
            return 0;
        }
        fn_8017E1E0(lbl_80386AA4, -0x10U);
        lbl_80386AAC = 0U;
        goto block_16;
    }
}
