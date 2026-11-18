#include "types.h"

typedef struct S_fn_8_50B0C_0 {
    s32 f_000;
    u8 pad_004[0xC];
    u8 * f_010;
    u8 pad_014[0xE0];
    s32 f_0F4;
    s32 f_0F8;
} S_fn_8_50B0C_0;
typedef struct S_fn_8_50B0C_1 {
    s32 f_000;
    s32 f_004;
    s32 f_008;
} S_fn_8_50B0C_1;
extern s32 fn_801EF7D0();
extern void __ptmf_scall();
extern u8 lbl_8021C890[];
extern u8 lbl_8_bss_4C0[];
extern u8 lbl_8_data_2978[];

s32 fn_8_50B0C(S_fn_8_50B0C_0 * __restrict arg0, S_fn_8_50B0C_1 * __restrict arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    S_fn_8_50B0C_0 *self = arg0;
    s32 temp_r28;
    s32 var_r29;
    u8 *var_r3;
    u8 *temp_r27;
    u8 *temp_r3;
    void *temp_r4;

    temp_r3 = self->f_010;
    var_r3 = (unsigned char *)(fn_801EF850(M2C_FIELD(*temp_r3, u32 (**)(u8 *, s32, u8 *), 0x10)(temp_r3, arg1->f_004, lbl_8_data_2978), 8U, (u32) (lbl_8_data_2978 + 0x19C), (u32) (lbl_8_data_2978 + 0x174)));
    if ((var_r3 != 0) && ((u8) M2C_FIELD(var_r3, u8 *, 0x9B) != 0)) {
        M2C_FIELD(var_r3, s32 *, 0xF4) = (s32) self->f_0F4;
        temp_r27 = lbl_8_data_2978 + 0x48;
        var_r29 = 0;
        M2C_FIELD(var_r3, s32 *, 0xF8) = (s32) self->f_0F8;
        temp_r4 = (void *)(M2C_FIELD(var_r3, s32 *, 0x28) + (M2C_FIELD(var_r3, s32 *, 0xA0) * 8));
        temp_r28 = M2C_FIELD(temp_r4, s32 *, 4);
        M2C_FIELD(var_r3, s32 **, 0xB8) = (s32 *) (*M2C_FIELD(var_r3, s32 **, 0x20) + M2C_FIELD(temp_r4, s32 *, 0));
loop_8:
        if (var_r29 < temp_r28) {
            if ((s8) *lbl_8_bss_4C0 == 0) {
                M2C_FIELD(lbl_8_data_2978, s32 *, 0x48) = (s32) M2C_FIELD(lbl_8_data_2978, s32 *, 0);
                M2C_FIELD(lbl_8_data_2978, s32 *, 0x4C) = (s32) M2C_FIELD(lbl_8_data_2978, s32 *, 4);
                M2C_FIELD(lbl_8_data_2978, s32 *, 0x50) = (s32) M2C_FIELD(lbl_8_data_2978, s32 *, 8);
                M2C_FIELD(temp_r27, s32 *, 0xC) = (s32) M2C_FIELD(lbl_8_data_2978, s32 *, 0xC);
                M2C_FIELD(temp_r27, s32 *, 0x10) = (s32) M2C_FIELD(lbl_8_data_2978, s32 *, 0x10);
                M2C_FIELD(temp_r27, s32 *, 0x14) = (s32) M2C_FIELD(lbl_8_data_2978, s32 *, 0x14);
                M2C_FIELD(temp_r27, s32 *, 0x18) = (s32) M2C_FIELD(lbl_8_data_2978, s32 *, 0x18);
                M2C_FIELD(temp_r27, s32 *, 0x1C) = (s32) M2C_FIELD(lbl_8_data_2978, s32 *, 0x1C);
                M2C_FIELD(temp_r27, s32 *, 0x20) = (s32) M2C_FIELD(lbl_8_data_2978, s32 *, 0x20);
                M2C_FIELD(temp_r27, s32 *, 0x24) = (s32) M2C_FIELD(lbl_8_data_2978, s32 *, 0x24);
                M2C_FIELD(temp_r27, s32 *, 0x28) = (s32) M2C_FIELD(lbl_8_data_2978, s32 *, 0x28);
                M2C_FIELD(temp_r27, s32 *, 0x2C) = (s32) M2C_FIELD(lbl_8_data_2978, s32 *, 0x2C);
                M2C_FIELD(temp_r27, s32 *, 0x30) = (s32) M2C_FIELD(lbl_8_data_2978, s32 *, 0x30);
                M2C_FIELD(temp_r27, s32 *, 0x34) = (s32) M2C_FIELD(lbl_8_data_2978, s32 *, 0x34);
                M2C_FIELD(temp_r27, s32 *, 0x38) = (s32) M2C_FIELD(lbl_8_data_2978, s32 *, 0x38);
                M2C_FIELD(temp_r27, s32 *, 0x3C) = (s32) M2C_FIELD(lbl_8_data_2978, s32 *, 0x3C);
                M2C_FIELD(temp_r27, s32 *, 0x40) = (s32) M2C_FIELD(lbl_8_data_2978, s32 *, 0x40);
                M2C_FIELD(temp_r27, s32 *, 0x44) = (s32) M2C_FIELD(lbl_8_data_2978, s32 *, 0x44);
                M2C_FIELD(temp_r27, s32 *, 0x48) = (s32) M2C_FIELD(lbl_8021C890, s32 *, 0);
                M2C_FIELD(temp_r27, s32 *, 0x4C) = (s32) M2C_FIELD(lbl_8021C890, s32 *, 4);
                M2C_FIELD(temp_r27, s32 *, 0x50) = (s32) M2C_FIELD(lbl_8021C890, s32 *, 8);
                M2C_FIELD(temp_r27, s32 *, 0x54) = (s32) M2C_FIELD(lbl_8021C890, s32 *, 0);
                M2C_FIELD(temp_r27, s32 *, 0x58) = (s32) M2C_FIELD(lbl_8021C890, s32 *, 4);
                M2C_FIELD(temp_r27, s32 *, 0x5C) = (s32) M2C_FIELD(lbl_8021C890, s32 *, 8);
                M2C_FIELD(temp_r27, s32 *, 0x60) = (s32) M2C_FIELD(lbl_8021C890, s32 *, 0);
                M2C_FIELD(temp_r27, s32 *, 0x64) = (s32) M2C_FIELD(lbl_8021C890, s32 *, 4);
                M2C_FIELD(temp_r27, s32 *, 0x68) = (s32) M2C_FIELD(lbl_8021C890, s32 *, 8);
                M2C_FIELD(temp_r27, s32 *, 0x6C) = (s32) M2C_FIELD(lbl_8021C890, s32 *, 0);
                M2C_FIELD(temp_r27, s32 *, 0x70) = (s32) M2C_FIELD(lbl_8021C890, s32 *, 4);
                M2C_FIELD(temp_r27, s32 *, 0x74) = (s32) M2C_FIELD(lbl_8021C890, s32 *, 8);
                *lbl_8_bss_4C0 = 1;
            }
            if (fn_801EF7D0((s32) (lbl_8_data_2978 + 0x48 + (*M2C_FIELD(var_r3, s32 **, 0xB8) * 0xC))) != 0) {
                __ptmf_scall();
            }
            var_r29 += 1;
            goto loop_8;
        }
        var_r3 = (unsigned char *)(M2C_FIELD(var_r3, u32 *, 0x110));
        if (var_r3 != 0) {
            var_r3 = (unsigned char *)(M2C_FIELD(*var_r3, u32 (**)(), 0x10)());
        }
    }
    return (s32) var_r3;
}
