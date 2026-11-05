typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern const f32 lbl_6_rodata_510;
extern const f32 lbl_6_rodata_514;
extern const f32 lbl_6_rodata_588;
extern const f32 lbl_6_rodata_58C;
extern const f32 lbl_6_rodata_590;
extern const f32 lbl_6_rodata_5AC;
extern const f32 lbl_6_rodata_5B0;
extern const f32 lbl_6_rodata_5B4;
extern const f32 lbl_6_rodata_5B8;
extern const f32 lbl_6_rodata_6BC;
extern const f32 lbl_6_rodata_6C0;
extern const f32 lbl_6_rodata_6C4;
extern const f32 lbl_80385B00;
extern u8 lbl_802A2B60[];

extern void fn_800A8D5C(s32);
extern void fn_800A6ECC(s32);
extern void fn_800A16B4(s32);
extern void fn_801775E4(void);
extern void fn_80177604(void);
extern void fn_80176098(f32, f32, f32, f32);
extern void fn_80176218(s32);
extern void fn_8015D1C4(void);
extern void fn_801800C4(void *, void *, void *);
extern void fn_8017703C(f32, f32, f32, f32, f32, f32);
extern void fn_80180218(s32, f32, f32, f32);
extern void fn_8018079C(f32, f32, f32, f32, f32, f32);
extern f32 fn_8015EFD0(s32);
extern void fn_800A1160(s32, s32, s32, f32);
extern void fn_8_4DBC(u32);
extern void fn_6_11B9C(void);

#define I(o, off) (*(s32 *)((u8 *)(o) + (off)))
#define U(o, off) (*(u32 *)((u8 *)(o) + (off)))
#define B(o, off) (*(u8 *)((u8 *)(o) + (off)))
#define SB(o, off) (*(s8 *)((u8 *)(o) + (off)))
#define F(o, off) (*(f32 *)((u8 *)(o) + (off)))

void fn_6_3D84(u8 *o)
{
    f32 r;
    s32 i;

    fn_800A8D5C(0);
    fn_800A6ECC(0);
    fn_800A16B4(0);
    fn_801775E4();
    fn_80176098(lbl_6_rodata_514, lbl_6_rodata_514, lbl_6_rodata_514,
                lbl_6_rodata_514);
    fn_80176218(3);
    fn_8015D1C4();
    I(o, 0xc4) = 0;
    fn_801800C4(o + 0xd0, o + 0xe0, o + 0xf0);
    if (U(o, 0x20) != (u32)fn_6_11B9C && B(o, 0x50) > 1 && B(o, 0x50) != 0x81
        && (B(o, 0x50) < 0x59 || B(o, 0x50) > 0x5f)) {
        fn_8017703C(lbl_6_rodata_514, lbl_6_rodata_514, lbl_6_rodata_5AC,
                    lbl_6_rodata_5B0, lbl_6_rodata_514, lbl_6_rodata_510);
        fn_80180218(0x2000, lbl_6_rodata_588, lbl_6_rodata_58C,
                    lbl_6_rodata_590);
        if ((*(u16 *)(lbl_802A2B60 + 0x148) & 1) == 0) {
            r = lbl_6_rodata_6BC * lbl_80385B00 / lbl_6_rodata_6C0 / lbl_6_rodata_6C4;
            I(o, 0x78) = (s32)((f32)I(o, 0x78) + r);
        }
        r = fn_8015EFD0(I(o, 0x78));
        F(o, 0xbc) = r;
        if (r < lbl_6_rodata_514)
            F(o, 0xbc) = -F(o, 0xbc);
        fn_800A1160(0x10020086, 0, 0, F(o, 0xbc));
    }
    fn_80177604();
    if (U(o, 0x1d4) == 0 || *(u32 *)U(o, 0x1d4) == 0)
        return;
    if (1) {
    fn_801775E4();
    fn_8017703C(lbl_6_rodata_514, lbl_6_rodata_514, lbl_6_rodata_5AC,
                lbl_6_rodata_5B0, lbl_6_rodata_514, lbl_6_rodata_510);
    fn_8018079C(lbl_6_rodata_514, lbl_6_rodata_5AC, lbl_6_rodata_5B0,
                lbl_6_rodata_514, lbl_6_rodata_5B4, lbl_6_rodata_5B8);
    if (U(o, 0x1d4) != 0 && *(u32 *)U(o, 0x1d4) != 0 && I(o, 0x88) < 2) {
        for (i = 0; i < *(s32 *)(U(o, 0x1d4) + 0xc); i++)
            *(u8 *)(*(u32 *)(U(o, 0x1d4) + 0x10) + i * 0x10 + 8) = 0;
        fn_8_4DBC(*(u32 *)U(o, 0x1d4));
    }
    fn_80177604();
    if (I(o, 0x88) >= 2)
        return;
    if (U(o, 0x1d4) == 0)
        return;
    if (*(u32 *)U(o, 0x1d4) == 0)
        return;
    {
        u8 *p = (u8 *)(*(u32 *)(U(o, 0x1d4) + 0x10) + I(o, 0x98) * 0x10);

        if (SB(p, 8) == 0 && *(u32 *)(p + 0xc) != 0)
            ((void (*)(u8 *)) * (u32 *)(p + 0xc))(o);
    }
    }
    return;
}
