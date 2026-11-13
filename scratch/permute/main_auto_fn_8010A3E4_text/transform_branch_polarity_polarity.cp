#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8015F068(M2C_UNK, M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_802DCA10;
extern "C" u32 lbl_80385B04;
extern "C" f32 lbl_80385B08;
extern "C" const f32 lbl_8038A098;
extern "C" const f32 lbl_8038A0A4;
extern "C" f32 lbl_8038A0C8;
extern "C" f32 lbl_8038A0CC;

extern "C" u32 fn_8010A3E4(u32 arg0) {
    u32 temp_r0;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r4;
    u32 temp_ret;
    u32 var_r3;
    void *__restrict temp_r31;

    var_r3 = arg0;
    temp_r31 = (u8 *)&lbl_802DCA10 + (var_r3 << 6);
    if ((s32) var_r3 < 0) {
        goto block_19;
    }
    if ((s32) var_r3 < 4) {
        goto block_3;
    }
    return var_r3;
block_3:
    temp_r0 = M2C_FIELD(temp_r31, u32 *, 0x30);
    if (!(temp_r0 == 0)) {
        return var_r3;
    }
        goto block_19;
        }
        if ((s32) temp_r0 == 3) {
        goto block_15;
        }
        if ((s32) temp_r0 >= 3) {
        goto block_9;
        }
        if ((s32) temp_r0 == 1) {
        goto block_11;
        }
        if ((s32) temp_r0 >= 1) {
        goto block_12;
block_9:
    if ((s32) temp_r0 >= 5) {
        goto block_19;
    }
    goto block_17;
block_11:
    M2C_FIELD(temp_r31, f32 *, 0x2C) = (f32) lbl_8038A098;
    M2C_FIELD(temp_r31, f32 *, 0x20) = (f32) lbl_8038A0A4;
    M2C_FIELD(temp_r31, f32 *, 0x24) = (f32) lbl_8038A098;
    M2C_FIELD(temp_r31, f32 *, 0x28) = (f32) lbl_8038A0A4;
    M2C_FIELD(temp_r31, u32 *, 0x1C) = 0U;
    M2C_FIELD(temp_r31, u32 *, 0x30) = (u32) (M2C_FIELD(temp_r31, u32 *, 0x30) + 1);
block_12:
    M2C_FIELD(temp_r31, u32 *, 0x1C) = (u32) (M2C_FIELD(temp_r31, u32 *, 0x1C) + (lbl_80385B04 * 2));
    temp_ret = fn_8015F068(M2C_FIELD(temp_r31, u32 *, 0x1C), (u32) &lbl_802DCA10, M2C_ERROR(/* Read from unset register $f1 */));
    var_r3 = temp_ret;
    M2C_FIELD(temp_r31, f32 *, 0x24) = (f32) (lbl_8038A0C8 * M2C_BITWISE(f32, temp_ret));
    if ((s32) M2C_FIELD(temp_r31, u32 *, 0x1C) < 0x4000) {
        goto block_19;
    }
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(temp_r31, f32 *, 0x24) != lbl_8038A0A4) {
        goto block_19;
    }
    M2C_FIELD(temp_r31, f32 *, 0x24) = (f32) lbl_8038A0A4;
    temp_r3 = M2C_FIELD(temp_r31, u32 *, 0x30);
    M2C_FIELD(temp_r31, u32 *, 0x30) = (u32) (temp_r3 + 1);
    return temp_r3;
block_15:
    M2C_FIELD(temp_r31, f32 *, 0x2C) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x2C) + lbl_80385B08);
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_FIELD(temp_r31, f32 *, 0x2C) != lbl_8038A0A4) {
        goto block_19;
    }
    M2C_FIELD(temp_r31, u32 *, 0x1C) = 0x8000U;
    temp_r3_2 = M2C_FIELD(temp_r31, u32 *, 0x30);
    M2C_FIELD(temp_r31, u32 *, 0x30) = (u32) (temp_r3_2 + 1);
    return temp_r3_2;
block_17:
    temp_r4 = M2C_FIELD(temp_r31, u32 *, 0x1C);
    M2C_FIELD(temp_r31, u32 *, 0x1C) = (u32) (temp_r4 + ((s32) (((u32) lbl_80385B04 >> 0x1FU) + lbl_80385B04) >> 1));
    M2C_FIELD(temp_r31, f32 *, 0x28) = (f32) (lbl_8038A0A4 + M2C_BITWISE(f32, fn_8015F068(M2C_FIELD(temp_r31, u32 *, 0x1C), temp_r4, M2C_ERROR(/* Read from unset register $f1 */))));
    M2C_FIELD(temp_r31, f32 *, 0x20) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x20) + lbl_80385B08);
    M2C_FIELD(temp_r31, f32 *, 0x24) = (f32) -((lbl_8038A0CC * lbl_80385B08) - M2C_FIELD(temp_r31, f32 *, 0x24));
    var_r3 = M2C_FIELD(temp_r31, u32 *, 0x1C);
    if ((s32) var_r3 < 0xC000) {
        goto block_19;
    }
    M2C_FIELD(temp_r31, u32 *, 0x30) = 0U;
block_19:
    return var_r3;
}
