#include "types.h"

extern u8 lbl_6_rodata_AA8[];
extern u8 lbl_6_rodata_AB0[];
extern u8 lbl_6_rodata_AB8[];
extern u8 lbl_6_rodata_AC0[];
extern u8 lbl_6_rodata_AC8[];
extern u8 lbl_6_rodata_AD4[];
extern u8 lbl_6_rodata_AE0[];
extern u8 lbl_6_rodata_AEC[];
extern u8 lbl_6_rodata_AF8[];
extern u8 lbl_6_rodata_B04[];
extern u8 lbl_6_rodata_B10[];
extern u8 lbl_6_rodata_B1C[];
extern u8 lbl_6_rodata_B28[];
extern u8 lbl_6_rodata_B34[];
extern u8 lbl_6_rodata_B40[];
extern u8 lbl_6_rodata_B4C[];
extern u8 lbl_6_rodata_B58[];
extern u8 lbl_6_rodata_B64[];
extern u8 lbl_6_rodata_B70[];
extern u8 lbl_6_rodata_B7C[];
extern u8 lbl_6_rodata_B88[];
extern u8 lbl_6_rodata_B94[];

extern const f32 lbl_6_rodata_A00;
extern const f32 lbl_6_rodata_AD0;

extern void fn_6_C108(s32, s32, u8 *);
extern u64 fn_6_C1B8(s32, s32, s32, u8 *);
extern void fn_6_C3CC(s32, s32, s32, s32, s32, u8 *);

extern void fn_800A7134(f32, f32, f32, f32);
extern void fn_800A70F4(f32, f32);
extern void fn_800A8DF0(f32, f32);
extern void fn_800A8E04(f32, f32, f32, f32);

void fn_6_12A04(u8 *p) {
    switch (*(u8 *) (p + 0x50)) {
    case 0x80:
        fn_800A7134(lbl_6_rodata_A00, lbl_6_rodata_A00, lbl_6_rodata_A00,
                    *(f32 *) (p + 0xB8));
        fn_6_C1B8(0, 9, 0x280, lbl_6_rodata_AA8);
        fn_800A7134(lbl_6_rodata_A00, lbl_6_rodata_A00, lbl_6_rodata_A00,
                    lbl_6_rodata_A00);
        switch (*(s8 *) (p + 0x15C)) {
        case 0:
            fn_6_C108(0x16, 0x151, lbl_6_rodata_AB0);
            return;
        case 1:
            fn_6_C108(0x20, 0x165, lbl_6_rodata_AB8);
            return;
        case 2:
            fn_6_C108(0x16, 0x151, lbl_6_rodata_AC0);
            return;
        }
        break;
    case 0x83:
    case 0x85:
        fn_800A8E04(lbl_6_rodata_A00, lbl_6_rodata_A00, lbl_6_rodata_A00,
                    *(f32 *) (p + 0xB8));
        fn_800A7134(lbl_6_rodata_A00, lbl_6_rodata_A00, lbl_6_rodata_A00,
                    *(f32 *) (p + 0xB8));
        fn_6_C1B8(0, 9, 0x280, lbl_6_rodata_AC8);
        fn_800A8E04(lbl_6_rodata_A00, lbl_6_rodata_A00, lbl_6_rodata_A00,
                    lbl_6_rodata_A00);
        fn_800A7134(lbl_6_rodata_A00, lbl_6_rodata_A00, lbl_6_rodata_A00,
                    lbl_6_rodata_A00);
        fn_800A8DF0(lbl_6_rodata_AD0, lbl_6_rodata_A00);
        fn_800A70F4(lbl_6_rodata_AD0, lbl_6_rodata_A00);
        fn_6_C3CC(0x23, 0x74, 0, 0, -1, lbl_6_rodata_AD4);
        fn_6_C3CC(0x21, 0x8C, 0x9E, 0, -1, lbl_6_rodata_AE0);
        fn_6_C3CC(0x1CD, 0x65, 0, 0, -1, lbl_6_rodata_AEC);
        fn_6_C3CC(0x1CB, 0x7D, 0x5E, 0, -1, lbl_6_rodata_AF8);
        fn_6_C3CC(0x13A, 0x13B, 0, 0, -1, lbl_6_rodata_B04);
        fn_6_C3CC(0x138, 0x153, 0x5E, 0, -1, lbl_6_rodata_B10);
        fn_6_C3CC(0x1EA, 0xAA, 0, 0, -1, lbl_6_rodata_B1C);
        fn_6_C3CC(0x1E8, 0xC2, 0x5E, 0, -1, lbl_6_rodata_B28);
        switch (*(s8 *) (p + 0x15C)) {
        case 0:
            fn_6_C3CC(0x1DB, 0xEA, 0, 0, -1, lbl_6_rodata_B34);
            fn_6_C3CC(0x1D9, 0x102, 0x5E, 0, -1, lbl_6_rodata_B40);
            fn_6_C3CC(0x1C3, 0x12D, 0, 0, -1, lbl_6_rodata_B4C);
            fn_6_C3CC(0x1C1, 0x145, 0x76, 0, -1, lbl_6_rodata_B40);
            fn_6_C3CC(0x2D, 0x137, 0, 0, -1, lbl_6_rodata_B58);
            fn_6_C3CC(0x2B, 0x14F, 0x5E, 0, -1, lbl_6_rodata_B64);
            break;
        case 1:
            fn_6_C3CC(0x1DB, 0xEA, 0, 0, -1, lbl_6_rodata_B34);
            fn_6_C3CC(0x1D9, 0x102, 0x5E, 0, -1, lbl_6_rodata_B70);
            fn_6_C3CC(0x1C3, 0x12D, 0, 0, -1, lbl_6_rodata_B4C);
            fn_6_C3CC(0x1C1, 0x145, 0x5E, 0, -1, lbl_6_rodata_B7C);
            fn_6_C3CC(0x2D, 0x137, 0, 0, -1, lbl_6_rodata_B58);
            fn_6_C3CC(0x2B, 0x14F, 0x5E, 0, -1, lbl_6_rodata_B64);
            break;
        case 2:
            fn_6_C3CC(0x1DB, 0xEA, 0, 0, -1, lbl_6_rodata_B34);
            fn_6_C3CC(0x1D9, 0x102, 0x5E, 0, -1, lbl_6_rodata_B88);
            fn_6_C3CC(0x1C3, 0x12D, 0, 0, -1, lbl_6_rodata_B4C);
            fn_6_C3CC(0x1C1, 0x145, 0x5E, 0, -1, lbl_6_rodata_B94);
            fn_6_C3CC(0x2D, 0x137, 0, 0, -1, lbl_6_rodata_B58);
            fn_6_C3CC(0x2B, 0x14F, 0x5E, 0, -1, lbl_6_rodata_B64);
            break;
        }
        fn_800A8DF0(lbl_6_rodata_A00, lbl_6_rodata_A00);
        fn_800A70F4(lbl_6_rodata_A00, lbl_6_rodata_A00);
        break;
    }
}
