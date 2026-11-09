#include "types.h"
typedef struct { f32 a, b, c, d; } V4;
typedef struct {
    s32 unk0; u32 unk4; s32 unk8; s32 unkC;
    u8 unk10; u8 unk11; s16 unk12; s16 unk14; s16 unk16;
    u8 pad18[4]; u8 unk1C; u8 pad1D[3];
} Node;
typedef struct { u32 unk0; s32 unk4; s16 unk8; s16 unkA; s16 unkC; u8 padE[4]; u8 unk12; s8 unk13; } N14;
extern u32 fn_800355F8();
extern u32 fn_80123E80(void);

extern void fn_80036148();
__declspec(section ".data") extern M2C_UNK lbl_8020A368;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B25B0;
__declspec(section ".data") extern M2C_UNK lbl_802B27B0;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385AF8;
extern s32 lbl_80385D00;
extern const f32 lbl_8038736C;
extern const f32 lbl_80387370;
extern const f32 lbl_80387380;
extern const f32 lbl_80387384;
extern const f32 lbl_80387388;
extern const f32 lbl_8038738C;
extern const f32 lbl_80387390;

u32 fn_800369CC(u32 arg0) {
    N14 *p1;
    Node *p2;
    f32 temp_f0;
    f32 temp_f0_2;
    s32 var_ctr;
    s32 var_ctr_2;
    u32 var_r3;
    u32 obj;

    obj = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x400U);
    if (obj != 0) {
        p1 = (N14 *) &lbl_802B27B0;
        temp_f0 = lbl_8038736C * -lbl_80385AF8;
        for (var_ctr = 0; var_ctr < 16; var_ctr++) {
            p1[var_ctr].unk0 = 0;
            p1[var_ctr].unk4 = 0;
            p1[var_ctr].unk8 = (s16) temp_f0;
            p1[var_ctr].unkC = 0;
            p1[var_ctr].unkA = 0;
            p1[var_ctr].unk12 = 0xFF;
            p1[var_ctr].unk13 = 0;
        }
        M2C_FIELD(obj, M2C_UNK **, 0x20) = (int *)(&fn_80036148);
        M2C_FIELD(obj, u32 (**)(u32, f32, f32, f32, f32, f32), 0x2C) = (unsigned int (*)(unsigned int, float, float, float, float, float))(fn_800355F8);
        M2C_FIELD(obj, u16 *, 6) = (u16) (M2C_FIELD(obj, u16 *, 6) | 1);
        lbl_80385D00 = M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 0;
        M2C_FIELD(obj, f32 *, 0x40) = (f32) lbl_80387370;
        M2C_FIELD(obj, f32 *, 0x44) = (f32) lbl_80387370;
        M2C_FIELD(obj, f32 *, 0x48) = (f32) lbl_80387380;
        M2C_FIELD(obj, f32 *, 0x50) = (f32) lbl_80387370;
        M2C_FIELD(obj, f32 *, 0x54) = (f32) lbl_80387370;
        if ((u32) ((fn_80123E80() >> 0x1FU) ^ 1) != 0) {
            M2C_FIELD(obj, f32 *, 0x58) = (f32) lbl_80387384;
            M2C_FIELD(obj, f32 *, 0x5C) = (f32) lbl_80387388;
        } else if ((s32) lbl_80385D00 == 0) {
            M2C_FIELD(obj, f32 *, 0x58) = (f32) lbl_8038738C;
            M2C_FIELD(obj, f32 *, 0x5C) = (f32) lbl_80387390;
        } else {
            M2C_FIELD(obj, f32 *, 0x58) = (f32) lbl_80387390;
            M2C_FIELD(obj, f32 *, 0x5C) = (f32) lbl_80387388;
        }
        M2C_FIELD(obj, f32 *, 0x60) = (f32) lbl_80387380;
        M2C_FIELD(obj, f32 *, 0x64) = (f32) lbl_80387380;
        M2C_FIELD(obj, s32 *, 0x68) = 0;
        M2C_FIELD(obj, s32 *, 0x6C) = 5;
        {
            V4 v;
            v = *(V4 *) &lbl_8020A368;
            M2C_FIELD(obj, f32 *, 0x70) = v.a;
            M2C_FIELD(obj, f32 *, 0x74) = v.b;
            M2C_FIELD(obj, f32 *, 0x78) = v.c;
            M2C_FIELD(obj, f32 *, 0x7C) = v.d;
        }
        M2C_FIELD(obj, s32 *, 0x80) = 0x01000104;
        if ((u32) ((fn_80123E80() >> 0x1FU) ^ 1) != 0) {
            M2C_FIELD(obj, s32 *, 0x84) = 0x10003305;
        } else if ((s32) lbl_80385D00 == 0) {
            M2C_FIELD(obj, s32 *, 0x84) = 0x100030A3;
        } else {
            M2C_FIELD(obj, s32 *, 0x84) = 0x100030A6;
        }
        p2 = (Node *) &lbl_802B25B0;
        var_r3 = 6;
        temp_f0_2 = lbl_8038736C * -lbl_80385AF8;
        for (var_ctr_2 = 0; var_ctr_2 < 16; var_ctr_2++) {
            p2[var_ctr_2].unk4 = 0; p2[var_ctr_2].unk0 = 0; p2[var_ctr_2].unkC = 0; p2[var_ctr_2].unk8 = 0;
            p2[var_ctr_2].unk12 = (s16) temp_f0_2; p2[var_ctr_2].unk16 = 0; p2[var_ctr_2].unk14 = 0;
            p2[var_ctr_2].unk10 = 6; p2[var_ctr_2].unk11 = 6; p2[var_ctr_2].unk1C = 0;
        }
    }
    return var_r3;
}
