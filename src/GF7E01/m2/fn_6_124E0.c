typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

extern u8 lbl_6_rodata_9F4[];
extern u8 lbl_6_rodata_9F8[];
extern u8 lbl_6_rodata_9FC[];
extern u8 lbl_6_rodata_A00[];
extern u8 lbl_6_rodata_A04[];
extern u8 lbl_6_rodata_A08[];
extern u8 lbl_6_rodata_A0C[];
extern u8 lbl_6_rodata_A10[];
extern u8 lbl_6_rodata_A18[];
extern u8 lbl_6_rodata_A20[];
extern u8 lbl_6_rodata_A28[];
extern u8 lbl_6_rodata_A30[];
extern u8 lbl_6_rodata_A34[];
extern u8 lbl_6_rodata_A38[];
extern u8 lbl_6_rodata_A3C[];
extern u8 lbl_6_rodata_A40[];
extern u8 lbl_6_rodata_A48[];
extern u8 lbl_6_rodata_A50[];
extern u8 lbl_6_rodata_A58[];
extern u8 lbl_6_rodata_A60[];
extern u8 lbl_6_rodata_A68[];
extern u8 lbl_6_rodata_A6C[];
extern u8 lbl_6_rodata_A74[];
extern u8 lbl_6_rodata_A7C[];
extern u8 lbl_6_rodata_A84[];
extern u8 lbl_6_rodata_A8C[];
extern u8 lbl_6_rodata_A94[];

extern void fn_801775E4(void);
extern void fn_80177604(void);
extern void fn_8017703C(f32, f32, f32, f32, f32, f32);
extern void fn_80180218(s32, f32, f32, f32);
extern void fn_800A7134(f32, f32, f32, f32);
extern void fn_800A0FF0(s32, s32, s32, u8 *, f32, f32, f32, f32);
extern s32 fn_6_C1B8(s32, s32, s32, u8 *);
extern s32 fn_6_C2B8(s32, s32, s32, s32, u8 *);
extern s32 fn_6_C108(s32, s32, u8 *);
extern void fn_6_12A04(u8 *);
extern void fn_6_12F44(u8 *);
extern void fn_6_13858(u8 *);
extern void fn_6_13F84(u8 *);
extern void fn_6_144B0(u8 *);
extern void fn_6_14AB4(u8 *);
extern void fn_6_150DC(u8 *);

void fn_6_124E0(u8 *self)
{
    f32 x;
    s32 off;

    off = *(s32 *) (self + 0x98) * 0x10;
    *((u8 *) (u8 *) *(u32 *) (*(u32 *) (self + 0x1d4) + 0x10) + off + 8) = 1;
    if (*(s32 *) (self + 0x88) != 1 && *(u8 *) (self + 0x50) != 0x80
        && *(u8 *) (self + 0x50) != 0x6b) {
        return;
    }
    fn_801775E4();
    fn_8017703C(*(f32 *) lbl_6_rodata_9F4, *(f32 *) lbl_6_rodata_9F4,
                *(f32 *) lbl_6_rodata_9F8, *(f32 *) lbl_6_rodata_9FC,
                *(f32 *) lbl_6_rodata_9F4, *(f32 *) lbl_6_rodata_A00);
    fn_80180218(0x2000, *(f32 *) lbl_6_rodata_A04, *(f32 *) lbl_6_rodata_A08,
                *(f32 *) lbl_6_rodata_A0C);
    switch (*(u8 *) (self + 0x50)) {
    case 0x64:
        fn_800A7134(*(f32 *) lbl_6_rodata_A00, *(f32 *) lbl_6_rodata_A00,
                    *(f32 *) lbl_6_rodata_A00, *(f32 *) (self + 0xb8));
        fn_6_C1B8(0, 9, 0x280, lbl_6_rodata_A10);
        fn_800A7134(*(f32 *) lbl_6_rodata_A00, *(f32 *) lbl_6_rodata_A00,
                    *(f32 *) lbl_6_rodata_A00, *(f32 *) lbl_6_rodata_A00);
        switch (*(u8 *) (self + 0x50)) {
        case 0x64:
            fn_6_C1B8(0, 0x81, 0x280, lbl_6_rodata_A18);
            fn_6_C1B8(0, 0xae, 0x280, lbl_6_rodata_A20);
            fn_6_C1B8(0, 0xdb, 0x280, lbl_6_rodata_A28);
            x = *(f32 *) lbl_6_rodata_A34 * (f32) *(s8 *) (self + 0x14c)
                + *(f32 *) lbl_6_rodata_A30;
            fn_800A0FF0(0x10020090, 0xb4, (s32) (x - *(f32 *) lbl_6_rodata_A38),
                        lbl_6_rodata_A38,
                        *(f32 *) (self + 0xb4), *(f32 *) lbl_6_rodata_A3C,
                        *(f32 *) lbl_6_rodata_A00, x);
            switch (*(s8 *) (self + 0x14c)) {
            case 0:
                fn_6_C2B8(0x20, 0x15a, 0, 2, lbl_6_rodata_A40);
                break;
            case 1:
                fn_6_C2B8(0x20, 0x15a, 0, 2, lbl_6_rodata_A48);
                break;
            case 2:
                fn_6_C2B8(0x20, 0x15a, 0, 2, lbl_6_rodata_A50);
                break;
            }
        }
        break;
    case 0x66:
    case 0x67:
        fn_6_150DC(self);
        break;
    case 0x6a:
        fn_800A7134(*(f32 *) lbl_6_rodata_A00, *(f32 *) lbl_6_rodata_A00,
                    *(f32 *) lbl_6_rodata_A00, *(f32 *) (self + 0xb8));
        fn_6_C1B8(0, 9, 0x280, lbl_6_rodata_A20);
        fn_800A7134(*(f32 *) lbl_6_rodata_A00, *(f32 *) lbl_6_rodata_A00,
                    *(f32 *) lbl_6_rodata_A00, *(f32 *) lbl_6_rodata_A00);
        switch (*(u8 *) (self + 0x50)) {
        case 0x6a:
            fn_6_C1B8(0, 0x94, 0x280, lbl_6_rodata_A58);
            fn_6_C1B8(0, 0xc1, 0x280, lbl_6_rodata_A60);
            x = *(f32 *) lbl_6_rodata_A34 * (f32) *(s8 *) (self + 0x14e)
                + *(f32 *) lbl_6_rodata_A68;
            fn_800A0FF0(0x10020090, 0xb4, (s32) (x - *(f32 *) lbl_6_rodata_A38),
                        lbl_6_rodata_A38,
                        *(f32 *) (self + 0xb4), *(f32 *) lbl_6_rodata_A3C,
                        *(f32 *) lbl_6_rodata_A00, x);
            switch (*(s8 *) (self + 0x14e)) {
            case 0:
                fn_6_C2B8(0x20, 0x15a, 0, 2, lbl_6_rodata_A6C);
                break;
            case 1:
                fn_6_C2B8(0x20, 0x15a, 0, 2, lbl_6_rodata_A74);
                break;
            }
        }
        break;
    case 0x6b:
        fn_800A7134(*(f32 *) lbl_6_rodata_A00, *(f32 *) lbl_6_rodata_A00,
                    *(f32 *) lbl_6_rodata_A00, *(f32 *) (self + 0xb8));
        fn_6_C1B8(0, 9, 0x280, lbl_6_rodata_A28);
        fn_6_C1B8(0x53, 0x5a, 0xb4, lbl_6_rodata_A7C);
        fn_6_C1B8(0x177, 0x5a, 0xb4, lbl_6_rodata_A84);
        fn_800A7134(*(f32 *) lbl_6_rodata_A00, *(f32 *) lbl_6_rodata_A00,
                    *(f32 *) lbl_6_rodata_A00, *(f32 *) lbl_6_rodata_A00);
        switch (*(s8 *) (self + 0x150)) {
        case 0:
            fn_6_C108(0x20, 0x15a, lbl_6_rodata_A8C);
            break;
        case 1:
            fn_6_C108(0x20, 0x15a, lbl_6_rodata_A94);
            break;
        }
        break;
    case 0x70:
        fn_6_14AB4(self);
        break;
    case 0x72:
        fn_6_144B0(self);
        break;
    case 0x74:
        fn_6_13F84(self);
        break;
    case 0x76:
        fn_6_13858(self);
        break;
    case 0x78:
    case 0x79:
        fn_6_12F44(self);
        break;
    case 0x80:
    case 0x83:
        fn_6_12A04(self);
        break;
    }
    fn_80177604();
}
