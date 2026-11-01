typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern f32 lbl_8038A2E0;
extern f32 lbl_8038A2F0;
extern void fn_8015D214(void *);
extern void fn_80019BE0(void);
extern void fn_80019A1C(s32);
extern void fn_80019C50(void *);
extern void fn_80019808(s32, void *, void *);
extern void fn_80070C78(void *, f32, f32);
extern f32 fn_80070B80(void);
extern void fn_800A22B4(s32, f32);
extern void fn_800198B8(void);
extern void fn_80019B90(void);

void fn_8010EE0C(u8 *a)
{
    f32 r;
    fn_8015D214(a + 0x40);
    fn_80019BE0();
    fn_80019A1C(0);
    fn_80019C50(a + 0x250);
    fn_80019808(0, a + 0x278, a + 0x260);
    fn_80070C78(a + 0x80, *(f32 *)(a + 0x230), lbl_8038A2F0);
    r = fn_80070B80();
    if (r != lbl_8038A2E0) {
        if (r >= lbl_8038A2F0) {
            fn_800A22B4(*(s32 *)(a + 0x238), lbl_8038A2F0);
            if ((s8)a[0x245] == 0)
                fn_800A22B4(0xf5, lbl_8038A2F0);
            else
                fn_800A22B4(0xf6, lbl_8038A2F0);
        } else {
            fn_800A22B4(*(s32 *)(a + 0x238), r);
            if ((s8)a[0x245] == 0)
                fn_800A22B4(0xf5, lbl_8038A2F0);
            else
                fn_800A22B4(0xf6, lbl_8038A2F0);
        }
    }
    fn_800198B8();
    fn_80019B90();
}
