#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_6_bss_0;
__declspec(section ".data") extern M2C_UNK lbl_6_data_0;
__declspec(section ".data") extern f32 lbl_6_rodata_510;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_73C;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_744;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_74C;
extern M2C_UNK lbl_802995E0;
extern M2C_UNK lbl_802A2D0C;

void fn_6_A540(s32 arg0, s32 arg3, f32 farg0) {
    M2C_UNK sp8;
    u32 temp_r30;
    u32 temp_r30_2;
    u32 temp_r30_3;
    u32 temp_r30_4;
    u32 temp_r30_5;
    u32 temp_r30_6;
    u32 temp_r30_7;
    u32 temp_ret;
    u32 temp_ret_10;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 temp_ret_5;
    u32 temp_ret_6;
    u32 temp_ret_7;
    u32 temp_ret_8;
    u32 temp_ret_9;
    u32 var_r28;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r4;
    void *temp_r27;


    if ((s8) M2C_FIELD(&lbl_6_bss_0, u8 *, 0x424) != 0) {
        goto block_2;
    }
    M2C_FIELD(&lbl_6_bss_0, u8 *, 0x424) = 1U;
    M2C_FIELD(&lbl_6_bss_0, M2C_UNK **, 0x420) = &lbl_6_rodata_73C;
block_2:
    temp_r27 = (u8 *)&lbl_6_data_0 + 0x5DC + (arg0 * 0xC);
    fn_800A8E04((s32) &lbl_6_rodata_510, (s32) &lbl_6_data_0, (s32) &lbl_6_bss_0, arg3);
    fn_800A7134((s32) &lbl_6_rodata_510, ((s32)0), ((s32)0), ((s32)0));
    fn_800A70F4((s32) &lbl_6_rodata_510, ((s32)0));
    fn_800A70E4(0);
    fn_801F7320((u32) &sp8, (u32) &lbl_6_rodata_744, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_800A8E6C(0, 0x34);
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 1) {
        goto block_4;
    }
    goto block_5;
block_4:
    fn_800A8D94(0, 0);
    fn_800A8DA8(0x27);
    goto block_6;
block_5:
    fn_800A8D94(-2, 0);
    fn_800A8DA8(0x18);
block_6:
    temp_ret = fn_800A8E98(M2C_FIELD(M2C_FIELD(&lbl_6_bss_0, void **, 0x260), u32 *, 0x4C), (u32) &sp8, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
    fn_800A8278(0x280U, temp_ret, 3U, (*( f32 *)(void *)&(temp_ret)), ((s32)0), ((s32)0));
    fn_800A8DA8(0);
    fn_800A8DF0((s32) &lbl_6_rodata_510, ((s32)0));
    temp_r4 = M2C_FIELD(M2C_FIELD(&lbl_6_bss_0, void **, 0x260), u8 *, 0x50);
    if ((s32) temp_r4 == 0x41) {
        goto block_10;
    }
    if ((s32) temp_r4 >= 0x41) {
        goto block_71;
    }
    if ((s32) temp_r4 >= 0x40) {
        goto block_15;
    }
    goto block_71;
block_10:
    fn_800A8E6C(0x1C, 0x13B);
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 1) {
        goto block_12;
    }
    goto block_13;
block_12:
    fn_800A8D94(0, 0);
    fn_800A8DA8(0x27);
    goto block_14;
block_13:
    fn_800A8D94(-2, 0);
    fn_800A8DA8(0x18);
block_14:
    temp_ret_2 = fn_800A8E98(M2C_FIELD(M2C_FIELD(&lbl_6_bss_0, void **, 0x260), u32 *, 0x4C), (u32) &lbl_6_rodata_74C, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
    fn_800A8774(temp_ret_2, 3U, ((s32)0), ((s32)0), (*( f32 *)(void *)&(temp_ret_2)), ((s32)0));
    fn_800A8DA8(0);
    goto block_76;
block_15:
    temp_r0 = M2C_FIELD(M2C_FIELD(&lbl_6_bss_0, void **, 0x260), u8 *, 0xFF);
    if ((s8) temp_r0 == 2) {
        goto block_53;
    }
    if ((s8) temp_r0 >= 2) {
        goto block_20;
    }
    if ((s8) (temp_r0 == 0)) {
        goto block_23;
    }
    if ((s8) temp_r0 >= 0) {
        goto block_29;
    }
    goto block_76;
block_20:
    if ((s8) temp_r0 == 4) {
        goto block_65;
    }
    if ((s8) temp_r0 >= 4) {
        goto block_76;
    }
    goto block_59;
block_23:
    if (temp_r4 != 0x40) {
        goto block_76;
    }
    temp_r30 = *((u8 *)&lbl_6_data_0 + 0x65C + ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 8) * 4));
    fn_800A8E6C(0x1C, 0x13B);
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 1) {
        goto block_26;
    }
    goto block_27;
block_26:
    fn_800A8D94(0, 0);
    fn_800A8DA8(0x27);
    goto block_28;
block_27:
    fn_800A8D94(-2, 0);
    fn_800A8DA8(0x18);
block_28:
    temp_ret_3 = fn_800A8E98(M2C_FIELD(M2C_FIELD(&lbl_6_bss_0, void **, 0x260), u32 *, 0x4C), temp_r30, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
    fn_800A8774(temp_ret_3, 3U, ((s32)0), ((s32)0), (*( f32 *)(void *)&(temp_ret_3)), ((s32)0));
    fn_800A8DA8(0);
    goto block_76;
block_29:
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 8) == 1) {
        goto block_41;
    }
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 8) >= 1) {
        goto block_33;
    }
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 8) >= 0) {
        goto block_35;
    }
    goto block_76;
block_33:
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 8) >= 3) {
        goto block_76;
    }
    goto block_47;
block_35:
    if (temp_r4 != 0x40) {
        goto block_76;
    }
    temp_r30_2 = *((u8 *)&lbl_6_data_0 + 0x668 + ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0xD) * 4));
    fn_800A8E6C(0x1C, 0x13B);
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 1) {
        goto block_38;
    }
    goto block_39;
block_38:
    fn_800A8D94(0, 0);
    fn_800A8DA8(0x27);
    goto block_40;
block_39:
    fn_800A8D94(-2, 0);
    fn_800A8DA8(0x18);
block_40:
    temp_ret_4 = fn_800A8E98(M2C_FIELD(M2C_FIELD(&lbl_6_bss_0, void **, 0x260), u32 *, 0x4C), temp_r30_2, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
    fn_800A8774(temp_ret_4, 3U, ((s32)0), ((s32)0), (*( f32 *)(void *)&(temp_ret_4)), ((s32)0));
    fn_800A8DA8(0);
    goto block_76;
block_41:
    if (temp_r4 != 0x40) {
        goto block_76;
    }
    temp_r30_3 = *((u8 *)&lbl_6_data_0 + 0x67C + ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0xE) * 4));
    fn_800A8E6C(0x1C, 0x13B);
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 1) {
        goto block_44;
    }
    goto block_45;
block_44:
    fn_800A8D94(0, 0);
    fn_800A8DA8(0x27);
    goto block_46;
block_45:
    fn_800A8D94(-2, 0);
    fn_800A8DA8(0x18);
block_46:
    temp_ret_5 = fn_800A8E98(M2C_FIELD(M2C_FIELD(&lbl_6_bss_0, void **, 0x260), u32 *, 0x4C), temp_r30_3, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
    fn_800A8774(temp_ret_5, 3U, ((s32)0), ((s32)0), (*( f32 *)(void *)&(temp_ret_5)), ((s32)0));
    fn_800A8DA8(0);
    goto block_76;
block_47:
    if (temp_r4 != 0x40) {
        goto block_76;
    }
    fn_801F7320((u32) &sp8, (u32) M2C_FIELD(&lbl_6_bss_0, M2C_UNK **, 0x420), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_800A8E6C(0x1C, 0x13B);
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 1) {
        goto block_50;
    }
    goto block_51;
block_50:
    fn_800A8D94(0, 0);
    fn_800A8DA8(0x27);
    goto block_52;
block_51:
    fn_800A8D94(-2, 0);
    fn_800A8DA8(0x18);
block_52:
    temp_ret_6 = fn_800A8E98(M2C_FIELD(M2C_FIELD(&lbl_6_bss_0, void **, 0x260), u32 *, 0x4C), (u32) &sp8, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
    fn_800A8774(temp_ret_6, 3U, ((s32)0), ((s32)0), (*( f32 *)(void *)&(temp_ret_6)), ((s32)0));
    fn_800A8DA8(0);
    goto block_76;
block_53:
    if (temp_r4 != 0x40) {
        goto block_76;
    }
    temp_r30_4 = *((u8 *)&lbl_6_data_0 + 0x698 + ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0xA) * 4));
    fn_800A8E6C(0x1C, 0x13B);
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 1) {
        goto block_56;
    }
    goto block_57;
block_56:
    fn_800A8D94(0, 0);
    fn_800A8DA8(0x27);
    goto block_58;
block_57:
    fn_800A8D94(-2, 0);
    fn_800A8DA8(0x18);
block_58:
    temp_ret_7 = fn_800A8E98(M2C_FIELD(M2C_FIELD(&lbl_6_bss_0, void **, 0x260), u32 *, 0x4C), temp_r30_4, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
    fn_800A8774(temp_ret_7, 3U, ((s32)0), ((s32)0), (*( f32 *)(void *)&(temp_ret_7)), ((s32)0));
    fn_800A8DA8(0);
    goto block_76;
block_59:
    if (temp_r4 != 0x40) {
        goto block_76;
    }
    temp_r30_5 = *((u8 *)&lbl_6_data_0 + 0x690 + ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0xB) * 4));
    fn_800A8E6C(0x1C, 0x13B);
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 1) {
        goto block_62;
    }
    goto block_63;
block_62:
    fn_800A8D94(0, 0);
    fn_800A8DA8(0x27);
    goto block_64;
block_63:
    fn_800A8D94(-2, 0);
    fn_800A8DA8(0x18);
block_64:
    temp_ret_8 = fn_800A8E98(M2C_FIELD(M2C_FIELD(&lbl_6_bss_0, void **, 0x260), u32 *, 0x4C), temp_r30_5, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
    fn_800A8774(temp_ret_8, 3U, ((s32)0), ((s32)0), (*( f32 *)(void *)&(temp_ret_8)), ((s32)0));
    fn_800A8DA8(0);
    goto block_76;
block_65:
    if (temp_r4 != 0x40) {
        goto block_76;
    }
    temp_r30_6 = *((u8 *)&lbl_6_data_0 + 0x688 + ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0xC) * 4));
    fn_800A8E6C(0x1C, 0x13B);
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 1) {
        goto block_68;
    }
    goto block_69;
block_68:
    fn_800A8D94(0, 0);
    fn_800A8DA8(0x27);
    goto block_70;
block_69:
    fn_800A8D94(-2, 0);
    fn_800A8DA8(0x18);
block_70:
    temp_ret_9 = fn_800A8E98(M2C_FIELD(M2C_FIELD(&lbl_6_bss_0, void **, 0x260), u32 *, 0x4C), temp_r30_6, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
    fn_800A8774(temp_ret_9, 3U, ((s32)0), ((s32)0), (*( f32 *)(void *)&(temp_ret_9)), ((s32)0));
    fn_800A8DA8(0);
    goto block_76;
block_71:
    temp_r30_7 = M2C_FIELD(temp_r27, u32 *, 8);
    fn_800A8E6C(0x1C, 0x13B);
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 1) {
        goto block_73;
    }
    goto block_74;
block_73:
    fn_800A8D94(0, 0);
    fn_800A8DA8(0x29);
    goto block_75;
block_74:
    fn_800A8D94(-2, 0);
    fn_800A8DA8(0x1A);
block_75:
    /* add `extern f32 fn_800A8E98(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret_10 = fn_800A8E98(M2C_FIELD(M2C_FIELD(&lbl_6_bss_0, void **, 0x260), u32 *, 0x4C), temp_r30_7, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
    fn_800A8774(temp_ret_10, 3U, ((s32)0), ((s32)0), (*( f32 *)(void *)&(temp_ret_10)), ((s32)0));
    fn_800A8DA8(0);
block_76:
    temp_r0_2 = M2C_FIELD(temp_r27, u8 *, 0);
    if ((s32) temp_r0_2 == 1) {
        goto block_83;
    }
    if ((s32) temp_r0_2 >= 1) {
        goto block_80;
    }
    if ((s32) temp_r0_2 >= 0) {
        goto block_82;
    }
    goto block_85;
block_80:
    if ((s32) temp_r0_2 >= 3) {
        goto block_85;
    }
    goto block_84;
block_82:
    var_r28 = 0x10020076;
    goto block_85;
block_83:
    var_r28 = 0x10020057;
    goto block_85;
block_84:
    var_r28 = 0x10020056;
block_85:
    fn_800A1160(var_r28, 0x8CU, 0xF3U, ((s32)0), ((s32)0), farg0, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    return;
}
