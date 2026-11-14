#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8022C1E0;
extern const f32 lbl_803882D0;
extern const f32 lbl_803882D4;

u32 fn_80082024(u32 arg0) {
    s32 temp_r30;
    u32 temp_r31;
    u32 var_r3;
    void *temp_r3;
    u8 temp_r28;

    var_r3 = arg0;
    temp_r31 = var_r3;
    if (!(M2C_FIELD(var_r3, f32 *, 0x260) <= lbl_803882D4)) {
        goto block_8;
    }
    M2C_FIELD(temp_r31, s8 *, 0x215) = 0;
    if (fn_80032A8C(var_r3, M2C_FIELD(temp_r31, u32 *, 0x100)) != 0) {
        goto block_3;
    }
    M2C_FIELD(temp_r31, u16 *, 0xEA) = (u16) M2C_FIELD(M2C_FIELD(temp_r31, u32 *, 0x100), u16 *, 0xEA);
    M2C_FIELD(temp_r31, u16 *, 0xEC) = (u16) M2C_FIELD(M2C_FIELD(temp_r31, u32 *, 0x100), u16 *, 0xEC);
    M2C_FIELD(temp_r31, s32 *, 0x2D4) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x2D4) = 0;
    M2C_FIELD(temp_r31, s8 *, 0x3A4) = 0;
    M2C_FIELD(temp_r31, f32 *, 0x148) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x148) + M2C_FIELD(temp_r31, f32 *, 0x318));
    M2C_FIELD(temp_r31, f32 *, 0x14C) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x14C) + M2C_FIELD(temp_r31, f32 *, 0x31C));
    M2C_FIELD(temp_r31, f32 *, 0x150) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x150) + M2C_FIELD(temp_r31, f32 *, 0x320));
    fn_800790F4((void *) temp_r31, (s32) M2C_FIELD(temp_r31, u32 *, 0x100));
    return fn_80091A44((u32) (s8) M2C_FIELD(temp_r31, u8 *, 0x1FA), 0x9DU, 0U, 0U, 0U, lbl_803882D0, lbl_803882D4);
block_3:
    M2C_FIELD(temp_r31, u32 *, 0x100) = 0U;
    M2C_FIELD(temp_r31, s32 *, 0x2D4) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x2D4) = 0;
    M2C_FIELD(temp_r31, s8 *, 0x3A4) = 0;
    M2C_FIELD(temp_r31, f32 *, 0x148) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x148) + M2C_FIELD(temp_r31, f32 *, 0x318));
    M2C_FIELD(temp_r31, f32 *, 0x14C) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x14C) + M2C_FIELD(temp_r31, f32 *, 0x31C));
    M2C_FIELD(temp_r31, f32 *, 0x150) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x150) + M2C_FIELD(temp_r31, f32 *, 0x320));
    M2C_FIELD(temp_r31, s8 *, 0x216) = 0;
    temp_r28 = M2C_FIELD(temp_r31, u8 *, 0x200);
    temp_r3 = M2C_FIELD(temp_r31, void **, 0x32C);
    temp_r30 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(temp_r31, u8 *, 0x1FE) * 0xC)), s16 *, 8);
    if (temp_r30 == 1) {
        goto block_7;
    }
    if ((s16) M2C_FIELD(temp_r3, s16 *, 6) == (s32) ((s8) temp_r28 + 0x7D)) {
        goto block_7;
    }
    fn_80094D18((s32) temp_r3);
    if (temp_r30 != 0) {
        goto block_7;
    }
    fn_80094D18(temp_r31 + 0x330, (s8) temp_r28 + 0x7D);
block_7:
    var_r3 = 2;
    M2C_FIELD(temp_r31, s8 *, 0x1FE) = 1;
    M2C_FIELD(temp_r31, s8 *, 0x1FF) = 2;
    M2C_FIELD(temp_r31, s8 *, 0x367) = 0;
block_8:
    return var_r3;
}
