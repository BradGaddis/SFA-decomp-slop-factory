#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80381FE0;

void fn_801EB6C8(M2C_UNK *);
void fn_801EB6C0(M2C_UNK *);
void fn_80003488(void *, u32, s32);

u32 fn_801E8E7C(u32 arg0)
{
    u32 var_r31;
    s32 temp_r29;

    var_r31 = 0;
    fn_801EB6C8(&lbl_80381FE0);
    if (M2C_FIELD(&lbl_80381FE0, s32 *, 4) == 2) {
        var_r31 = 0x100;
    } else {
        temp_r29 = ((M2C_FIELD(&lbl_80381FE0, s32 *, 8) + M2C_FIELD(&lbl_80381FE0, s32 *, 4)) % 2) * 0xC;
        fn_80003488((u8 *)&lbl_80381FE0 + temp_r29 + 0xC, arg0, 0xC);
        M2C_FIELD((u8 *)&lbl_80381FE0 + temp_r29, u32 *, 0x10) = M2C_FIELD(&lbl_80381FE0, u32 *, 0x24);
        M2C_FIELD(&lbl_80381FE0, u32 *, 0x24) = M2C_FIELD(&lbl_80381FE0, u32 *, 0x24) + 1;
        if (M2C_FIELD(&lbl_80381FE0, u32 *, 0x24) < 0x100U) {
            M2C_FIELD(&lbl_80381FE0, u32 *, 0x24) = 0x100U;
        }
        M2C_FIELD(&lbl_80381FE0, s32 *, 4) = M2C_FIELD(&lbl_80381FE0, s32 *, 4) + 1;
    }
    fn_801EB6C0(&lbl_80381FE0);
    return var_r31;
}
