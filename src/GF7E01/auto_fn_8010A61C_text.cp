#include "types.h"
extern "C" {

__declspec(section ".data") extern M2C_UNK lbl_802DC610;
extern void *lbl_803863B8;
extern const f32 lbl_8038A0A4;

u32 fn_8010A61C(u32 arg0, u32 arg1, f32 farg0) {
    f32 var_f1;
    s16 temp_r7;
    s32 temp_r0;
    s32 temp_r3;
    u32 var_r3;
    void *temp_r6;

    var_r3 = arg0;
    if (M2C_FIELD(arg1, u8 *, 5) & 4) {
        temp_r7 = M2C_FIELD(arg1, s16 *, 0xE0);
        if (temp_r7 > 0) {
            var_f1 = (f32) M2C_FIELD(arg1, s16 *, 0xDE) / (f32) temp_r7;
        } else {
            var_f1 = lbl_8038A0A4;
        }
        if (var_r3 == 0) {
            var_r3 = arg1 + 0x80;
        }
        if ((void *) lbl_803863B8 == NULL) {
            return 0U;
        }
        M2C_FIELD(lbl_803863B8, s32 *, 0x9C) = (s32) (M2C_FIELD(lbl_803863B8, s32 *, 0x9C) + 1);
        if ((s32) M2C_FIELD(lbl_803863B8, s32 *, 0x90) != 0) {
            M2C_FIELD(lbl_803863B8, s32 *, 0x90) = 0;
            M2C_FIELD(lbl_803863B8, s32 *, 0x94) = 0;
        }
        temp_r0 = M2C_FIELD(lbl_803863B8, s32 *, 0x94);
        if (temp_r0 == 0x20) {
            return -1U;
        }
        temp_r6 = (u8 *)&lbl_802DC610 + (temp_r0 << 5);
        M2C_FIELD(temp_r6, f32 *, 0) = (f32) M2C_FIELD(var_r3, f32 *, 0);
        M2C_FIELD(temp_r6, f32 *, 4) = (f32) M2C_FIELD(var_r3, f32 *, 4);
        M2C_FIELD(temp_r6, f32 *, 8) = (f32) M2C_FIELD(var_r3, f32 *, 8);
        M2C_FIELD(((u8 *)&lbl_802DC610 + (M2C_FIELD(lbl_803863B8, s32 *, 0x94) << 5)), f32 *, 0x1C) = var_f1;
        temp_r3 = M2C_FIELD(lbl_803863B8, s32 *, 0x94);
        M2C_FIELD(lbl_803863B8, s32 *, 0x94) = (s32) (temp_r3 + 1);
        return (u32) temp_r3;
    }
    return 0U;
}

}
