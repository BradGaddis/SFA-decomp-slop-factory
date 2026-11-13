#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800A0DB8(M2C_UNK);
extern "C" M2C_UNK fn_801F6038(M2C_UNK, M2C_UNK);

typedef struct {
    u8 pad_00[0x104];
    u32 f104;
    u32 f108;
    u32 f10C;
    u32 f110;
    u32 f114;
    u32 f118;
    u32 f11C;
    u32 f120;
    f32 f124;
} CObj;

extern "C" M2C_UNK fn_6_B794(M2C_UNK);                              /* extern */
extern "C" u64 fn_6_BBDC(M2C_UNK, M2C_UNK, void *, f32);                 /* extern */
__declspec(section ".data") extern f32 lbl_6_rodata_510;
__declspec(section ".data") extern f32 lbl_6_rodata_514;
__declspec(section ".data") extern f64 lbl_6_rodata_570;
__declspec(section ".data") extern f32 lbl_6_rodata_738;
extern "C" M2C_UNK lbl_8021D06C;
extern "C" M2C_UNK lbl_802995E0;

extern "C" s32 fn_6_B188(void * __restrict arg0, s32 arg1) {
    void *self = arg0;
    s32 temp_r0;
    s32 temp_r0_10;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r29;
    s32 temp_r31;
    s32 temp_r3;
    s32 temp_r3_6;
    s32 temp_r4;
    s32 var_r0;
    s32 var_r0_10;
    s32 var_r0_11;
    s32 var_r0_12;
    s32 var_r0_13;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r0_4;
    s32 var_r0_5;
    s32 var_r0_6;
    s32 var_r0_7;
    s32 var_r0_8;
    s32 var_r0_9;
    s32 var_r27;
    s32 var_r28_2;
    s32 var_r29;
    s32 var_r29_2;
    s32 var_r29_3;
    s32 var_r30;
    s32 var_r4_2;
    s8 var_r25;
    s8 var_r28;
    s8 var_r30_2;
    u8 var_r30_3;
    u32 temp_r0_11;
    u32 temp_r0_12;
    u32 temp_r0_4;
    u32 temp_r0_5;
    u32 temp_r0_6;
    u32 temp_r0_7;
    u32 temp_r0_8;
    u32 temp_r0_9;
    u32 temp_r3_10;
    u32 temp_r3_11;
    u32 temp_r3_12;
    u32 temp_r3_13;
    u32 temp_r3_14;
    u32 temp_r3_15;
    u32 temp_r3_16;
    u32 temp_r3_17;
    u32 temp_r3_18;
    u32 temp_r3_19;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r3_5;
    u32 temp_r3_7;
    u32 temp_r3_8;
    u32 temp_r3_9;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 temp_ret_5;
    u32 temp_ret_6;
    u32 var_r4;
    u32 var_r4_3;
    u32 var_r4_4;

    temp_r0 = ((CObj *)(self))->f104;
    if (!(temp_r0 == 0)) {
        return 0;
    }
        goto block_13;
        }
        if (((CObj *)(self))->f124 == lbl_6_rodata_514) {
        goto block_8;
        }
        if (temp_r0 <= 0) {
        goto block_4;
        }
        var_r0 = 1;
        goto block_5;
        block_4:
        var_r0 = temp_r0 >> 0x1F;
        block_5:
        temp_r3 = ((CObj *)(self))->f110;
        if (temp_r3 == var_r0) {
        goto block_7;
        }
        ((CObj *)(self))->f110 = (s32) -temp_r3;
        block_7:
        ((CObj *)(self))->f11C = (s32) ((((CObj *)(self))->f114 + (((CObj *)(self))->f11C + (((CObj *)(self))->f110 * 0xC2))) - ((CObj *)(self))->f118);
        ((CObj *)(self))->f114 = (s32) ((CObj *)(self))->f118;
        ((CObj *)(self))->f108 = (s32) (((CObj *)(self))->f108 - ((CObj *)(self))->f104);
        goto block_12;
        block_8:
        ((CObj *)(self))->f120 = 0x1E;
        ((CObj *)(self))->f108 = (s32) -((CObj *)(self))->f104;
        ((CObj *)(self))->f10C = fn_801F6038( (M2C_UNK)(((CObj *)(self))->f104) , arg1);
        temp_r0_2 = ((CObj *)(self))->f104;
        if (temp_r0_2 <= 0) {
        goto block_10;
        }
        var_r0_2 = 1;
        goto block_11;
        block_10:
        var_r0_2 = temp_r0_2 >> 0x1F;
        block_11:
        ((CObj *)(self))->f110 = var_r0_2;
        ((CObj *)(self))->f114 = 0;
        ((CObj *)(self))->f11C = (s32) (((CObj *)(self))->f110 * 0xC2);
        block_12:
        ((CObj *)(self))->f124 = (f32) lbl_6_rodata_514;
        ((CObj *)(self))->f104 = 0;
        goto block_15;
        block_13:
        if ((s32) ((CObj *)(self))->f10C != 0) {
        goto block_15;
block_15:
    temp_r0_3 = ((CObj *)(self))->f10C * ((CObj *)(self))->f120;
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (((CObj *)(self))->f124 != (f32) temp_r0_3) {
        goto block_29;
    }
    ((CObj *)(self))->f124 = (f32) temp_r0_3;
    temp_r29 = ((CObj *)(self))->f108;
    var_r28 = (s8) M2C_FIELD(&lbl_802995E0, u8 *, 5);
    if (temp_r29 != 0) {
        goto block_18;
    }
    goto block_28;
block_18:
    var_r30 = 0;
    if (temp_r29 <= 0) {
        goto block_20;
    }
    var_r0_3 = 1;
    goto block_21;
block_20:
    var_r0_3 = temp_r29 >> 0x1F;
block_21:
    var_r4 = var_r28 + var_r0_3 + 0x10;
    temp_r3_2 = var_r4 >> 0x1FU;
    temp_r0_4 = (var_r4 << 0x1C) - temp_r3_2;
    var_r28 = ((temp_r0_4 << 4) | (temp_r0_4 >> 0x1CU)) + temp_r3_2;
    goto loop_26;
block_22:
    if (temp_r29 <= 0) {
        goto block_24;
    }
    var_r0_4 = 1;
    goto block_25;
block_24:
    var_r0_4 = temp_r29 >> 0x1F;
block_25:
    temp_r3_3 = var_r28 + var_r0_4 + 0x10;
    temp_r3_4 = temp_r3_3 >> 0x1FU;
    temp_r0_5 = (temp_r3_3 << 0x1C) - temp_r3_4;
    var_r28 = ((temp_r0_5 << 4) | (temp_r0_5 >> 0x1CU)) + temp_r3_4;
loop_26:
    if ((u8) M2C_FIELD((&lbl_8021D06C + (var_r28 * 7)), u8 *, 6) == 0) {
        goto block_22;
    }
    temp_ret = fn_801F6038( (M2C_UNK)((void *)(M2C_UNK)(temp_r29)) , (s32) var_r4);
    temp_r3_5 = temp_ret;
    var_r4 = (u32) (u64) temp_ret;
    var_r30 += 1;
    if (var_r30 < (s32) temp_r3_5) {
        goto block_22;
    }
block_28:
    M2C_FIELD(&lbl_802995E0, u8 *, 5) = (u8) var_r28;
    M2C_FIELD(&lbl_802995E0, s8 *, 4) = var_r28;
    ((CObj *)(self))->f10C = 0U;
    ((CObj *)(self))->f108 = 0;
    ((CObj *)(self))->f124 = (f32) lbl_6_rodata_514;
    return 0;
block_29:
    fn_800A0DB8((s32) &lbl_6_rodata_570);
    temp_r4 = ((CObj *)(self))->f11C;
    var_r4_2 = temp_r4 ^ 0x80000000;
    var_r28_2 = 0;
    ((CObj *)(self))->f118 = (s32) (((f32) temp_r4 * M2C_ERROR(/* Read from unset register $f1 */)) + (f32) ((CObj *)(self))->f114);
    var_r27 = ((CObj *)(self))->f118;
    goto loop_37;
block_30:
    temp_r3_6 = ((CObj *)(self))->f118;
    if (temp_r3_6 <= 0) {
        goto block_32;
    }
    var_r0_5 = 1;
    goto block_33;
block_32:
    var_r0_5 = temp_r3_6 >> 0x1F;
block_33:
    var_r28_2 -= var_r0_5;
    if (temp_r3_6 <= 0) {
        goto block_35;
    }
    var_r0_6 = 1;
    goto block_36;
block_35:
    var_r0_6 = temp_r3_6 >> 0x1F;
block_36:
    var_r27 -= var_r0_6 * 0xC2;
loop_37:
  temp_r3_7 = temp_ret_2;
     temp_ret_2 = fn_801F6038( (M2C_UNK)((void *)(M2C_UNK)(var_r27)) , var_r4_2);
    var_r4_2 = (s32) (u32) (u64) temp_ret_2;
    if ((s32) temp_r3_7 >= 0xC2) {
        goto block_30;
    }
    var_r25 = (s8) M2C_FIELD(&lbl_802995E0, u8 *, 5);
    if (var_r28_2 != 0) {
        goto block_40;
    }
    goto block_50;
block_40:
    var_r29 = 0;
    if (var_r28_2 <= 0) {
        goto block_42;
    }
    var_r0_7 = 1;
    goto block_43;
block_42:
    var_r0_7 = var_r28_2 >> 0x1F;
block_43:
    var_r4_3 = var_r25 + var_r0_7 + 0x10;
    temp_r3_8 = var_r4_3 >> 0x1FU;
    temp_r0_6 = (var_r4_3 << 0x1C) - temp_r3_8;
    var_r25 = ((temp_r0_6 << 4) | (temp_r0_6 >> 0x1CU)) + temp_r3_8;
    goto loop_48;
block_44:
    if (var_r28_2 <= 0) {
        goto block_46;
    }
    var_r0_8 = 1;
    goto block_47;
block_46:
    var_r0_8 = var_r28_2 >> 0x1F;
block_47:
    temp_r3_9 = var_r25 + var_r0_8 + 0x10;
    temp_r3_10 = temp_r3_9 >> 0x1FU;
    temp_r0_7 = (temp_r3_9 << 0x1C) - temp_r3_10;
    var_r25 = ((temp_r0_7 << 4) | (temp_r0_7 >> 0x1CU)) + temp_r3_10;
loop_48:
    if ((u8) M2C_FIELD((&lbl_8021D06C + (var_r25 * 7)), u8 *, 6) == 0) {
        goto block_44;
    }
    temp_ret_3 = fn_801F6038( (M2C_UNK)((void *)(M2C_UNK)(var_r28_2)) , (s32) var_r4_3);
    temp_r3_11 = temp_ret_3;
    var_r4_3 = (u32) (u64) temp_ret_3;
    var_r29 += 1;
    if (var_r29 < (s32) temp_r3_11) {
        goto block_44;
    }
block_50:
    temp_ret_4 = fn_801F6038( (M2C_UNK)((void *)(M2C_UNK)(var_r27)) , (s32) (u32) fn_6_BBDC(var_r25, var_r27, &lbl_6_rodata_510, (f32)(lbl_6_rodata_510) ));
    var_r4_4 = (u32) (u64) temp_ret_4;
    if (temp_ret_4 > 0x61) {
        goto block_64;
    }
    var_r30_2 = (s8) M2C_FIELD(&lbl_802995E0, u8 *, 5);
    if (var_r28_2 != 0) {
        goto block_53;
    }
    goto block_63;
block_53:
    var_r29_2 = 0;
    if (var_r28_2 <= 0) {
        goto block_55;
    }
    var_r0_9 = 1;
    goto block_56;
block_55:
    var_r0_9 = var_r28_2 >> 0x1F;
block_56:
    var_r4_4 = var_r30_2 + var_r0_9 + 0x10;
    temp_r3_12 = var_r4_4 >> 0x1FU;
    temp_r0_8 = (var_r4_4 << 0x1C) - temp_r3_12;
    var_r30_2 = ((temp_r0_8 << 4) | (temp_r0_8 >> 0x1CU)) + temp_r3_12;
    goto loop_61;
block_57:
    if (var_r28_2 <= 0) {
        goto block_59;
    }
    var_r0_10 = 1;
    goto block_60;
block_59:
    var_r0_10 = var_r28_2 >> 0x1F;
block_60:
    temp_r3_13 = var_r30_2 + var_r0_10 + 0x10;
    temp_r3_14 = temp_r3_13 >> 0x1FU;
    temp_r0_9 = (temp_r3_13 << 0x1C) - temp_r3_14;
    var_r30_2 = ((temp_r0_9 << 4) | (temp_r0_9 >> 0x1CU)) + temp_r3_14;
loop_61:
    if ((u8) M2C_FIELD((&lbl_8021D06C + (var_r30_2 * 7)), u8 *, 6) == 0) {
        goto block_57;
    }
    temp_ret_5 = fn_801F6038( (M2C_UNK)((void *)(M2C_UNK)(var_r28_2)) , (s32) var_r4_4);
    temp_r3_15 = temp_ret_5;
    var_r4_4 = (u32) (u64) temp_ret_5;
    var_r29_2 += 1;
    if (var_r29_2 < (s32) temp_r3_15) {
        goto block_57;
    }
block_63:
    fn_801F6038( (M2C_UNK)((void *)(M2C_UNK)(var_r27)) , (s32) var_r4_4);
    fn_800A0DB8((s32) &lbl_6_rodata_738);
    fn_6_B794(var_r30_2);
    goto block_80;
block_64:
    temp_r0_10 = ((CObj *)(self))->f118;
    if (temp_r0_10 <= 0) {
        goto block_66;
    }
    var_r0_11 = 1;
    goto block_67;
block_66:
    var_r0_11 = temp_r0_10 >> 0x1F;
block_67:
    temp_r31 = var_r28_2 - var_r0_11;
    var_r30_3 = (s8) M2C_FIELD(&lbl_802995E0, u8 *, 5);
    if (temp_r31 != 0) {
        goto block_69;
    }
    goto block_79;
block_69:
    var_r29_3 = 0;
    if (temp_r31 <= 0) {
        goto block_71;
    }
    var_r0_12 = 1;
    goto block_72;
block_71:
    var_r0_12 = temp_r31 >> 0x1F;
block_72:
    var_r4_4 = var_r30_3 + var_r0_12 + 0x10;
    temp_r3_16 = var_r4_4 >> 0x1FU;
    temp_r0_11 = (var_r4_4 << 0x1C) - temp_r3_16;
    var_r30_3 = ((temp_r0_11 << 4) | (temp_r0_11 >> 0x1CU)) + temp_r3_16;
    goto loop_77;
block_73:
    if (temp_r31 <= 0) {
        goto block_75;
    }
    var_r0_13 = 1;
    goto block_76;
block_75:
    var_r0_13 = temp_r31 >> 0x1F;
block_76:
    temp_r3_17 = var_r30_3 + var_r0_13 + 0x10;
    temp_r3_18 = temp_r3_17 >> 0x1FU;
    temp_r0_12 = (temp_r3_17 << 0x1C) - temp_r3_18;
    var_r30_3 = ((temp_r0_12 << 4) | (temp_r0_12 >> 0x1CU)) + temp_r3_18;
loop_77:
    if ((u8) M2C_FIELD((&lbl_8021D06C + (var_r30_3 * 7)), u8 *, 6) == 0) {
        goto block_73;
    }
    temp_ret_6 = fn_801F6038( (M2C_UNK)((void *)(M2C_UNK)(temp_r31)) , (s32) var_r4_4);
    temp_r3_19 = temp_ret_6;
    var_r4_4 = (u32) (u64) temp_ret_6;
    var_r29_3 += 1;
    if (var_r29_3 < (s32) temp_r3_19) {
        goto block_73;
    }
block_79:
    fn_801F6038( (M2C_UNK)((void *)(M2C_UNK)(var_r27)) , (s32) var_r4_4);
    fn_800A0DB8((s32) &lbl_6_rodata_738);
    fn_6_B794(var_r30_3);
block_80:
    return 1;
}
