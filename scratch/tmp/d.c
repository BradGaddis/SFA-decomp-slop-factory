#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8025F260;
__declspec(section ".data") extern M2C_UNK lbl_8025F2CC;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_80385718;
extern s32 lbl_80385AF4;
extern f32 lbl_80385AF8;
extern const f32 lbl_8038A2E0;
extern const f32 lbl_8038A2E4;
extern const f32 lbl_8038A2E8;
extern const f32 lbl_8038A2EC;
extern const f32 lbl_8038A2F0;

extern f32 fn_8015ECE4();

typedef struct Entry50 {
    f32 unk00;
    f32 unk04;
    f32 unk08;
    u8 pad0C[0x24];
    s16 unk30;
    s16 unk32;
    s16 unk34;
    u8 pad36[0x1A];
    f32 tail[0];
} Entry50;

typedef struct Tri {
    s32 x;
    s32 y;
    s32 z;
} Tri;

u32 fn_8010E9A0(u32 arg0) {
    Tri sp;
    f32 temp_f31;
    f32 temp_f1;
    s32 temp_r3;
    s32 temp_r4;
    s32 temp_r7;

    temp_f1 = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xC4), f32 *, 0x38);
    M2C_FIELD(arg0, f32 *, 0x1CC) = temp_f1;
    M2C_FIELD(arg0, s32 *, 0x224) = 0;
    M2C_FIELD(arg0, s32 *, 0x220) = 0;
    M2C_FIELD(arg0, f32 *, 0x21C) = (f32) lbl_8038A2E4;
    temp_f31 = lbl_8038A2E0;
    M2C_FIELD(arg0, s32 *, 0x190) = (s32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0xC4), s32 *, 8) - 1);
    M2C_FIELD(arg0, u8 *, 0x1E0) = (u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0xC4), u8 *, 0x14);
    M2C_FIELD(arg0, u8 *, 0x1E1) = (u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0xC4), u8 *, 0x15);
    M2C_FIELD(arg0, s16 *, 0x292) = 1;
    M2C_FIELD(arg0, s16 *, 0x294) = 0;
    M2C_FIELD(arg0, f32 *, 0x230) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xC4), f32 *, 0x48);
    M2C_FIELD(arg0, f32 *, 0x234) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xC4), f32 *, 0x4C);
    M2C_FIELD(arg0, u8 *, 0x1E2) = (u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0xC4), u8 *, 0x16);
    M2C_FIELD(arg0, f32 *, 0x1E4) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xC4), f32 *, 0x24);
    M2C_FIELD(arg0, f32 *, 0x1E8) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xC4), f32 *, 0x28);
    M2C_FIELD(arg0, f32 *, 0x1EC) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xC4), f32 *, 0x2C);
    M2C_FIELD(arg0, s32 *, 0x1F0) = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xC4), s16 *, 0x40);
    M2C_FIELD(arg0, s32 *, 0x1F4) = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xC4), s16 *, 0x42);
    M2C_FIELD(arg0, s32 *, 0x1F8) = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xC4), s16 *, 0x44);
    M2C_FIELD(arg0, s32 *, 0x200) = (s32) ((s32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0xC4), s16 *, 0x30) * 0x3C) / (s32) lbl_80385AF4);
    M2C_FIELD(arg0, s32 *, 0x204) = (s32) ((s32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0xC4), s16 *, 0x32) * 0x3C) / (s32) lbl_80385AF4);
    M2C_FIELD(arg0, s32 *, 0x208) = (s32) ((s32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0xC4), s16 *, 0x34) * 0x3C) / (s32) lbl_80385AF4);
    M2C_FIELD(arg0, f32 *, 0x1DC) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xC4), f32 *, 0x3C);
    M2C_FIELD(arg0, s32 *, 0x194) = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xC4), s32 *, 0xC);
    M2C_FIELD(arg0, s32 *, 0x20C) = 0;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x194) >= (s32) M2C_FIELD(arg0, s32 *, 0x190)) {
        M2C_FIELD(arg0, s32 *, 0x194) = 0;
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) == 4) {
        M2C_FIELD(arg0, s32 *, 0x238) = (s32) ((u32 *) &lbl_8025F260)[M2C_FIELD(M2C_FIELD(arg0, void **, 0xC4), s32 *, 0x6C)];
        M2C_FIELD(arg0, s32 *, 0x23C) = (s32) ((u32 *) &lbl_8025F2CC)[M2C_FIELD(M2C_FIELD(arg0, void **, 0xC4), s32 *, 0x78)];
        M2C_FIELD(arg0, s32 *, 0x240) = (s32) ((u32 *) &lbl_80385718)[M2C_FIELD(M2C_FIELD(arg0, void **, 0xC4), s32 *, 0x7C)];
    } else {
        M2C_FIELD(arg0, s32 *, 0x238) = (s32) ((u32 *) &lbl_8025F260)[M2C_FIELD(M2C_FIELD(arg0, void **, 0xC4), s32 *, 0x58)];
        M2C_FIELD(arg0, s32 *, 0x23C) = (s32) ((u32 *) &lbl_8025F2CC)[M2C_FIELD(M2C_FIELD(arg0, void **, 0xC4), s32 *, 0x64)];
        M2C_FIELD(arg0, s32 *, 0x240) = (s32) ((u32 *) &lbl_80385718)[M2C_FIELD(M2C_FIELD(arg0, void **, 0xC4), s32 *, 0x68)];
    }
    M2C_FIELD(arg0, f32 *, 0x1A0) = M2C_FIELD(arg0, Entry50 **, 0xC8)[M2C_FIELD(arg0, s32 *, 0x194)].unk00;
    M2C_FIELD(arg0, f32 *, 0x1A4) = M2C_FIELD(arg0, Entry50 **, 0xC8)[M2C_FIELD(arg0, s32 *, 0x194)].unk04;
    M2C_FIELD(arg0, f32 *, 0x1A8) = M2C_FIELD(arg0, Entry50 **, 0xC8)[M2C_FIELD(arg0, s32 *, 0x194)].unk08;
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x1A0);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x1A4);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x1A8);
    temp_r4 = M2C_FIELD(arg0, s32 *, 0x194);
    if ((s32) (temp_r4 + 1) < (s32) M2C_FIELD(arg0, s32 *, 0x190)) {
        M2C_FIELD(arg0, f32 *, 0x1B0) = M2C_FIELD(arg0, Entry50 **, 0xC8)[temp_r4].tail[0];
        M2C_FIELD(arg0, f32 *, 0x1B4) = M2C_FIELD(arg0, Entry50 **, 0xC8)[M2C_FIELD(arg0, s32 *, 0x194)].tail[1];
        M2C_FIELD(arg0, f32 *, 0x1B8) = M2C_FIELD(arg0, Entry50 **, 0xC8)[M2C_FIELD(arg0, s32 *, 0x194)].tail[2];
    } else {
        M2C_FIELD(arg0, f32 *, 0x1B0) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xC8), f32 *, 0);
        M2C_FIELD(arg0, f32 *, 0x1B4) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xC8), f32 *, 4);
        M2C_FIELD(arg0, f32 *, 0x1B8) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xC8), f32 *, 8);
    }
    M2C_FIELD(arg0, s32 *, 0x210) = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xC4), s16 *, 0x40);
    M2C_FIELD(arg0, s32 *, 0x214) = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xC4), s16 *, 0x42);
    M2C_FIELD(arg0, s32 *, 0x218) = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0xC4), s16 *, 0x44);
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) M2C_FIELD(arg0, s32 *, 0x210);
    M2C_FIELD(arg0, s32 *, 0x94) = (s32) M2C_FIELD(arg0, s32 *, 0x214);
    M2C_FIELD(arg0, s32 *, 0x98) = (s32) M2C_FIELD(arg0, s32 *, 0x218);
    M2C_FIELD(arg0, s32 *, 0x1D0) = (s32) M2C_FIELD(arg0, Entry50 **, 0xC8)[M2C_FIELD(arg0, s32 *, 0x194)].unk30;
    M2C_FIELD(arg0, s32 *, 0x1D4) = (s32) M2C_FIELD(arg0, Entry50 **, 0xC8)[M2C_FIELD(arg0, s32 *, 0x194)].unk32;
    M2C_FIELD(arg0, s32 *, 0x1D8) = (s32) M2C_FIELD(arg0, Entry50 **, 0xC8)[M2C_FIELD(arg0, s32 *, 0x194)].unk34;
    fn_8015D1C4();
    fn_8015D840((f32) M2C_FIELD(arg0, f32 *, 0x80), (f32) M2C_FIELD(arg0, f32 *, 0x84),
                (f32) M2C_FIELD(arg0, f32 *, 0x88));
    sp.x = M2C_FIELD(arg0, s32 *, 0x90);
    sp.y = M2C_FIELD(arg0, s32 *, 0x94);
    sp.z = M2C_FIELD(arg0, s32 *, 0x98);
    fn_800FB840(&sp);
    fn_8015D25C(arg0 + 0x40);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x23C) != 0) {
        fn_800159AC(arg0 + 0xD0, arg0 + 0x40);
        fn_80067D2C((u32) M2C_FIELD(arg0, s32 *, 0x23C), arg0, 0U, arg0 + 0xD0, 0x17FFU);
    }
    fn_8015E8A8(arg0 + 0x1C0, arg0 + 0x1B0, arg0 + 0x1A0);
    temp_r7 = (s32) ((temp_f31 + fn_8015ECE4(arg0 + 0x1C0)) /
                     (((lbl_8038A2E8 * M2C_FIELD(arg0, f32 *, 0x1CC)) / lbl_8038A2EC) / lbl_80385AF8));
    M2C_FIELD(arg0, s32 *, 0x228) = temp_r7;
    M2C_FIELD(arg0, s32 *, 0x22C) = 0;
    temp_r3 = fn_800911D4(0x7DU, arg0 + 0x80, 0U, 0U, (u32) temp_r7, lbl_8038A2F0, lbl_8038A2E0);
    M2C_FIELD(arg0, s16 *, 0x290) = (s16) temp_r3;
    return temp_r3;
}
