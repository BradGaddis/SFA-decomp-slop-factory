/* fn_80173EB4  solo harness (retail 0x80173EB4..0x80174078, 0x1C4) */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

/* retail GXRenderModeObj layout: sample_pattern starts at 0x1A and vfilter at
   0x32 (the SDK header leaves a hole after aa), total 0x3C. */
typedef struct {
    u32 viTVmode;             /* 0x00 */
    u16 fbWidth;              /* 0x04 */
    u16 efbHeight;            /* 0x06 */
    u16 xfbHeight;            /* 0x08 */
    u16 viXOrigin;            /* 0x0A */
    u16 viYOrigin;            /* 0x0C */
    u16 viWidth;              /* 0x0E */
    u16 viHeight;             /* 0x10 */
    u32 xFBmode;              /* 0x14 */
    u8 field_rendering;       /* 0x18 */
    u8 aa;                    /* 0x19 */
    u8 sample_pattern[12][2]; /* 0x1A */
    u8 vfilter[7];            /* 0x32 */
} RenderModeObj;

extern RenderModeObj lbl_8026A360;
extern RenderModeObj lbl_8026A39C;
extern RenderModeObj lbl_802FAFDC;

extern RenderModeObj* lbl_803869E0;
extern u32 lbl_803869A4;
extern u16 lbl_803869A8;
extern u32 lbl_803869AC;
extern u16 lbl_803869B0;
extern u32 lbl_803869B4;
extern u8 lbl_803869BC[8];

extern f32 lbl_8038ADA8;
extern f32 lbl_8038ADAC;

extern void fn_80158678(RenderModeObj* dst, RenderModeObj* src, u32 a, u32 b);
extern void fn_80189900(u32, u32);
extern void fn_8015BAD8(u32);
extern void fn_8017719C(f32, f32, f32, f32, f32, f32);
extern void fn_8015C0C0(u32, u32);
extern void fn_801587BC(u32, u32, u16, u16);
extern void fn_801588B4(u16, u16);
extern void fn_80158E10(u8 aa, void* pattern, u32 one, void* vfilter);
extern void* memcpy(void* dst, const void* src, u32 n);

void fn_80173EB4(u32 mode) {
    switch (mode) {
    case 0x1504:
    case 0x1534:
        lbl_803869E0 = &lbl_8026A39C;
        fn_80158678(&lbl_8026A39C, &lbl_802FAFDC, 0, 0x10);
        lbl_803869E0 = &lbl_802FAFDC;
        lbl_803869A4 = 2;
        fn_80189900(2, 0);
        fn_8015BAD8(1);
        lbl_803869E0 = &lbl_802FAFDC;
        lbl_803869B4 = (u16)((u32)lbl_803869E0->xfbHeight >> 1);
        lbl_803869B0 = lbl_803869E0->efbHeight - 2;
        lbl_803869AC = ((lbl_803869E0->fbWidth + 0xF) & 0xFFF0) * lbl_803869B0 * 2;
        break;
    case 0x534:
        lbl_803869E0 = &lbl_8026A360;
        fn_80158678(&lbl_8026A360, &lbl_802FAFDC, 0, 0x10);
        lbl_803869E0 = &lbl_802FAFDC;
        lbl_803869A4 = 0;
        fn_80189900(0, 0);
        fn_8015BAD8(0);
        fn_8017719C(lbl_8038ADA8, lbl_8038ADA8, (f32)lbl_803869E0->fbWidth,
                    (f32)lbl_803869E0->xfbHeight, lbl_8038ADA8, lbl_8038ADAC);
        fn_8015C0C0(0, 0);
        fn_801587BC(0, 0, lbl_803869E0->fbWidth, lbl_803869E0->efbHeight);
        fn_801588B4(lbl_803869E0->fbWidth, lbl_803869E0->xfbHeight);
        break;
    }

    fn_80158E10(lbl_803869E0->aa, lbl_803869E0->sample_pattern, 1, lbl_803869E0->vfilter);
    memcpy(lbl_803869BC, lbl_803869E0->vfilter, 7);
    lbl_803869A8 = 1;
}
