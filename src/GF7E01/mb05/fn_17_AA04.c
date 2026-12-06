typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;
typedef float f32;

extern u8 lbl_802B2900[];
extern f32 lbl_17_rodata_108;
extern f32 lbl_17_rodata_1A8;
extern f32 lbl_17_rodata_214;
extern f32 lbl_17_rodata_218;
extern f32 lbl_17_rodata_C0;
extern f32 lbl_17_rodata_C8;
extern f32 lbl_17_rodata_CC;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B00;
extern f32 lbl_80385B08;

extern void fn_800D335C();
extern void fn_8003CE84();
extern void fn_8003CFD0();
extern void fn_8001FDE0();
extern void fn_8015D214();
extern void fn_80011CCC();
extern void fn_8015D974();
extern void fn_8015E050();
extern void fn_8015D25C();
extern void fn_8015D2A4();
extern void fn_8015E904();
extern void fn_8015E8DC();
extern f32 fn_8015F068();
extern f32 fn_8015EFD0();

void fn_17_AA04(u8 *self)
{
    volatile u8 sp[0x54] __attribute__((aligned(16)));
    f32 f31;
    f32 f2;
    f32 zero;
    s32 t;

    if (*(s16 *)(self + 0xDE) > 0)
        goto block_4;
    fn_800D335C(sp + 0x00, 0, 0, 0x18, self + 0x70, 0, 0, 1, lbl_17_rodata_1A8);
    if (*(s32 *)(self + 0x34) < 2) {
        ((u8 *)(*(s32 *)(self + 0x100)))[*(s32 *)(self + 0x10C) + 0x190] = 1;
    }
    fn_8003CE84(lbl_802B2900, self);
    fn_8003CFD0(lbl_802B2900, self);
    return;

block_4:
    if (*(u8 *)(self + 0x118) != 0) {
        *(f32 *)(self + 0xE8) = lbl_17_rodata_C8;
        *(u8 *)(self + 0x118) = 0;
    }
    fn_8001FDE0(self);
    switch (*(s32 *)(self + 0x34)) {
    case 0:
        if (((u8 *)(*(s32 *)(self + 0x100)))[*(s32 *)(self + 0x10C) + 0x17E] != 3)
            return;
        *(s32 *)(self + 0x12C) =
            ((s32 *)((u8 *)(*(s32 *)(self + 0x100)) + 0x1BC))[*(s32 *)(self + 0x10C)];
        fn_8015D214(*(s32 *)(self + 0x12C) + 0x40);
        fn_80011CCC(sp + 0x20, *(s32 *)(self + 0x12C) + 0x318);
        fn_8015D974(sp + 0x20);
        fn_8015E050();
        fn_8015D974(self + 0x40);
        fn_8015D25C(self + 0x130);
        zero = lbl_17_rodata_C0;
        *(f32 *)(self + 0x88) = zero;
        *(f32 *)(self + 0x84) = zero;
        *(f32 *)(self + 0x80) = zero;
        *(s32 *)(self + 0x98) = 0;
        *(s32 *)(self + 0x94) = 0;
        *(s32 *)(self + 0x90) = 0;
        *(s32 *)(self + 0x114) = 1;
        *(f32 *)(self + 0x128) = lbl_17_rodata_108;
        *(s32 *)(self + 0x34) = *(s32 *)(self + 0x34) + 1;
        return;
    case 1:
        f2 = *(f32 *)(self + 0x128);
        zero = lbl_17_rodata_C0;
        if (f2 > zero) {
            *(f32 *)(self + 0x128) = f2 - lbl_80385B08;
            if (*(f32 *)(self + 0x128) <= zero)
                *(u16 *)(self + 0xC8) |= 0x8000;
        }
        if (((u8 *)(*(s32 *)(self + 0x100)))[*(s32 *)(self + 0x10C) + 0x17E] != 8)
            return;
        *(f32 *)(self + 0x128) = lbl_17_rodata_214;
        *(s32 *)(self + 0x34) = *(s32 *)(self + 0x34) + 1;
        return;
    case 2:
        *(f32 *)(self + 0x128) = *(f32 *)(self + 0x128) - lbl_80385B08;
        if (*(f32 *)(self + 0x128) <= lbl_17_rodata_C0) {
            t = *(s32 *)(self + 0x10C) * 0x2AAA;
            f31 = lbl_17_rodata_218 * fn_8015F068(t);
            f2 = lbl_17_rodata_218 * fn_8015EFD0(t);
            *(f32 *)(sp + 0x08) = f31 - *(f32 *)(self + 0x70);
            *(f32 *)(sp + 0x0C) = f2 - *(f32 *)(self + 0x74);
            *(f32 *)(sp + 0x10) = lbl_17_rodata_C0 - *(f32 *)(self + 0x78);
            fn_8015E904(sp + 0x08, sp + 0x08);
            fn_8015E8DC(self + 0x11C, sp + 0x08, lbl_17_rodata_CC * lbl_80385B00);
            *(s32 *)(self + 0x114) = 2;
            *(s32 *)(self + 0x34) = *(s32 *)(self + 0x34) + 1;
        }
        return;
    case 3:
        fn_8015D214(self + 0x40);
        fn_8015D2A4((s32)(-(lbl_80385AFC << 10)) >> 8);
        fn_8015D25C(self + 0x40);
        *(f32 *)(self + 0x70) = *(f32 *)(self + 0x70) + *(f32 *)(self + 0x11C);
        *(f32 *)(self + 0x74) = *(f32 *)(self + 0x74) + *(f32 *)(self + 0x120);
        *(f32 *)(self + 0x78) = *(f32 *)(self + 0x78) + *(f32 *)(self + 0x124);
        if (*(f32 *)(self + 0x78) < lbl_17_rodata_C0) {
            fn_8003CE84(lbl_802B2900, self);
            fn_8003CFD0(lbl_802B2900, self);
        }
        return;
    }
}
