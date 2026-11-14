#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_801A825C(M2C_UNK);
extern "C" M2C_UNK fn_801CDF60(M2C_UNK);
extern "C" M2C_UNK fn_801D6BC0(M2C_UNK);
extern "C" M2C_UNK fn_801D979C(M2C_UNK);
extern "C" M2C_UNK fn_801E04E8(M2C_UNK);
extern "C" M2C_UNK fn_801E0538(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801E07B8();
extern "C" M2C_UNK fn_801E080C(M2C_UNK);
extern "C" M2C_UNK fn_801E082C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801E08F8(M2C_UNK);
extern "C" M2C_UNK fn_801E0934();
extern "C" M2C_UNK fn_801E0940(M2C_UNK);
extern "C" M2C_UNK fn_801E3908(void *);
extern "C" M2C_UNK fn_801E3E14(M2C_UNK);
extern "C" M2C_UNK fn_801E4218(void *);
extern "C" M2C_UNK fn_801E4398(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801E4E98(void *);
extern "C" M2C_UNK fn_801E5FEC(void *);
extern "C" M2C_UNK fn_801E6078(void *);

__declspec(section ".data") extern M2C_UNK lbl_8021BE28;

extern "C" u32 fn_801E5904(u32 arg0) {
    s32 temp_r0;
    s32 temp_r28_2;
    s32 temp_r30;
    s32 temp_r3_2;
    s32 temp_r3_4;
    s32 temp_r3_5;
    s32 temp_r3_6;
    s32 var_r3;
    u32 temp_r28;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 b0;
    void **temp_r3;
    void **temp_r3_3;
    void *temp_r27;
    void *temp_r5;
    void *temp_r4;

    temp_r0 = M2C_FIELD(arg0, s32 *, 8);
    if (temp_r0 == 2) {
        goto block_36;
    }
    if (temp_r0 >= 2) {
        goto block_44;
    }
    if (temp_r0 == 0) {
        goto block_44;
    }
    if (temp_r0 >= 0) {
        goto block_6;
    }
    goto block_44;
block_6:
    temp_r30 = M2C_FIELD(arg0, s32 *, 0x40);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x1C0) != 1) {
        goto block_25;
    }
    fn_801E07B8();
    if ((s32) ((s32)0) != 2) {
        goto block_9;
    }
    var_r3 = -1;
    goto block_14;
block_9:
    temp_r3 = M2C_FIELD(arg0, void ***, 0x1D0);
    if (temp_r3 == NULL) {
        goto block_11;
    }
    temp_r4 = *temp_r3;
    M2C_FIELD(temp_r4, M2C_UNK (**)(void *), 0x14)(temp_r4);
block_11:
    fn_801E082C(M2C_FIELD(arg0, s32 *, 0x44), M2C_FIELD(arg0, s32 *, 0x1B8), M2C_FIELD(arg0, s32 *, 0x1C4), M2C_FIELD(arg0, s32 *, 0x1C8), M2C_FIELD(arg0, s32 *, 0x1CC));
    fn_801E080C(M2C_FIELD(arg0, s32 *, 0x44));
    if ((s32) ((s32)0) != -1) {
        goto block_13;
    }
    M2C_FIELD(arg0, s32 *, 8) = 4;
    fn_801E3E14(-0x66);
    fn_801E0538( (M2C_UNK)((s32) ((u8 *)&lbl_8021BE28 + 0x5C)) , M2C_FIELD(arg0, s32 *, 0x1B8));
    var_r3 = -1;
    M2C_FIELD(arg0, s32 *, 0x1C0) = 0;
    goto block_14;
block_13:
    fn_801E3908((void *) arg0);
    var_r3 = 1;
block_14:
    if (var_r3 != 1) {
        goto block_16;
    }
    M2C_FIELD(arg0, s32 *, 0x1C0) = 0;
block_16:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x294) != 1) {
        goto block_27;
    }
    temp_r27 = (void *) (arg0 + 0x294);
    temp_r28 = fn_801D979C(M2C_FIELD(arg0, s32 *, 0x40));
    /* add `extern f32 fn_801E6078(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3_2 = fn_801E6078( (void *)(M2C_UNK)(temp_r27) );
    if ((s32) temp_r28 != 3) {
        goto block_33;
    }
    if (temp_r3_2 == 2) {
        goto block_20;
    }
    temp_r3_3 = M2C_FIELD(temp_r27, void ***, 0xC);
    temp_r5 = *temp_r3_3;
    if (M2C_FIELD(temp_r5, s32 (**)(void **, M2C_UNK, void *), 0x24)(temp_r3_3, 1, temp_r5) != 0) {
        goto block_33;
    }
block_20:
    fn_801E4E98((void *) arg0);
    if ((s8) M2C_FIELD(arg0, u8 *, 0x76) != 0) {
        goto block_22;
    }
    fn_801E4398(arg0, 0U);
block_22:
    if ((s32) M2C_FIELD(arg0, u8 *, 0x74) != 1) {
        goto block_25;
    }
    temp_ret = fn_801CDF60(M2C_FIELD(arg0, s32 *, 0x40));
    if (!temp_ret) {
        goto block_16;
    }
    fn_801E0538( (M2C_UNK)((s32) ((u8 *)&lbl_8021BE28 + 0x88)) , (s32) (u32) (u64) temp_ret);
block_25:
    if ((s8) M2C_FIELD(arg0, u8 *, 0x76) != 0) {
        goto block_33;
    }
    fn_801E5FEC( (void *)(M2C_UNK)(temp_r27) );
    goto block_33;
block_27:
    if (fn_801D979C(M2C_FIELD(arg0, s32 *, 0x40)) != 3) {
        goto block_33;
    }
    fn_801E4E98((void *) arg0);
    if ((s8) M2C_FIELD(arg0, u8 *, 0x76) != 0) {
        goto block_30;
    }
    fn_801E4398(arg0, 0U);
block_30:
    if ((s32) M2C_FIELD(arg0, u8 *, 0x74) != 1) {
        goto block_33;
    }
    temp_ret_2 = fn_801CDF60(M2C_FIELD(arg0, s32 *, 0x40));
    if (temp_ret_2 == 0) {
        goto block_33;
    }
    fn_801E0538( (M2C_UNK)((s32) ((u8 *)&lbl_8021BE28 + 0x88)) , (s32) (u32) (u64) temp_ret_2);
block_33:
    temp_r3_4 = fn_801D979C(temp_r30);
    if (temp_r3_4 == 4) {
        goto block_44;
    }
    if (temp_r3_4 != 6) {
        goto block_35;
    }
block_35:
    M2C_FIELD(arg0, s32 *, 8) = 2;
    fn_801E0940((s32) arg0);
    goto block_44;
block_36:
    temp_r28_2 = M2C_FIELD(arg0, s32 *, 0x40);
    if ((s32) M2C_FIELD(arg0, u8 *, 0x75) != 1) {
        goto block_41;
    }
    if (fn_801A825C(M2C_FIELD(arg0, s32 *, 0x4C)) != 0) {
        goto block_42;
    }
    temp_ret_3 = fn_801D6BC0(temp_r28_2);
    if (temp_ret_3 == 0) {
        goto block_40;
    }
    fn_801E0538( (M2C_UNK)((s32) ((u8 *)&lbl_8021BE28 + 0xB4)) , (s32) (u32) (u64) temp_ret_3);
block_40:
    M2C_FIELD(arg0, u8 *, 0x75) = 0U;
    goto block_42;
block_41:
    fn_801E4218((void *) arg0);
block_42:
    if (fn_801D979C(temp_r28_2) != 6) {
        goto block_44;
    }
    M2C_FIELD(arg0, s32 *, 8) = 3;
block_44:
    temp_r3_5 = M2C_FIELD(arg0, s32 *, 0x44);
    if ((u32) temp_r3_5 == 0U) {
        goto block_47;
    }
    if (fn_801E08F8(temp_r3_5) == 0) {
        goto block_47;
    }
    M2C_FIELD(arg0, s32 *, 8) = 4;
block_47:
    temp_r3_6 = M2C_FIELD(arg0, s32 *, 0x4C);
    if ((u32) temp_r3_6 == 0U) {
        goto block_50;
    }
    if (fn_801E04E8(temp_r3_6) != 1) {
        goto block_50;
    }
    M2C_FIELD(arg0, s32 *, 8) = 4;
block_50:
    fn_801E0934();
    return 0U;
}
