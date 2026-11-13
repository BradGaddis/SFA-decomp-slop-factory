#include "types.h"

typedef struct S_fn_8_51F58_0 {
    u8 * f_000;
    u8 pad_004[0x1C];
    u8 * f_020;
    u8 pad_024[0x4];
    u8 * f_028;
    u8 pad_02C[0x6F];
    u8 f_09B;
    u8 pad_09C[0x4];
    u8 * f_0A0;
    u8 pad_0A4[0x14];
    u8 * f_0B8;
    u8 pad_0BC[0x38];
    s32 f_0F4;
    s32 f_0F8;
    u8 pad_0FC[0x14];
    u8 * f_110;
} S_fn_8_51F58_0;
typedef struct S_fn_8_51F58_1 {
    u8 * f_000;
    s32 f_004;
    s32 f_008;
} S_fn_8_51F58_1;
extern s32 fn_801EF7D0(s32);
extern void __ptmf_scall(s32);
extern u8 lbl_8021C890[];
extern u8 lbl_8_bss_4C0[];
extern u8 lbl_8_data_2978[];

void fn_8_51F58(S_fn_8_51F58_0 *arg0, S_fn_8_51F58_1 *__restrict arg1, s32 arg2) {
    s32 temp_r29;
    s32 var_r27;
    u8 *temp_r28;
    u8 *temp_r3;
    void *temp_r4;

    if ((u8) arg0->f_09B != 0) {
        arg0->f_0F4 = (s32) arg1;
        temp_r28 = lbl_8_data_2978 + 0x48;
        var_r27 = 0;
        arg0->f_0F8 = arg2;
        temp_r4 = arg0->f_028 + ((s32) arg0->f_0A0 * 8);
        temp_r29 = M2C_FIELD(temp_r4, s32 *, 4);
        arg0->f_0B8 = (unsigned char *) (*arg0->f_020 + M2C_FIELD(temp_r4, s32 *, 0));
loop_7:
        if (var_r27 < temp_r29) {
            if ((s8) *lbl_8_bss_4C0 == 0) {
                M2C_FIELD(lbl_8_data_2978, s32 *, 0x48) = (s32) M2C_FIELD(lbl_8_data_2978, s32 *, 0);
                M2C_FIELD(lbl_8_data_2978, s32 *, 0x4C) = (s32) M2C_FIELD(lbl_8_data_2978, s32 *, 4);
                M2C_FIELD(lbl_8_data_2978, s32 *, 0x50) = (s32) M2C_FIELD(lbl_8_data_2978, s32 *, 8);
                M2C_FIELD(temp_r28, s32 *, 0xC) = (s32) M2C_FIELD(lbl_8_data_2978, s32 *, 0xC);
                M2C_FIELD(temp_r28, s32 *, 0x10) = (s32) M2C_FIELD(lbl_8_data_2978, s32 *, 0x10);
                M2C_FIELD(temp_r28, s32 *, 0x14) = (s32) M2C_FIELD(lbl_8_data_2978, s32 *, 0x14);
                M2C_FIELD(temp_r28, s32 *, 0x18) = (s32) M2C_FIELD(lbl_8_data_2978, s32 *, 0x18);
                M2C_FIELD(temp_r28, s32 *, 0x1C) = (s32) M2C_FIELD(lbl_8_data_2978, s32 *, 0x1C);
                M2C_FIELD(temp_r28, s32 *, 0x20) = (s32) M2C_FIELD(lbl_8_data_2978, s32 *, 0x20);
                M2C_FIELD(temp_r28, s32 *, 0x24) = (s32) M2C_FIELD(lbl_8_data_2978, s32 *, 0x24);
                M2C_FIELD(temp_r28, s32 *, 0x28) = (s32) M2C_FIELD(lbl_8_data_2978, s32 *, 0x28);
                M2C_FIELD(temp_r28, s32 *, 0x2C) = (s32) M2C_FIELD(lbl_8_data_2978, s32 *, 0x2C);
                M2C_FIELD(temp_r28, s32 *, 0x30) = (s32) M2C_FIELD(lbl_8_data_2978, s32 *, 0x30);
                M2C_FIELD(temp_r28, s32 *, 0x34) = (s32) M2C_FIELD(lbl_8_data_2978, s32 *, 0x34);
                M2C_FIELD(temp_r28, s32 *, 0x38) = (s32) M2C_FIELD(lbl_8_data_2978, s32 *, 0x38);
                M2C_FIELD(temp_r28, s32 *, 0x3C) = (s32) M2C_FIELD(lbl_8_data_2978, s32 *, 0x3C);
                M2C_FIELD(temp_r28, s32 *, 0x40) = (s32) M2C_FIELD(lbl_8_data_2978, s32 *, 0x40);
                M2C_FIELD(temp_r28, s32 *, 0x44) = (s32) M2C_FIELD(lbl_8_data_2978, s32 *, 0x44);
                M2C_FIELD(temp_r28, s32 *, 0x48) = (s32) M2C_FIELD(lbl_8021C890, s32 *, 0);
                M2C_FIELD(temp_r28, s32 *, 0x4C) = (s32) M2C_FIELD(lbl_8021C890, s32 *, 4);
                M2C_FIELD(temp_r28, s32 *, 0x50) = (s32) M2C_FIELD(lbl_8021C890, s32 *, 8);
                M2C_FIELD(temp_r28, s32 *, 0x54) = (s32) M2C_FIELD(lbl_8021C890, s32 *, 0);
                M2C_FIELD(temp_r28, s32 *, 0x58) = (s32) M2C_FIELD(lbl_8021C890, s32 *, 4);
                M2C_FIELD(temp_r28, s32 *, 0x5C) = (s32) M2C_FIELD(lbl_8021C890, s32 *, 8);
                M2C_FIELD(temp_r28, s32 *, 0x60) = (s32) M2C_FIELD(lbl_8021C890, s32 *, 0);
                M2C_FIELD(temp_r28, s32 *, 0x64) = (s32) M2C_FIELD(lbl_8021C890, s32 *, 4);
                M2C_FIELD(temp_r28, s32 *, 0x68) = (s32) M2C_FIELD(lbl_8021C890, s32 *, 8);
                M2C_FIELD(temp_r28, s32 *, 0x6C) = (s32) M2C_FIELD(lbl_8021C890, s32 *, 0);
                M2C_FIELD(temp_r28, s32 *, 0x70) = (s32) M2C_FIELD(lbl_8021C890, s32 *, 4);
                M2C_FIELD(temp_r28, s32 *, 0x74) = (s32) M2C_FIELD(lbl_8021C890, s32 *, 8);
                *lbl_8_bss_4C0 = 1;
            }
            if (fn_801EF7D0((s32) (lbl_8_data_2978 + 0x48 + (*arg0->f_0B8 * 0xC))) != 0) {
                __ptmf_scall((s32) arg0);
            }
            var_r27 += 1;
            goto loop_7;
        }
        temp_r3 = arg0->f_110;
        if (temp_r3 != NULL) {
            M2C_FIELD(*temp_r3, M2C_UNK (**)(), 0x10)();
        }
    }
}
