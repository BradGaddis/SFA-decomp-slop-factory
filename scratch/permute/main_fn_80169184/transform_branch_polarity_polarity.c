#include "types.h"

extern M2C_UNK *lbl_802FA458;
__declspec(section ".data") extern M2C_UNK lbl_802FA5EC;
extern u32 lbl_80386958;
extern u32 lbl_8038695C;
extern u32 lbl_80386960;
extern s32 lbl_80386964;

u32 fn_80169184(u32 arg0) {
    M2C_UNK **var_r4_2;
    s32 temp_r31;
    s32 var_ctr;
    u32 temp_r3;
    u32 var_r4;
    u32 var_r6;

    if ((u32) lbl_8038695C == 0) {
        goto block_2;
    }
    fn_8016925C();
block_2:
    temp_r31 = arg0 * 0x10;
    temp_r3 = fn_8015FFD4(temp_r31);
    lbl_8038695C = temp_r3;
    if (temp_r3 != 0) {
        goto block_4;
    }
    return 0U;
block_4:
    fn_80160428(temp_r3, (u32) temp_r31);
    lbl_80386964 = 0;
    var_r4 = 0U;
    var_r6 = lbl_8038695C;
    lbl_80386960 = arg0;
    lbl_80386958 = lbl_8038695C;
    goto loop_6;
block_5:
    var_r4 += 1;
    M2C_FIELD(var_r6, s32 *, 4) = (s32) (var_r6 + 0x10);
    var_r6 += 0x10;
loop_6:
    if (var_r4 < (u32) (lbl_80386960 - 1)) {
        goto block_5;
    }
    var_r4_2 = &lbl_802FA458;
    M2C_FIELD(var_r6, s32 *, 4) = 0;
    var_ctr = 0x65;
loop_8:
    *var_r4_2 = &lbl_802FA5EC;
    var_r4_2 += 4;
    var_ctr -= 1;
    if (!(var_ctr != 0)) {
        return 1U;
    }
        goto loop_8;
}
