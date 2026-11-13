#include "types.h"
extern u32 fn_8003CFD0(u32, u32);
extern u32 fn_800B4B64;
extern u32 fn_800B4B6C;
extern u32 fn_800B4BE0;
extern u32 fn_800B6244;
extern u32 fn_800B76E0;
extern u32 fn_800B76E8;
extern u32 fn_800B8C48;
extern u32 fn_800B8C50;
extern u32 fn_800BB358;
extern u32 fn_800BB360;
extern u32 fn_800BB368;
extern u32 fn_800BB370;
extern u32 fn_800BD638;
extern u32 fn_800BD640;
extern u32 fn_800BFA10;
extern u32 fn_800C1C0C;
extern u32 fn_800C1C14;
extern u32 fn_800B49DC(u32, u32, u32, u32);
extern u32 fn_800A9104(u32);
extern u32 fn_8009F818(s32, s32);
extern u32 fn_8017B684(u32, u32, u32, u32);
extern u32 fn_80196640(s32, s32, s32, s32);
extern u32 fn_800B2298;
extern u32 fn_800B22F0;
extern u32 fn_800B2BA8;
extern u32 fn_800B2C9C;
extern u32 fn_8003D1D4(u32, u32, u32, u32);

s32 fn_800B4BE8();                                  /* extern */
s32 fn_800B624C();                                  /* extern */
s32 fn_800BFA18();                                  /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802496B0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2D0C;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern volatile u32 lbl_803854B0;
extern u32 lbl_803854B4;
extern u32 lbl_803854B8;
extern u32 lbl_803854BC;
extern u32 lbl_803854C0;
extern u32 lbl_803854C4;
extern u32 lbl_803854C8;
extern u32 lbl_803854CC;
extern u32 lbl_803854D0;
extern u32 lbl_803854D4;
extern u32 lbl_80386068;
extern u32 lbl_80386118;
extern s8 lbl_8038611C;
extern u32 lbl_80386120;
extern const f32 lbl_80388FE0;
extern const f32 lbl_80388FE4;
extern const f32 lbl_80388FE8;
extern const f32 lbl_80388FEC;
extern const f32 lbl_80388FF0;
extern const f32 lbl_80388FF4;
extern const f32 lbl_80388FF8;
extern const f32 lbl_80388FFC;
extern const f32 lbl_80389000;
extern f32 lbl_80389004;
extern const f32 lbl_80389008;
extern const f32 lbl_8038900C;
extern const f32 lbl_80389010;
extern const f32 lbl_80389014;
extern const f32 lbl_80389018;

u32 fn_800B16D4(u32 arg0, f32 farg0, f32 farg1, f32 farg2) {
    u32 sp1C;
    u32 sp18;
    M2C_UNK sp14;
    M2C_UNK sp10;
    M2C_UNK spC;
    M2C_UNK sp8;
    s32 var_ctr;
    u32 temp_r3;
    u32 var_r3;

    if ((u32) lbl_80386068 == 0U) {
        return 0U;
    }
    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x390U);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, u32 (**)(u32, u32, u32, u32, u32, u32, u32), 0x20) = (unsigned int (*)(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int))(fn_800B2C9C);
        M2C_FIELD(temp_r3, u32 (**)(u32), 0x24) = (unsigned int (*)(unsigned int))(fn_800B2BA8);
        M2C_FIELD(temp_r3, u32 (**)(u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32), 0x2C) = (unsigned int (*)(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, float, float, float, float, float, float, float))(fn_800B22F0);
        M2C_FIELD(temp_r3, void (**)(), 0x28) = (void (*)())(fn_800B2298);
        M2C_FIELD(temp_r3, s8 *, 4) = 0;
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        fn_80196640(0x10100020, 0x45, 0x41, 3);
        fn_8017B684(0x10100020U, (u32) &spC, (u32) &sp8, 0U);
        fn_8017B684(0x10002AFDU, (u32) &sp1C, (u32) &sp18, 0U);
        M2C_FIELD(temp_r3, u16 *, 0x72) = 0x98U;
        M2C_FIELD(temp_r3, u16 *, 0x74) = 0x156U;
        M2C_FIELD(temp_r3, s32 *, 0x80) = -1;
        lbl_8038611C = 0;
        M2C_FIELD(temp_r3, f32 *, 0xA0) = (f32) (((f32) sp1C * lbl_80388FE0) + (f32) M2C_FIELD(temp_r3, u16 *, 0x72));
        M2C_FIELD(temp_r3, f32 *, 0xA4) = (f32) (((f32) sp18 * lbl_80388FE0) + (f32) M2C_FIELD(temp_r3, u16 *, 0x74));
        M2C_FIELD(temp_r3, f32 *, 0xA8) = (f32) lbl_80388FE4;
        M2C_FIELD(temp_r3, f32 *, 0xB0) = (f32) lbl_80388FE8;
        M2C_FIELD(temp_r3, f32 *, 0xB4) = (f32) lbl_80388FE8;
        M2C_FIELD(temp_r3, f32 *, 0xB8) = (f32) sp1C;
        M2C_FIELD(temp_r3, f32 *, 0xBC) = (f32) sp18;
        M2C_FIELD(temp_r3, f32 *, 0xC0) = (f32) lbl_80388FE4;
        M2C_FIELD(temp_r3, f32 *, 0xC4) = (f32) lbl_80388FE4;
        M2C_FIELD(temp_r3, s32 *, 0xC8) = 0;
        M2C_FIELD(temp_r3, s32 *, 0xCC) = 4;
        M2C_FIELD(temp_r3, f32 *, 0xD0) = (f32) lbl_80388FE4;
        M2C_FIELD(temp_r3, f32 *, 0xD4) = (f32) lbl_80388FE4;
        M2C_FIELD(temp_r3, f32 *, 0xD8) = (f32) lbl_80388FE4;
        M2C_FIELD(temp_r3, f32 *, 0xDC) = (f32) lbl_80388FE0;
        M2C_FIELD(temp_r3, s32 *, 0xE0) = 0x01000214;
        M2C_FIELD(temp_r3, s32 *, 0xE4) = 0x10002AFD;
        M2C_FIELD(temp_r3, s32 *, 0x94) = 0x10100020;
        M2C_FIELD(temp_r3, f32 *, 0x140) = (f32) (lbl_80388FEC + (f32) M2C_FIELD(temp_r3, u16 *, 0x72));
        M2C_FIELD(temp_r3, f32 *, 0x144) = (f32) (lbl_80388FF0 + (f32) M2C_FIELD(temp_r3, u16 *, 0x74));
        M2C_FIELD(temp_r3, f32 *, 0x158) = (f32) lbl_80388FE4;
        var_r3 = temp_r3;
        M2C_FIELD(temp_r3, f32 *, 0x154) = (f32) lbl_80388FE4;
        M2C_FIELD(temp_r3, f32 *, 0x150) = (f32) lbl_80388FE4;
        M2C_FIELD(temp_r3, f32 *, 0x15C) = (f32) lbl_80388FE8;
        M2C_FIELD(temp_r3, f32 *, 0x160) = (f32) lbl_80388FE8;
        M2C_FIELD(temp_r3, f32 *, 0x164) = (f32) lbl_80388FE8;
        M2C_FIELD(temp_r3, f32 *, 0x170) = (f32) M2C_FIELD(temp_r3, f32 *, 0x140);
        M2C_FIELD(temp_r3, f32 *, 0x174) = (f32) M2C_FIELD(temp_r3, f32 *, 0x144);
        M2C_FIELD(temp_r3, s32 *, 0x178) = (s32) M2C_FIELD(temp_r3, s32 *, 0x148);
        M2C_FIELD(temp_r3, s32 *, 0x17C) = (s32) M2C_FIELD(temp_r3, s32 *, 0x14C);
        M2C_FIELD(temp_r3, f32 *, 0x180) = (f32) M2C_FIELD(temp_r3, f32 *, 0x150);
        M2C_FIELD(temp_r3, f32 *, 0x184) = (f32) M2C_FIELD(temp_r3, f32 *, 0x154);
        M2C_FIELD(temp_r3, f32 *, 0x188) = (f32) M2C_FIELD(temp_r3, f32 *, 0x158);
        M2C_FIELD(temp_r3, f32 *, 0x18C) = (f32) M2C_FIELD(temp_r3, f32 *, 0x15C);
        M2C_FIELD(temp_r3, f32 *, 0x190) = (f32) M2C_FIELD(temp_r3, f32 *, 0x160);
        M2C_FIELD(temp_r3, f32 *, 0x194) = (f32) M2C_FIELD(temp_r3, f32 *, 0x164);
        M2C_FIELD(temp_r3, s32 *, 0x198) = (s32) M2C_FIELD(temp_r3, s32 *, 0x168);
        M2C_FIELD(temp_r3, s32 *, 0x19C) = (s32) M2C_FIELD(temp_r3, s32 *, 0x16C);
        M2C_FIELD(temp_r3, f32 *, 0x1A0) = (f32) M2C_FIELD(temp_r3, f32 *, 0x140);
        M2C_FIELD(temp_r3, f32 *, 0x1A4) = (f32) M2C_FIELD(temp_r3, f32 *, 0x144);
        M2C_FIELD(temp_r3, s32 *, 0x1A8) = (s32) M2C_FIELD(temp_r3, s32 *, 0x148);
        M2C_FIELD(temp_r3, s32 *, 0x1AC) = (s32) M2C_FIELD(temp_r3, s32 *, 0x14C);
        M2C_FIELD(temp_r3, f32 *, 0x1B0) = (f32) M2C_FIELD(temp_r3, f32 *, 0x150);
        M2C_FIELD(temp_r3, f32 *, 0x1B4) = (f32) M2C_FIELD(temp_r3, f32 *, 0x154);
        M2C_FIELD(temp_r3, f32 *, 0x1B8) = (f32) M2C_FIELD(temp_r3, f32 *, 0x158);
        M2C_FIELD(temp_r3, f32 *, 0x1BC) = (f32) M2C_FIELD(temp_r3, f32 *, 0x15C);
        M2C_FIELD(temp_r3, f32 *, 0x1C0) = (f32) M2C_FIELD(temp_r3, f32 *, 0x160);
        M2C_FIELD(temp_r3, f32 *, 0x1C4) = (f32) M2C_FIELD(temp_r3, f32 *, 0x164);
        M2C_FIELD(temp_r3, s32 *, 0x1C8) = (s32) M2C_FIELD(temp_r3, s32 *, 0x168);
        M2C_FIELD(temp_r3, s32 *, 0x1CC) = (s32) M2C_FIELD(temp_r3, s32 *, 0x16C);
        M2C_FIELD(temp_r3, f32 *, 0x1D0) = (f32) M2C_FIELD(temp_r3, f32 *, 0x140);
        M2C_FIELD(temp_r3, f32 *, 0x1D4) = (f32) M2C_FIELD(temp_r3, f32 *, 0x144);
        M2C_FIELD(temp_r3, s32 *, 0x1D8) = (s32) M2C_FIELD(temp_r3, s32 *, 0x148);
        M2C_FIELD(temp_r3, s32 *, 0x1DC) = (s32) M2C_FIELD(temp_r3, s32 *, 0x14C);
        M2C_FIELD(temp_r3, f32 *, 0x1E0) = (f32) M2C_FIELD(temp_r3, f32 *, 0x150);
        M2C_FIELD(temp_r3, f32 *, 0x1E4) = (f32) M2C_FIELD(temp_r3, f32 *, 0x154);
        M2C_FIELD(temp_r3, f32 *, 0x1E8) = (f32) M2C_FIELD(temp_r3, f32 *, 0x158);
        M2C_FIELD(temp_r3, f32 *, 0x1EC) = (f32) M2C_FIELD(temp_r3, f32 *, 0x15C);
        M2C_FIELD(temp_r3, f32 *, 0x1F0) = (f32) M2C_FIELD(temp_r3, f32 *, 0x160);
        M2C_FIELD(temp_r3, f32 *, 0x1F4) = (f32) M2C_FIELD(temp_r3, f32 *, 0x164);
        M2C_FIELD(temp_r3, s32 *, 0x1F8) = (s32) M2C_FIELD(temp_r3, s32 *, 0x168);
        M2C_FIELD(temp_r3, s32 *, 0x1FC) = (s32) M2C_FIELD(temp_r3, s32 *, 0x16C);
        M2C_FIELD(temp_r3, f32 *, 0x170) = (f32) (M2C_FIELD(temp_r3, f32 *, 0x170) + lbl_80388FF4);
        M2C_FIELD(temp_r3, f32 *, 0x190) = (f32) lbl_80388FF8;
        M2C_FIELD(temp_r3, f32 *, 0x1A4) = (f32) (M2C_FIELD(temp_r3, f32 *, 0x1A4) + lbl_80388FFC);
        M2C_FIELD(temp_r3, f32 *, 0x1C4) = (f32) lbl_80388FF8;
        M2C_FIELD(temp_r3, f32 *, 0x1D0) = (f32) (M2C_FIELD(temp_r3, f32 *, 0x1D0) + lbl_80388FF4);
        M2C_FIELD(temp_r3, f32 *, 0x1D4) = (f32) (M2C_FIELD(temp_r3, f32 *, 0x1D4) + lbl_80388FFC);
        M2C_FIELD(temp_r3, f32 *, 0x1F0) = (f32) lbl_80388FF8;
        M2C_FIELD(temp_r3, f32 *, 0x1F4) = (f32) lbl_80388FF8;
        var_ctr = 2;
        do {
            M2C_FIELD(var_r3, s32 *, 0x200) = (s32) M2C_FIELD(var_r3, s32 *, 0x140);
            M2C_FIELD(var_r3, s32 *, 0x204) = (s32) M2C_FIELD(var_r3, s32 *, 0x144);
            M2C_FIELD(var_r3, s32 *, 0x208) = (s32) M2C_FIELD(var_r3, s32 *, 0x148);
            M2C_FIELD(var_r3, s32 *, 0x20C) = (s32) M2C_FIELD(var_r3, s32 *, 0x14C);
            M2C_FIELD(var_r3, f32 *, 0x210) = (f32) M2C_FIELD(var_r3, f32 *, 0x150);
            M2C_FIELD(var_r3, f32 *, 0x214) = (f32) M2C_FIELD(var_r3, f32 *, 0x154);
            M2C_FIELD(var_r3, f32 *, 0x218) = (f32) M2C_FIELD(var_r3, f32 *, 0x158);
            M2C_FIELD(var_r3, f32 *, 0x21C) = (f32) M2C_FIELD(var_r3, f32 *, 0x15C);
            M2C_FIELD(var_r3, f32 *, 0x220) = (f32) M2C_FIELD(var_r3, f32 *, 0x160);
            M2C_FIELD(var_r3, f32 *, 0x224) = (f32) M2C_FIELD(var_r3, f32 *, 0x164);
            M2C_FIELD(var_r3, s32 *, 0x228) = (s32) M2C_FIELD(var_r3, s32 *, 0x168);
            M2C_FIELD(var_r3, s32 *, 0x22C) = (s32) M2C_FIELD(var_r3, s32 *, 0x16C);
            M2C_FIELD(var_r3, f32 *, 0x218) = (f32) lbl_80388FE8;
            M2C_FIELD(var_r3, f32 *, 0x214) = (f32) lbl_80388FE8;
            M2C_FIELD(var_r3, f32 *, 0x210) = (f32) lbl_80388FE8;
            M2C_FIELD(var_r3, f32 *, 0x21C) = (f32) lbl_80389000;
            M2C_FIELD(var_r3, s32 *, 0x230) = (s32) M2C_FIELD(var_r3, s32 *, 0x170);
            M2C_FIELD(var_r3, s32 *, 0x234) = (s32) M2C_FIELD(var_r3, s32 *, 0x174);
            M2C_FIELD(var_r3, s32 *, 0x238) = (s32) M2C_FIELD(var_r3, s32 *, 0x178);
            M2C_FIELD(var_r3, s32 *, 0x23C) = (s32) M2C_FIELD(var_r3, s32 *, 0x17C);
            M2C_FIELD(var_r3, f32 *, 0x240) = (f32) M2C_FIELD(var_r3, f32 *, 0x180);
            M2C_FIELD(var_r3, f32 *, 0x244) = (f32) M2C_FIELD(var_r3, f32 *, 0x184);
            M2C_FIELD(var_r3, f32 *, 0x248) = (f32) M2C_FIELD(var_r3, f32 *, 0x188);
            M2C_FIELD(var_r3, f32 *, 0x24C) = (f32) M2C_FIELD(var_r3, f32 *, 0x18C);
            M2C_FIELD(var_r3, f32 *, 0x250) = (f32) M2C_FIELD(var_r3, f32 *, 0x190);
            M2C_FIELD(var_r3, f32 *, 0x254) = (f32) M2C_FIELD(var_r3, f32 *, 0x194);
            M2C_FIELD(var_r3, s32 *, 0x258) = (s32) M2C_FIELD(var_r3, s32 *, 0x198);
            M2C_FIELD(var_r3, s32 *, 0x25C) = (s32) M2C_FIELD(var_r3, s32 *, 0x19C);
            M2C_FIELD(var_r3, f32 *, 0x248) = (f32) lbl_80388FE8;
            M2C_FIELD(var_r3, f32 *, 0x244) = (f32) lbl_80388FE8;
            M2C_FIELD(var_r3, f32 *, 0x240) = (f32) lbl_80388FE8;
            M2C_FIELD(var_r3, f32 *, 0x24C) = (f32) lbl_80389000;
            var_r3 += 0x60;
            var_ctr -= 1;
        } while (var_ctr);
        fn_8017B684(0x10002AFCU, (u32) &sp14, (u32) &sp10, 0U);
        M2C_FIELD(temp_r3, f32 *, 0x2C0) = (f32) (lbl_80389004 + (f32) M2C_FIELD(temp_r3, u16 *, 0x72));
        M2C_FIELD(temp_r3, f32 *, 0x2C4) = (f32) (lbl_80389008 + (f32) M2C_FIELD(temp_r3, u16 *, 0x74));
        M2C_FIELD(temp_r3, f32 *, 0x2DC) = (f32) lbl_8038900C;
        M2C_FIELD(temp_r3, f32 *, 0x2D8) = (f32) lbl_8038900C;
        M2C_FIELD(temp_r3, f32 *, 0x2D4) = (f32) lbl_8038900C;
        M2C_FIELD(temp_r3, f32 *, 0x2D0) = (f32) lbl_8038900C;
        M2C_FIELD(temp_r3, f32 *, 0x2E0) = (f32) lbl_80388FE8;
        M2C_FIELD(temp_r3, f32 *, 0x2E4) = (f32) lbl_80388FE8;
        M2C_FIELD(temp_r3, f32 *, 0x2F0) = (f32) M2C_FIELD(temp_r3, f32 *, 0x2C0);
        M2C_FIELD(temp_r3, f32 *, 0x2F4) = (f32) M2C_FIELD(temp_r3, f32 *, 0x2C4);
        M2C_FIELD(temp_r3, s32 *, 0x2F8) = (s32) M2C_FIELD(temp_r3, s32 *, 0x2C8);
        M2C_FIELD(temp_r3, s32 *, 0x2FC) = (s32) M2C_FIELD(temp_r3, s32 *, 0x2CC);
        M2C_FIELD(temp_r3, f32 *, 0x300) = (f32) M2C_FIELD(temp_r3, f32 *, 0x2D0);
        M2C_FIELD(temp_r3, f32 *, 0x304) = (f32) M2C_FIELD(temp_r3, f32 *, 0x2D4);
        M2C_FIELD(temp_r3, f32 *, 0x308) = (f32) M2C_FIELD(temp_r3, f32 *, 0x2D8);
        M2C_FIELD(temp_r3, f32 *, 0x30C) = (f32) M2C_FIELD(temp_r3, f32 *, 0x2DC);
        M2C_FIELD(temp_r3, f32 *, 0x310) = (f32) M2C_FIELD(temp_r3, f32 *, 0x2E0);
        M2C_FIELD(temp_r3, f32 *, 0x314) = (f32) M2C_FIELD(temp_r3, f32 *, 0x2E4);
        M2C_FIELD(temp_r3, s32 *, 0x318) = (s32) M2C_FIELD(temp_r3, s32 *, 0x2E8);
        M2C_FIELD(temp_r3, s32 *, 0x31C) = (s32) M2C_FIELD(temp_r3, s32 *, 0x2EC);
        M2C_FIELD(temp_r3, f32 *, 0x320) = (f32) M2C_FIELD(temp_r3, f32 *, 0x2C0);
        M2C_FIELD(temp_r3, f32 *, 0x324) = (f32) M2C_FIELD(temp_r3, f32 *, 0x2C4);
        M2C_FIELD(temp_r3, s32 *, 0x328) = (s32) M2C_FIELD(temp_r3, s32 *, 0x2C8);
        M2C_FIELD(temp_r3, s32 *, 0x32C) = (s32) M2C_FIELD(temp_r3, s32 *, 0x2CC);
        M2C_FIELD(temp_r3, f32 *, 0x330) = (f32) M2C_FIELD(temp_r3, f32 *, 0x2D0);
        M2C_FIELD(temp_r3, f32 *, 0x334) = (f32) M2C_FIELD(temp_r3, f32 *, 0x2D4);
        M2C_FIELD(temp_r3, f32 *, 0x338) = (f32) M2C_FIELD(temp_r3, f32 *, 0x2D8);
        M2C_FIELD(temp_r3, f32 *, 0x33C) = (f32) M2C_FIELD(temp_r3, f32 *, 0x2DC);
        M2C_FIELD(temp_r3, f32 *, 0x340) = (f32) M2C_FIELD(temp_r3, f32 *, 0x2E0);
        M2C_FIELD(temp_r3, f32 *, 0x344) = (f32) M2C_FIELD(temp_r3, f32 *, 0x2E4);
        M2C_FIELD(temp_r3, s32 *, 0x348) = (s32) M2C_FIELD(temp_r3, s32 *, 0x2E8);
        M2C_FIELD(temp_r3, s32 *, 0x34C) = (s32) M2C_FIELD(temp_r3, s32 *, 0x2EC);
        M2C_FIELD(temp_r3, f32 *, 0x350) = (f32) M2C_FIELD(temp_r3, f32 *, 0x2C0);
        M2C_FIELD(temp_r3, f32 *, 0x354) = (f32) M2C_FIELD(temp_r3, f32 *, 0x2C4);
        M2C_FIELD(temp_r3, s32 *, 0x358) = (s32) M2C_FIELD(temp_r3, s32 *, 0x2C8);
        M2C_FIELD(temp_r3, s32 *, 0x35C) = (s32) M2C_FIELD(temp_r3, s32 *, 0x2CC);
        M2C_FIELD(temp_r3, f32 *, 0x360) = (f32) M2C_FIELD(temp_r3, f32 *, 0x2D0);
        M2C_FIELD(temp_r3, f32 *, 0x364) = (f32) M2C_FIELD(temp_r3, f32 *, 0x2D4);
        M2C_FIELD(temp_r3, f32 *, 0x368) = (f32) M2C_FIELD(temp_r3, f32 *, 0x2D8);
        M2C_FIELD(temp_r3, f32 *, 0x36C) = (f32) M2C_FIELD(temp_r3, f32 *, 0x2DC);
        M2C_FIELD(temp_r3, f32 *, 0x370) = (f32) M2C_FIELD(temp_r3, f32 *, 0x2E0);
        M2C_FIELD(temp_r3, f32 *, 0x374) = (f32) M2C_FIELD(temp_r3, f32 *, 0x2E4);
        M2C_FIELD(temp_r3, s32 *, 0x378) = (s32) M2C_FIELD(temp_r3, s32 *, 0x2E8);
        M2C_FIELD(temp_r3, s32 *, 0x37C) = (s32) M2C_FIELD(temp_r3, s32 *, 0x2EC);
        M2C_FIELD(temp_r3, f32 *, 0x2F0) = (f32) (M2C_FIELD(temp_r3, f32 *, 0x2F0) + lbl_80389010);
        M2C_FIELD(temp_r3, f32 *, 0x2F4) = (f32) (M2C_FIELD(temp_r3, f32 *, 0x2F4) + lbl_80389014);
        M2C_FIELD(temp_r3, f32 *, 0x310) = (f32) lbl_80389010;
        M2C_FIELD(temp_r3, f32 *, 0x324) = (f32) (M2C_FIELD(temp_r3, f32 *, 0x324) + lbl_80389010);
        M2C_FIELD(temp_r3, f32 *, 0x344) = (f32) lbl_80389010;
        M2C_FIELD(temp_r3, f32 *, 0x350) = (f32) (M2C_FIELD(temp_r3, f32 *, 0x350) + lbl_80389018);
        M2C_FIELD(temp_r3, f32 *, 0x354) = (f32) (M2C_FIELD(temp_r3, f32 *, 0x354) + lbl_80389010);
        M2C_FIELD(temp_r3, f32 *, 0x370) = (f32) lbl_80389010;
        M2C_FIELD(temp_r3, f32 *, 0x374) = (f32) lbl_80389010;
        M2C_FIELD(temp_r3, s32 *, 0x40) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x58) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x44) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x5C) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x48) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x60) = 0;
        switch (M2C_FIELD(&lbl_802A2B60, u8 *, 0x140)) {
        case 0:
            M2C_FIELD(temp_r3, u32 *, 0x8C) = (u32) lbl_80386120;
            if ((u32) lbl_80386120 != 0U) {
                fn_8009F818((s32) M2C_FIELD(temp_r3, u32 *, 0x8C), 0);
                M2C_FIELD(temp_r3, s32 *, 0x90) = (s32) M2C_ERROR(/* Read from unset register $r3 */);
                fn_800A9104((u32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6));
                fn_8009F818((s32) M2C_FIELD(temp_r3, u32 *, 0x8C), 1);
                M2C_FIELD(temp_r3, s32 *, 0x64) = (s32) M2C_ERROR(/* Read from unset register $r3 */);
                fn_800B49DC(temp_r3, (u32) ((u8 *)&lbl_802496B0 + 0x6F4), lbl_803854B0, 0x19U);
                M2C_FIELD(temp_r3, s32 (**)(), 0x380) = (int (*)())(fn_800C1C14);
                M2C_FIELD(temp_r3, s32 (**)(), 0x384) = (int (*)())(fn_800C1C0C);
            }
            break;
        case 1:
            M2C_FIELD(temp_r3, u32 *, 0x8C) = (u32) lbl_80386120;
            if ((u32) lbl_80386120 != 0U) {
                fn_8009F818((s32) M2C_FIELD(temp_r3, u32 *, 0x8C), 0);
                M2C_FIELD(temp_r3, s32 *, 0x90) = (s32) M2C_ERROR(/* Read from unset register $r3 */);
                fn_800A9104((u32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6));
                fn_8009F818((s32) M2C_FIELD(temp_r3, u32 *, 0x8C), 1);
                M2C_FIELD(temp_r3, s32 *, 0x64) = (s32) M2C_ERROR(/* Read from unset register $r3 */);
                fn_800B49DC(temp_r3, (u32) ((u8 *)&lbl_802496B0 + 0x1BF4), lbl_803854B4, 0x1AU);
                M2C_FIELD(temp_r3, s32 (**)(), 0x380) = fn_800BFA18;
                M2C_FIELD(temp_r3, s32 (**)(), 0x384) = (int (*)())(fn_800BFA10);
            }
            break;
        case 2:
            M2C_FIELD(temp_r3, u32 *, 0x8C) = (u32) lbl_80386120;
            if ((u32) lbl_80386120 != 0U) {
                fn_8009F818((s32) M2C_FIELD(temp_r3, u32 *, 0x8C), 0);
                M2C_FIELD(temp_r3, s32 *, 0x90) = (s32) M2C_ERROR(/* Read from unset register $r3 */);
                fn_800A9104((u32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6));
                fn_8009F818((s32) M2C_FIELD(temp_r3, u32 *, 0x8C), 1);
                M2C_FIELD(temp_r3, s32 *, 0x64) = (s32) M2C_ERROR(/* Read from unset register $r3 */);
                fn_800B49DC(temp_r3, (u32) ((u8 *)&lbl_802496B0 + 0x2FF4), lbl_803854B8, 0x1BU);
                M2C_FIELD(temp_r3, s32 (**)(), 0x380) = (s32 (*)()) fn_800BD640;
                M2C_FIELD(temp_r3, s32 (**)(), 0x384) = (int (*)())(fn_800BD638);
            }
            break;
        case 3:
            M2C_FIELD(temp_r3, u32 *, 0x8C) = (u32) lbl_80386120;
            if ((u32) lbl_80386120 != 0U) {
                fn_8009F818((s32) M2C_FIELD(temp_r3, u32 *, 0x8C), 0);
                M2C_FIELD(temp_r3, s32 *, 0x90) = (s32) M2C_ERROR(/* Read from unset register $r3 */);
                fn_800A9104((u32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6));
                fn_8009F818((s32) M2C_FIELD(temp_r3, u32 *, 0x8C), 1);
                M2C_FIELD(temp_r3, s32 *, 0x64) = (s32) M2C_ERROR(/* Read from unset register $r3 */);
                fn_800B49DC(temp_r3, (u32) ((u8 *)&lbl_802496B0 + 0x4ED4), lbl_803854BC, 0x1CU);
                M2C_FIELD(temp_r3, s32 (**)(), 0x380) = (s32 (*)()) fn_800BB370;
                M2C_FIELD(temp_r3, s32 (**)(), 0x384) = (int (*)())(fn_800BB368);
            }
            break;
        case 4:
            M2C_FIELD(temp_r3, u32 *, 0x8C) = (u32) lbl_80386120;
            if ((u32) lbl_80386120 != 0U) {
                fn_8009F818((s32) M2C_FIELD(temp_r3, u32 *, 0x8C), 0);
                M2C_FIELD(temp_r3, s32 *, 0x90) = (s32) M2C_ERROR(/* Read from unset register $r3 */);
                fn_800A9104((u32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6));
                fn_8009F818((s32) M2C_FIELD(temp_r3, u32 *, 0x8C), 1);
                M2C_FIELD(temp_r3, s32 *, 0x64) = (s32) M2C_ERROR(/* Read from unset register $r3 */);
                fn_800B49DC(temp_r3, (u32) ((u8 *)&lbl_802496B0 + 0x6874), lbl_803854C0, 0x1DU);
                M2C_FIELD(temp_r3, s32 (**)(), 0x380) = (int (*)())(fn_800BB360);
                M2C_FIELD(temp_r3, s32 (**)(), 0x384) = (int (*)())(fn_800BB358);
            }
            break;
        case 5:
            M2C_FIELD(temp_r3, u32 *, 0x8C) = (u32) lbl_80386120;
            if ((u32) lbl_80386120 != 0U) {
                fn_8009F818((s32) M2C_FIELD(temp_r3, u32 *, 0x8C), 0);
                M2C_FIELD(temp_r3, s32 *, 0x90) = (s32) M2C_ERROR(/* Read from unset register $r3 */);
                fn_800A9104((u32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6));
                fn_8009F818((s32) M2C_FIELD(temp_r3, u32 *, 0x8C), 1);
                M2C_FIELD(temp_r3, s32 *, 0x64) = (s32) M2C_ERROR(/* Read from unset register $r3 */);
                fn_800B49DC(temp_r3, (u32) ((u8 *)&lbl_802496B0 + 0x7E74), lbl_803854C4, 0x17U);
                M2C_FIELD(temp_r3, s32 (**)(), 0x380) = (s32 (*)()) fn_800B8C50;
                M2C_FIELD(temp_r3, s32 (**)(), 0x384) = (int (*)())(fn_800B8C48);
            }
            break;
        case 6:
            M2C_FIELD(temp_r3, u32 *, 0x8C) = (u32) lbl_80386120;
            if ((u32) lbl_80386120 != 0U) {
                fn_8009F818((s32) M2C_FIELD(temp_r3, u32 *, 0x8C), 0);
                M2C_FIELD(temp_r3, s32 *, 0x90) = (s32) M2C_ERROR(/* Read from unset register $r3 */);
                fn_800A9104((u32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6));
                fn_8009F818((s32) M2C_FIELD(temp_r3, u32 *, 0x8C), 1);
                M2C_FIELD(temp_r3, s32 *, 0x64) = (s32) M2C_ERROR(/* Read from unset register $r3 */);
                fn_800B49DC(temp_r3, (u32) ((u8 *)&lbl_802496B0 + 0x9914), lbl_803854C8, 0x18U);
                M2C_FIELD(temp_r3, s32 (**)(), 0x380) = (s32 (*)()) fn_800B76E8;
                M2C_FIELD(temp_r3, s32 (**)(), 0x384) = (int (*)())(fn_800B76E0);
            }
            break;
        case 7:
            M2C_FIELD(temp_r3, u32 *, 0x8C) = (u32) lbl_80386120;
            if ((u32) lbl_80386120 != 0U) {
                fn_8009F818((s32) M2C_FIELD(temp_r3, u32 *, 0x8C), 0);
                M2C_FIELD(temp_r3, s32 *, 0x90) = (s32) M2C_ERROR(/* Read from unset register $r3 */);
                fn_800A9104((u32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6));
                fn_8009F818((s32) M2C_FIELD(temp_r3, u32 *, 0x8C), 1);
                M2C_FIELD(temp_r3, s32 *, 0x64) = (s32) M2C_ERROR(/* Read from unset register $r3 */);
                fn_800B49DC(temp_r3, (u32) ((u8 *)&lbl_802496B0 + 0xB674), lbl_803854CC, 0x1EU);
                M2C_FIELD(temp_r3, s32 (**)(), 0x380) = fn_800B624C;
                M2C_FIELD(temp_r3, s32 (**)(), 0x384) = (int (*)())(fn_800B6244);
            }
            break;
        case 8:
            M2C_FIELD(temp_r3, u32 *, 0x8C) = (u32) lbl_80386120;
            if ((u32) lbl_80386120 != 0U) {
                fn_8009F818((s32) M2C_FIELD(temp_r3, u32 *, 0x8C), 0);
                M2C_FIELD(temp_r3, s32 *, 0x90) = (s32) M2C_ERROR(/* Read from unset register $r3 */);
                fn_800A9104((u32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6));
                fn_8009F818((s32) M2C_FIELD(temp_r3, u32 *, 0x8C), 1);
                M2C_FIELD(temp_r3, s32 *, 0x64) = (s32) M2C_ERROR(/* Read from unset register $r3 */);
                fn_800B49DC(temp_r3, (u32) ((u8 *)&lbl_802496B0 + 0xCBF4), lbl_803854D0, 0x1FU);
                M2C_FIELD(temp_r3, s32 (**)(), 0x380) = fn_800B4BE8;
                M2C_FIELD(temp_r3, s32 (**)(), 0x384) = (int (*)())(fn_800B4BE0);
            }
            break;
        case 9:
            M2C_FIELD(temp_r3, u32 *, 0x8C) = (u32) lbl_80386120;
            if ((u32) lbl_80386120 != 0U) {
                fn_8009F818((s32) M2C_FIELD(temp_r3, u32 *, 0x8C), 0);
                M2C_FIELD(temp_r3, s32 *, 0x90) = (s32) M2C_ERROR(/* Read from unset register $r3 */);
                fn_800A9104((u32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6));
                fn_8009F818((s32) M2C_FIELD(temp_r3, u32 *, 0x8C), 1);
                M2C_FIELD(temp_r3, s32 *, 0x64) = (s32) M2C_ERROR(/* Read from unset register $r3 */);
                fn_800B49DC(temp_r3, (u32) ((u8 *)&lbl_802496B0 + 0xE814), lbl_803854D4, 0x20U);
                M2C_FIELD(temp_r3, s32 (**)(), 0x380) = (int (*)())(fn_800B4B6C);
                M2C_FIELD(temp_r3, s32 (**)(), 0x384) = (int (*)())(fn_800B4B64);
            }
            break;
        }
        if ((u32) M2C_FIELD(temp_r3, u32 *, 0x8C) == 0U) {
            fn_8003CFD0((u32) &lbl_802B2900, temp_r3);
            return 0U;
        }
        *((s32 *) &lbl_80386118) = temp_r3;
        goto block_30;
    }
block_30:
    return temp_r3;
}
