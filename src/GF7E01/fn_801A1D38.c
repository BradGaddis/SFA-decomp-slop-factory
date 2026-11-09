#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802971A8;
__declspec(section ".data") extern s32 lbl_8034FC08[];
__declspec(section ".data") extern M2C_UNK lbl_8034FC18;

u32 fn_801A1D38(u32 arg0, u32 arg1) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r29;
    s32 temp_r29_2;
    s32 var_r3;
    s32 var_r3_2;
    s32 var_r5;
    s32 var_r6;
    s32 i;
    u8 *var_r31;
    u8 *var_r31_2;
    void *temp_r5;
    void *temp_r5_2;
    void *temp_r5_3;
    void *temp_r5_4;
    s32 *lbl_802971A8p;
    s32 *lbl_8034FC08p;

    lbl_802971A8p = (s32 *)&lbl_802971A8;
    lbl_8034FC08p = (s32 *)&lbl_8034FC08;
    if ((s32) arg1 < 0x100) {
        u8 *slot_base = (u8 *)&lbl_8034FC18;
        var_r6 = 0;
        var_r31_2 = (u8 *) var_r6;
        var_r3 = *lbl_8034FC08p * 0x60;
        for (i = 0; i < (s32) M2C_FIELD(lbl_802971A8p, s32 *, 0); i++) {
            var_r31_2 = slot_base + var_r3;
            if ((s8) *var_r31_2 == 0) {
                break;
            }
            var_r3 += 0x60;
            var_r6 += 1;
        }
        if (var_r6 == (s32) M2C_FIELD(lbl_802971A8p, s32 *, 0)) {
            var_r31_2 = NULL;
        } else {
            fn_8019DBD0();
            M2C_FIELD(var_r31_2, s8 *, 1) = 1;
            M2C_FIELD(var_r31_2, s8 *, 2) = 0;
            M2C_FIELD(var_r31_2, u32 *, 4) = arg0;
            M2C_FIELD(var_r31_2, s32 *, 8) = 0;
            M2C_FIELD(var_r31_2, s32 *, 0xC) = 0;
            M2C_FIELD(var_r31_2, s32 *, 0x10) = 0;
            M2C_FIELD(var_r31_2, s32 *, 0x14) = 0;
            M2C_FIELD(var_r31_2, s32 *, 0x2C) = 0x200;
            M2C_FIELD(var_r31_2, s32 *, 0x58) = 0;
            M2C_FIELD(var_r31_2, s32 *, 0x5C) = 0xFFFFF;
            M2C_FIELD(var_r31_2, s32 *, 0x30) = (s32) M2C_FIELD(var_r31_2, s32 *, 0x14);
            if ((u32) M2C_FIELD(var_r31_2, u32 *, 4) != 0) {
                temp_r5 = (void *) (M2C_FIELD(arg0, M2C_UNK *, 0));
                temp_r29 = M2C_FIELD(temp_r5, s32 (**)(u32, M2C_UNK, void *), 0x24)(arg0, 1, temp_r5);
                temp_r5_2 = (void *) (M2C_FIELD(arg0, M2C_UNK *, 0));
                M2C_FIELD(var_r31_2, s32 *, 0x40) = (s32) (M2C_FIELD(temp_r5_2, s32 (**)(u32, M2C_UNK, void *), 0x24)(arg0, 0, temp_r5_2) + temp_r29);
                temp_r0 = *(volatile s32 *)((u8 *)var_r31_2 + 0x40);
                M2C_FIELD(var_r31_2, s32 *, 0x18) = temp_r0;
                M2C_FIELD(var_r31_2, s32 *, 0x1C) = temp_r0;
            }
            M2C_FIELD(var_r31_2, s8 *, 0x44) = 0;
            M2C_FIELD(var_r31_2, u8 *, 0) = 1;
            fn_8019DBB0();
            M2C_FIELD(var_r31_2, s8 *, 0x4A) = 1;
        }
        return (u32) var_r31_2;
    }
    {
    u8 *slot_base = (u8 *)&lbl_8034FC18;
    var_r5 = 0;
    var_r31 = (u8 *) var_r5;
    var_r3_2 = M2C_FIELD(lbl_802971A8p, s32 *, 4) * 0x60;
    for (i = 0; i < (s32) M2C_FIELD(lbl_802971A8p, s32 *, 8); i++) {
        var_r31 = slot_base + var_r3_2;
        if ((s8) *var_r31 == 0) {
            break;
        }
        var_r3_2 += 0x60;
        var_r5 += 1;
    }
    if (var_r5 == (s32) M2C_FIELD(lbl_802971A8p, s32 *, 8)) {
        var_r31 = NULL;
    } else {
        fn_8019DBD0();
        M2C_FIELD(var_r31, s8 *, 1) = 1;
        M2C_FIELD(var_r31, s8 *, 2) = 0;
        M2C_FIELD(var_r31, u32 *, 4) = arg0;
        M2C_FIELD(var_r31, s32 *, 8) = 0;
        M2C_FIELD(var_r31, s32 *, 0xC) = 0;
        M2C_FIELD(var_r31, s32 *, 0x10) = 0;
        M2C_FIELD(var_r31, s32 *, 0x14) = 0;
        M2C_FIELD(var_r31, s32 *, 0x2C) = 0x200;
        M2C_FIELD(var_r31, s32 *, 0x58) = 0;
        M2C_FIELD(var_r31, s32 *, 0x5C) = 0xFFFFF;
        M2C_FIELD(var_r31, s32 *, 0x30) = (s32) M2C_FIELD(var_r31, s32 *, 0x14);
        if ((u32) M2C_FIELD(var_r31, u32 *, 4) != 0) {
            temp_r5_3 = (void *) (M2C_FIELD(arg0, M2C_UNK *, 0));
            temp_r29_2 = M2C_FIELD(temp_r5_3, s32 (**)(u32, M2C_UNK, void *), 0x24)(arg0, 1, temp_r5_3);
            temp_r5_4 = (void *) (M2C_FIELD(arg0, M2C_UNK *, 0));
            M2C_FIELD(var_r31, s32 *, 0x40) = (s32) (M2C_FIELD(temp_r5_4, s32 (**)(u32, M2C_UNK, void *), 0x24)(arg0, 0, temp_r5_4) + temp_r29_2);
            temp_r0_2 = *(volatile s32 *)((u8 *)var_r31 + 0x40);
            M2C_FIELD(var_r31, s32 *, 0x18) = temp_r0_2;
            M2C_FIELD(var_r31, s32 *, 0x1C) = temp_r0_2;
        }
        M2C_FIELD(var_r31, s8 *, 0x44) = 0;
        M2C_FIELD(var_r31, u8 *, 0) = 1;
        fn_8019DBB0();
        M2C_FIELD(var_r31, s8 *, 0x4A) = 0;
    }
    return (u32) var_r31;
    }
}
