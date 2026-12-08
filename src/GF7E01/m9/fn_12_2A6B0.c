#include "types.h"

extern M2C_UNK fn_80011CCC();
extern void fn_12_1FAD8();
extern void fn_12_212A0();
extern void fn_12_212F0();
extern void fn_12_21510();
extern void fn_12_2153C();
__declspec(section ".data") extern s16 lbl_12_bss_2E0;
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_CB0;
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_CE0;
__declspec(section ".data") extern const f32 lbl_12_rodata_D58;
__declspec(section ".data") extern f32 lbl_12_rodata_D80;
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_F2C;
extern M2C_UNK lbl_802B2900;
extern void *lbl_80385F90;
extern M2C_UNK lbl_80386170;

typedef struct {
    u32 w[12];
} Blob48;

typedef struct {
    u16 w[12];
} Blob24;

u32 fn_12_2A6B0(s32 arg0, void *arg1, void *arg2, void *arg3) {
    u32 sp8;
    u32 spC;
    u8 sp10[8];
    Blob24 b;
    Blob48 a;
    s32 i;
    u32 temp_r3;

    temp_r3 = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x400);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, s16 *, 0xE) = 0x1D0;
        fn_8002010C(temp_r3, 4U, 0xC8U);
        M2C_FIELD(temp_r3, s16 *, 0xDE) = 0x1D4C;
        M2C_FIELD(temp_r3, s16 *, 0x194) = M2C_FIELD(temp_r3, s16 *, 0xDE);
        M2C_FIELD(temp_r3, s16 *, 0x1AA) = M2C_FIELD(temp_r3, s16 *, 0xDE) - 0x9C4;
        M2C_FIELD(temp_r3, f32 *, 0x198) = (f32) M2C_FIELD(temp_r3, s16 *, 0xDE);
        M2C_FIELD(temp_r3, s16 *, 0xE4) = 0x15;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x1C) = &lbl_12_rodata_F2C;
        M2C_FIELD(temp_r3, u16 *, 0xC8) = 0xC820;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_12_2153C);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x24) = (int *) (&fn_12_21510);
        M2C_FIELD(temp_r3, u16 *, 6) = M2C_FIELD(temp_r3, u16 *, 6) | 1;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_12_212F0);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *) (&fn_12_212A0);
        M2C_FIELD(temp_r3, M2C_UNK **, 0xC4) = (int *) (&fn_12_1FAD8);
        M2C_FIELD(temp_r3, f32 *, 0x100) = (f32) M2C_FIELD(arg1, f32 *, 0);
        M2C_FIELD(temp_r3, f32 *, 0x104) = (f32) M2C_FIELD(arg1, f32 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0x108) = (f32) M2C_FIELD(arg1, f32 *, 8);
        M2C_FIELD(temp_r3, f32 *, 0x124) = (f32) M2C_FIELD(arg1, f32 *, 0);
        M2C_FIELD(temp_r3, f32 *, 0x128) = (f32) M2C_FIELD(arg1, f32 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0x12C) = (f32) M2C_FIELD(arg1, f32 *, 8);
        M2C_FIELD(temp_r3, f32 *, 0x118) = (f32) M2C_FIELD(arg2, f32 *, 0);
        M2C_FIELD(temp_r3, f32 *, 0x11C) = (f32) M2C_FIELD(arg2, f32 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0x120) = (f32) M2C_FIELD(arg2, f32 *, 8);
        M2C_FIELD(temp_r3, s16 *, 0x130) = M2C_FIELD(arg3, s16 *, 0);
        M2C_FIELD(temp_r3, s16 *, 0x132) = M2C_FIELD(arg3, s16 *, 2);
        M2C_FIELD(temp_r3, s16 *, 0x134) = M2C_FIELD(arg3, s16 *, 4);
        M2C_FIELD(temp_r3, s16 *, 0x13C) = M2C_FIELD(arg3, s16 *, 0);
        M2C_FIELD(temp_r3, s16 *, 0x13E) = M2C_FIELD(arg3, s16 *, 2);
        M2C_FIELD(temp_r3, s16 *, 0x140) = M2C_FIELD(arg3, s16 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0x10C) = (f32) lbl_12_rodata_D58;
        M2C_FIELD(temp_r3, f32 *, 0x110) = (f32) lbl_12_rodata_D58;
        M2C_FIELD(temp_r3, f32 *, 0x114) = (f32) lbl_12_rodata_D58;
        M2C_FIELD(temp_r3, s16 *, 0x136) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x138) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x13A) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x18C) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x18E) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x190) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x174) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x176) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x178) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x17A) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x17C) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x17E) = 0;
        fn_800139B8(temp_r3 + 0x144, temp_r3 + 0x130, 0, temp_r3 + 0x100);
        M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(temp_r3, f32 *, 0x100);
        M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(temp_r3, f32 *, 0x104);
        M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(temp_r3, f32 *, 0x108);
        M2C_FIELD(temp_r3, s32 *, 0x90) = (s32) M2C_FIELD(temp_r3, s16 *, 0x130);
        M2C_FIELD(temp_r3, s32 *, 0x94) = (s32) M2C_FIELD(temp_r3, s16 *, 0x132);
        M2C_FIELD(temp_r3, s32 *, 0x98) = (s32) M2C_FIELD(temp_r3, s16 *, 0x134);
        fn_80011CCC(temp_r3 + 0x40, temp_r3 + 0x144);
        M2C_FIELD(temp_r3, s16 *, 0x192) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x19C) = 0x7800;
        M2C_FIELD(temp_r3, s32 *, 0x1A0) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x1A4) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x1B0) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x1AC) = 0;
        M2C_FIELD(temp_r3, f32 *, 0x180) = (f32) lbl_12_rodata_D58;
        M2C_FIELD(temp_r3, f32 *, 0x184) = (f32) lbl_12_rodata_D58;
        M2C_FIELD(temp_r3, s8 *, 0x188) = 0;
        M2C_FIELD(temp_r3, s8 *, 0x189) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x18A) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x1AE) = 1;
        M2C_FIELD(temp_r3, s16 *, 0x1CC) = -1;
        M2C_FIELD(temp_r3, s16 *, 0x1CE) = -1;
        i = 0;
        do {
            M2C_FIELD(temp_r3 + i * 2, s16 *, 0x1B4) = (s16) (fn_80015AFC(4) << 8);
            i++;
        } while (i < 4);
        a = *(Blob48 *) &lbl_12_rodata_CB0;
        b = *(Blob24 *) &lbl_12_rodata_CE0;
        i = 0;
        do {
            fn_800D335C(sp10, &lbl_80386170, temp_r3, 0x26DU, &a.w[i * 3], &b.w[i * 3], 4U, 1U, lbl_12_rodata_D80);
            sp8 = M2C_FIELD(&lbl_80386170, u32 *, 0);
            spC = M2C_FIELD(&lbl_80386170, u32 *, 4);
            fn_800D2EF8(&sp8, temp_r3 + 0x40);
            i++;
        } while (i < 4);
        lbl_12_bss_2E0 = 0;
    }
    if (lbl_80385F90 != NULL) {
        M2C_FIELD(lbl_80385F90, s8 *, 0x38) = 1;
    }
    return temp_r3;
}