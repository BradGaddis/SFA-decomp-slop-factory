#include "types.h"

extern s32 fn_80176D58(s32, s32);
extern s32 fn_80176E98(s32, s32);
extern void fn_80175880(void *, s32);
extern void fn_801758C4(u32);
extern u8 lbl_802FBA80[];
extern u8 lbl_802FBAC0[];

void fn_80176C74(s32 arg0, s32 arg1) {
    u32 temp_r31;
    s32 var_r31;
    u32 temp_r30;
    s32 var_r30;

    if ((u32) M2C_FIELD(lbl_802FBA80, u32 *, 0) != 0) {
        fn_80176D58(M2C_FIELD(lbl_802FBA80, s32 *, 0x1C), M2C_FIELD(lbl_802FBA80, s32 *, 0x1C) + ((M2C_FIELD(lbl_802FBA80, u32 *, 0) * 8) - 8));
        var_r30 = M2C_FIELD(lbl_802FBA80, s32 *, 0x1C);
        temp_r31 = var_r30 + (M2C_FIELD(lbl_802FBA80, u32 *, 0) * 8);
        while (var_r30 != temp_r31) {
            fn_80175880(M2C_FIELD(var_r30, void **, 4), 1);
            var_r30 += 8;
        }
    }
    fn_801758C4(1U);
    if ((u32) M2C_FIELD(lbl_802FBAC0, u32 *, 0) != 0) {
        fn_80176E98(M2C_FIELD(lbl_802FBAC0, s32 *, 0x1C), M2C_FIELD(lbl_802FBAC0, s32 *, 0x1C) + ((M2C_FIELD(lbl_802FBAC0, u32 *, 0) * 8) - 8));
        var_r31 = M2C_FIELD(lbl_802FBAC0, s32 *, 0x1C);
        temp_r30 = var_r31 + (M2C_FIELD(lbl_802FBAC0, u32 *, 0) * 8);
        while (var_r31 != temp_r30) {
            fn_80175880(M2C_FIELD(var_r31, void **, 4), 1);
            var_r31 += 8;
        }
    }
}
