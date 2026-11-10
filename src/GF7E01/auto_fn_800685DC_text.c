#include "types.h"
u32 fn_8001747C(u32 *, u32, u32, ...);
u32 fn_8015FFD4();
extern u32 lbl_8020ADF4[];
extern u32 lbl_802B2F30[];
extern u32 lbl_80385B74;
extern s32 lbl_80385B78;
extern s32 lbl_80385B7C;
extern s32 lbl_80385DA8;
extern u8 *lbl_80385DAC;
extern s32 lbl_80385DB0;
extern s32 lbl_80385DB4;
extern s32 lbl_80385DB8;
extern s32 lbl_80385DBC;
extern s32 lbl_80385DC0;
extern s8 lbl_80385DC4;

s32 fn_800685DC()
{
    u32 *var_r4;
    s32 var_ctr;

    lbl_80385DA8 = 0;
    lbl_80385DB8 = 0;
    lbl_80385DB4 = 0;
    lbl_80385DC0 = 0;
    lbl_80385DBC = 0;
    lbl_80385DB0 = 0x140000;
    if (((u32) lbl_80385B74 != 0U) && ((s32) (lbl_80385B7C - lbl_80385B78) >= 0x140000)) {
        lbl_80385DAC = (u8 *) (lbl_80385B74 + lbl_80385B78);
        lbl_80385B78 += 0x140000;
    } else {
        lbl_80385DAC = (u8 *) fn_8015FFD4(0x140000);
    }
    fn_8001747C(lbl_8020ADF4, (u32) lbl_80385DAC, (u32) (lbl_80385DAC + (lbl_80385DB0 - 1)));
    if (lbl_80385DAC == NULL) {
        return -1;
    }
    var_r4 = (u32 *) lbl_802B2F30;
    for (var_ctr = 0xF; var_ctr != 0; var_ctr--) {
        (*(u32 *)((u8 *)(var_r4) + 0x0)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0x4)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0x8)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0xC)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0x10)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0x14)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0x18)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0x1C)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0x20)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0x24)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0x28)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0x2C)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0x30)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0x34)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0x38)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0x3C)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0x40)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0x44)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0x48)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0x4C)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0x50)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0x54)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0x58)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0x5C)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0x60)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0x64)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0x68)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0x6C)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0x70)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0x74)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0x78)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0x7C)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0x80)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0x84)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0x88)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0x8C)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0x90)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0x94)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0x98)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0x9C)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0xA0)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0xA4)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0xA8)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0xAC)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0xB0)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0xB4)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0xB8)) = 0;
        (*(u32 *)((u8 *)(var_r4) + 0xBC)) = 0;
        var_r4 += 0x30;
    }
    lbl_80385DC4 = 0;
    return 0;
}
