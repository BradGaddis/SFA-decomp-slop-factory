#include "types.h"

extern M2C_UNK fn_801E5D98();                           /* extern */
extern M2C_UNK fn_801E61A4();                           /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8021B998;

void fn_801E4620(u32 arg0, u32 arg1) {
    s32 sp8;
    s32 temp_ret_3;
    s8 temp_r28;
    u32 temp_r29;
    u32 temp_r29_2;
    u32 temp_r3;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_4;
    void *var_r4;

    temp_ret = fn_801E5250((s32) arg0);
    if (temp_ret == 0) {
        fn_801E0538((s32) ((u8 *)&lbl_8021B998 + 0x190), (s32) (u32) (u64) temp_ret);
        return;
    }
    temp_r29 = M2C_FIELD(arg0, u32 *, 0x40);
    if (temp_r29 != 0) {
        fn_801E5338((s32) arg0);
        M2C_FIELD(arg0, s32 *, 8) = 0;
        if (fn_801D7034(temp_r29) != 0) {
            fn_801E0538((s32) ((u8 *)&lbl_8021B998 + 0x170), (s32) (u32) (u64) fn_801E3E14(-0x134));
        }
        fn_801E6118(arg0 + 0x294);
        M2C_FIELD(arg0, s32 *, 0x2B4) = 0;
        temp_r3 = M2C_FIELD(arg0, u32 *, 0x44);
        if (temp_r3 != 0U) {
            fn_801E07D8((s32) temp_r3);
        }
        fn_801A834C(M2C_FIELD(arg0, void **, 0x4C));
    }
    M2C_FIELD(arg0, u32 *, 0x1D0) = arg1;
    M2C_FIELD(arg0, s32 *, 0x1E4) = 2;
    M2C_FIELD(arg0, s32 *, 0x1E8) = 0;
    M2C_FIELD(arg0, s32 *, 0x1EC) = 0;
    M2C_FIELD(arg0, s32 *, 0x1F0) = 0;
    fn_801E420C();
    if ((u32) M2C_FIELD(arg0, u32 *, 0x40) != 0) {
        temp_ret_2 = fn_801E26F4(arg0);
        if (temp_ret_2 != 0) {
            fn_801E0538((s32) ((u8 *)&lbl_8021B998 + 0x1BC), (s32) (u32) (u64) temp_ret_2);
        } else {
            fn_801E5D98(arg0);
            fn_801E0C4C((void *) arg0);
            temp_ret_3 = fn_801E0CA0((void *) arg0);
            if (temp_ret_3) {
                fn_801E0538((s32) ((u8 *)&lbl_8021B998 + 0x1E8), (s32) (u32) (u64) temp_ret_3);
            } else {
                fn_801E0C84((void *) arg0);
                fn_801DFB98((void *) arg0);
                goto block_14;
            }
        }
    } else {
block_14:
        M2C_FIELD(arg0, s32 *, 0x80) = 0;
        M2C_FIELD(arg0, s32 *, 0x84) = 0;
        if (fn_801D6684((s32) M2C_FIELD(arg0, u32 *, 0x40)) != 0) {
            fn_801E0538((s32) ((u8 *)&lbl_8021B998 + 0x214), (s32) (u32) (u64) fn_801E3E14(-0x137));
        }
        temp_r28 = (s8) M2C_FIELD(arg0, u8 *, 0x76);
        temp_ret_4 = fn_801E5250((s32) arg0);
        if (temp_ret_4 == 0) {
            fn_801E0538((s32) ((u8 *)&lbl_8021B998 + 0xF4), (s32) (u32) (u64) temp_ret_4);
        } else {
            temp_r29_2 = M2C_FIELD(arg0, u32 *, 0x40);
            if ((s8) M2C_FIELD(arg0, u8 *, 0x76) == 0) {
                if (temp_r28 != 0) {
                    goto block_20;
                }
            } else {
block_20:
                if (fn_801E3ED8() == 1) {
                    if ((s32) M2C_FIELD(arg0, s32 *, 0xC) == 1) {
                        if (fn_801D947C((void *) temp_r29_2, 6, &sp8) == 0) {
                            if (sp8 == 1) {
                                fn_801E5338((s32) arg0);
                            }
                        } else {
                            fn_801E5338((s32) arg0);
                        }
                    }
                }
                if (fn_801D6858(temp_r29_2, (u32) temp_r28) != 0) {
                    fn_801E3E14(-0x136);
                    var_r4 = (u8 *)&lbl_8021B998 + 0x144;
                    if (temp_r28 == 1) {
                        var_r4 = (u8 *)&lbl_8021B998 + 0x140;
                    }
                    fn_801E0538((s32) ((u8 *)&lbl_8021B998 + 0x11C), (s32) var_r4);
                }
                fn_801E5FEC(arg0 + 0x294);
                M2C_FIELD(arg0, u8 *, 0x76) = (u8) temp_r28;
            }
        }
        fn_801E5FEC(arg0 + 0x294);
        fn_801E61A4(arg0 + 0x294);
        M2C_FIELD(arg0, s32 *, 0x88) = 0;
        M2C_FIELD(arg0, s8 *, 0x75) = 0;
        M2C_FIELD(arg0, s32 *, 8) = 1;
    }
    fn_801E3908((void *) arg0);
}
