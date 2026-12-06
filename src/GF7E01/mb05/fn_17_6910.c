#include "types.h"

extern void fn_8002010C();
extern s32 fn_8003D1D4();
extern void fn_8003CE84();
extern void fn_8003CFD0();
extern s32 fn_80067D2C();
extern void fn_8003D75C();
extern void fn_800950A4();
extern void fn_80094D18();
extern void fn_17_85E8();
extern void fn_17_6B38();
extern void fn_17_6B84();
extern void fn_17_B4B4();
extern void fn_17_B500();
extern void fn_17_B548();
extern u8 lbl_802B2900;
extern u8 lbl_17_data_E8;
extern u8 lbl_80385418[];
extern u8 lbl_80232E38[];

typedef struct S_bit {
    u8 b7 : 1;
    u8 rest : 7;
} S_bit;

void fn_17_6910(s32 arg0, s32 arg1) {
    u8 *ent;
    u8 *base;
    u8 *ent2;

    ent = (u8 *) fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x2E0);
    if (ent != NULL) {
        fn_8002010C(ent, 4, 0);
        *(u16 *)(ent + 0xE4) = 0;
        *(void **)(ent + 0xC4) = (void *) &fn_17_B500;
        *(void **)(ent + 0x24) = (void *) fn_8003D75C;
        *(void **)(ent + 0x2C) = (void *) &fn_17_B4B4;
        base = (u8 *) &lbl_17_data_E8;
        if (*(s32 *)(base + 0xC8) >= 0) {
            *(s32 *)(ent + 0xA8) = *(s32 *)(base + 0xC8);
        } else {
            *(s32 *)(ent + 0xA8) = 0;
            *(void **)(ent + 0x2C) = NULL;
            *(u16 *)(ent + 6) = *(u16 *)(ent + 6) & 0xFFFE;
        }
        *(f32 *)(ent + 0x80) = *(f32 *)(base + 0xD0);
        *(f32 *)(ent + 0x84) = *(f32 *)(base + 0xD4);
        *(f32 *)(ent + 0x88) = *(f32 *)(base + 0xD8);
        *(s32 *)(ent + 0x98) = 0;
        *(s32 *)(ent + 0x94) = 0;
        *(s32 *)(ent + 0x90) = 0;
        ((S_bit *)(ent + 0xB0))->b7 = 1;
        if (*(s32 *)(base + 0xCC) >= 0) {
            *(u16 *)(ent + 0xDC) = fn_80067D2C((u32) *(s32 *)(base + 0xCC), ent, 0, ent + 0x40, 0x1801);
            *(u16 *)(ent + 0xC8) = *(u16 *)(ent + 0xC8) | 0x2000;
            *(void **)(ent + 0x28) = (void *) &fn_17_B548;
        }
        *(u8 *)(ent + 0xCC) = 7;
    }
    if (ent != NULL) {
        ent2 = (u8 *) fn_8003D1D4((s32) &lbl_802B2900, (s32) ent, -1, 0x1B8);
        if (ent2 != NULL) {
            *(u32 *)(ent + 0x100) = *(u32 *)(*(u32 *)(arg0 + 0x10) + 0x10);
            *(s32 *)(ent + 0x104) = *(s32 *)(*(u32 *)(ent + 0x100) + 0xC8);
            *(s32 *)(ent + 0x108) = 0;
            *(s32 *)(ent + 0x10C) = arg1;
            *(u32 *)(ent + 0x110) = (u32) ent2;
            fn_800950A4(ent + 0x114, *(u32 *)(ent + 0x110) + 0x38, (void *) &lbl_80385418[8], (void *) &lbl_80232E38[0xCF0]);
            *(s32 *)(ent + 0x2B8) = 1;
            fn_80094D18(ent + 0x114, *(s32 *)(ent + 0x2B8));
            *(u8 *)(ent + 0x2D0) = 0;
            *(u8 *)(ent + 0x2D2) = 0;
            *(void **)(ent + 0x20) = (void *) &fn_17_6B84;
            *(void **)(ent + 0x2C) = (void *) &fn_17_6B38;
            *(void **)(ent + 0x28) = NULL;
            fn_17_85E8(ent, arg1);
            *(s32 *)(ent + 0x34) = 0;
            *(s32 *)(ent + 0x108) = 0;
            return;
        }
        fn_8003CE84((u32) &lbl_802B2900, ent);
        fn_8003CFD0((u32) &lbl_802B2900, ent);
    }
}
