#include "types.h"

M2C_UNK fn_80188D50(s32, u32, u32, u32, u32, u32, u32, u32, u32); /* extern */
M2C_UNK fn_8018983C();                              /* extern */
M2C_UNK fn_8018989C();                              /* extern */
M2C_UNK fn_8018939C(u32, u32, u32, u32);            /* extern */
M2C_UNK fn_801EFB1C(f32);                           /* extern */
M2C_UNK fn_8017C434(u32, s32);                      /* extern */
extern u8 *lbl_803869E0;
extern void *lbl_80386AA4;
extern s32 lbl_80386AB0;

u32 fn_8017AD2C(u32 *arg0, u32 *arg1, u32 *arg2, u32 *arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    u32 temp_r3;
    u32 temp_r6;
    u32 temp_r7;
    u32 var_r31;
    u8 *temp_r26;
    u32 v;

    temp_r26 = lbl_80386AA4;
    temp_r3 = fn_8017C434(M2C_FIELD(temp_r26, s32 *, 0x10) + 0x90, -15);
    var_r31 = temp_r3;
    if (temp_r3 == 0) {
        var_r31 = (u32) (temp_r26 + 0x14);
    }
    if (M2C_FIELD(M2C_FIELD(var_r31, void **, 0), u32 (**)(u32), 0x24)(var_r31) != 0U) {
        lbl_80386AB0 = 0;
        return 0U;
    }
    *arg0 = fn_801EFB1C(farg0);
    *arg1 = fn_801EFB1C(farg1);
    *arg2 = fn_801EFB1C(farg2);
    *arg3 = fn_801EFB1C(farg3);
    v = *arg0;
    if (v & 1) {
        *arg0 = v - 1;
        *arg2 = *arg2 + 1;
    }
    v = *arg2;
    *arg2 = v + (v & 1);
    v = *arg1;
    if (v & 1) {
        *arg1 = v - 1;
        *arg3 = *arg3 + 1;
    }
    temp_r7 = *arg3;
    *arg3 = temp_r7 + (temp_r7 & 1);
    fn_8018939C(0U, 0U, 0U, 0U);
    temp_r7 = *arg3;
    temp_r6 = *arg2;
    fn_80188D50(M2C_FIELD(var_r31, s32 *, 0x1C), *arg0, *arg1, temp_r6, temp_r7, temp_r6, temp_r7, M2C_FIELD(var_r31, s32 *, 4), 0U);
    fn_8018939C((u32) M2C_FIELD(lbl_803869E0, u8 *, 0x19), (u32) (lbl_803869E0 + 0x1A), 1U, (u32) (lbl_803869E0 + 0x32));
    fn_8018983C();
    fn_8018989C();
    *arg0 = *arg0 & 1;
    *arg1 = *arg1 & 1;
    M2C_FIELD(M2C_FIELD(var_r31, void **, 0), M2C_UNK (**)(u32, u32, u32), 0x18)(var_r31, *arg2, *arg3);
    return 1U;
}
