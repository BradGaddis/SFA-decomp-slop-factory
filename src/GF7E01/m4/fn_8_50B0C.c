#include "types.h"

typedef struct Unk50B0C_a {
    s32 unk0;
    u8 pad4[0xC];
    u8 *unk10;
    u8 pad14[0xE0];
    s32 unkF4;
    s32 unkF8;
} Unk50B0C_a;

typedef struct Unk50B0C_b {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Unk50B0C_b;

typedef struct Unk50B0C_c {
    u8 pad0[0x9B];
    u8 unk9B;
    u8 pad9C[4];
    s32 unkA0;
    u8 padA4[0x14];
    s32 *unkB8;
    u8 padBC[0x38];
    s32 unkF4;
    s32 unkF8;
    u8 padFC[0x14];
    u32 unk110;
} Unk50B0C_c;

typedef struct Unk50B0C_d {
    s32 unk0;
    s32 unk4;
} Unk50B0C_d;

extern void *fn_801EF850(void *, s32, void *, void *, s32);
 s32 fn_801EF7D0(s32);
extern void __ptmf_scall(void);
extern u8 lbl_8_data_2978[];
extern u8 lbl_8_bss_4C0[];
extern u8 lbl_8021C890[];

s32 fn_8_50B0C(Unk50B0C_a *arg0, Unk50B0C_b *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    u8 *temp_r3;
    Unk50B0C_c *var_r3;
    s32 var_r29;
    s32 temp_r28;
    Unk50B0C_d *temp_r4;
    u8 *temp_r27;
    u8 *d2978;
    u8 *b4C0;

  b4C0 = lbl_8_bss_4C0;
     d2978 = lbl_8_data_2978;
    temp_r3 = arg0->unk10;
    var_r3 = (Unk50B0C_c *)fn_801EF850((*(void *(**)(u8 *, s32, u8 *))(*(u32 *)temp_r3 + 0x10))(temp_r3, arg1->unk4, d2978), 8, d2978 + 0x19C, d2978 + 0x174, 0);
    if (var_r3 != 0 && var_r3->unk9B != 0) {
        var_r3->unkF4 = arg0->unkF4;
        temp_r27 = d2978 + 0x48;
        var_r29 = 0;
        var_r3->unkF8 = arg0->unkF8;
        temp_r4 = (Unk50B0C_d *)((u8 *)var_r3 + 0x28 + var_r3->unkA0 * 8);
        temp_r28 = temp_r4->unk4;
        var_r3->unkB8 = (s32 *)(*(s32 *)((u8 *)var_r3 + 0x20) + temp_r4->unk0);
        while (var_r29 < temp_r28) {
            if (*(s8 *)b4C0 == 0) {
                *(s32 *)(d2978 + 0x48) = *(s32 *)(d2978 + 0x0);
                *(s32 *)(d2978 + 0x4C) = *(s32 *)(d2978 + 0x4);
                *(s32 *)(d2978 + 0x50) = *(s32 *)(d2978 + 0x8);
                *(s32 *)(temp_r27 + 0xC) = *(s32 *)(d2978 + 0xC);
                *(s32 *)(temp_r27 + 0x10) = *(s32 *)(d2978 + 0x10);
                *(s32 *)(temp_r27 + 0x14) = *(s32 *)(d2978 + 0x14);
                *(s32 *)(temp_r27 + 0x18) = *(s32 *)(d2978 + 0x18);
                *(s32 *)(temp_r27 + 0x1C) = *(s32 *)(d2978 + 0x1C);
                *(s32 *)(temp_r27 + 0x20) = *(s32 *)(d2978 + 0x20);
                *(s32 *)(temp_r27 + 0x24) = *(s32 *)(d2978 + 0x24);
                *(s32 *)(temp_r27 + 0x28) = *(s32 *)(d2978 + 0x28);
                *(s32 *)(temp_r27 + 0x2C) = *(s32 *)(d2978 + 0x2C);
                *(s32 *)(temp_r27 + 0x30) = *(s32 *)(d2978 + 0x30);
                *(s32 *)(temp_r27 + 0x34) = *(s32 *)(d2978 + 0x34);
                *(s32 *)(temp_r27 + 0x38) = *(s32 *)(d2978 + 0x38);
                *(s32 *)(temp_r27 + 0x3C) = *(s32 *)(d2978 + 0x3C);
                *(s32 *)(temp_r27 + 0x40) = *(s32 *)(d2978 + 0x40);
                *(s32 *)(temp_r27 + 0x44) = *(s32 *)(d2978 + 0x44);
                *(s32 *)(temp_r27 + 0x48) = *(s32 *)(lbl_8021C890 + 0);
                *(s32 *)(temp_r27 + 0x4C) = *(s32 *)(lbl_8021C890 + 4);
                *(s32 *)(temp_r27 + 0x50) = *(s32 *)(lbl_8021C890 + 8);
                *(s32 *)(temp_r27 + 0x54) = *(s32 *)(lbl_8021C890 + 0);
                *(s32 *)(temp_r27 + 0x58) = *(s32 *)(lbl_8021C890 + 4);
                *(s32 *)(temp_r27 + 0x5C) = *(s32 *)(lbl_8021C890 + 8);
                *(s32 *)(temp_r27 + 0x60) = *(s32 *)(lbl_8021C890 + 0);
                *(s32 *)(temp_r27 + 0x64) = *(s32 *)(lbl_8021C890 + 4);
                *(s32 *)(temp_r27 + 0x68) = *(s32 *)(lbl_8021C890 + 8);
                *(s32 *)(temp_r27 + 0x6C) = *(s32 *)(lbl_8021C890 + 0);
                *(s32 *)(temp_r27 + 0x70) = *(s32 *)(lbl_8021C890 + 4);
                *(s32 *)(temp_r27 + 0x74) = *(s32 *)(lbl_8021C890 + 8);
                *b4C0 = 1;
            }
            if (fn_801EF7D0((s32)(temp_r27 + (*(*var_r3).unkB8 * 0xC))) != 0) {
                __ptmf_scall();
            }
            var_r29 += 1;
        }
        var_r3 = (Unk50B0C_c *)var_r3->unk110;
        if (var_r3 != 0) {
            var_r3 = (Unk50B0C_c *)(*(u32 (**)())(*(u32 *)var_r3 + 0x10))();
        }
    }
    return (s32)var_r3;
}
