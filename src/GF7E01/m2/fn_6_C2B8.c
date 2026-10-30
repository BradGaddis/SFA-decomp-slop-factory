typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed int s32;

extern u8 lbl_802A2D0C[];
extern u8 *lbl_6_bss_260;
extern void fn_800A8E6C(u32, u32);
extern void fn_800A8D94(s32, s32);
extern void fn_800A8DA8(s32);
extern u32 fn_800A8E98(u32, u32, u32);
extern u32 fn_800A8774(u32, s32);
extern void fn_800A8278(u32, u32, s32);

void fn_6_C2B8(u32 a, u32 b, s32 c, s8 d, u32 e)
{
    u8 *tbl;
    u32 v;
    fn_800A8E6C(a, b);
    tbl = lbl_802A2D0C;
    switch (*(u8 *)(tbl + 6)) {
    case 1:
        fn_800A8D94(0, 0);
        fn_800A8DA8((s8)(d + 0x27));
        break;
    default:
        fn_800A8D94(-2, 0);
        fn_800A8DA8((s8)(d + 0x18));
        break;
    }
    if (c != 0) {
        fn_800A8278(c, fn_800A8E98(*(u32 *)(lbl_6_bss_260 + 0x4c), e,
                                  *(u8 *)(tbl + 6) != 1), 3);
    } else {
        fn_800A8774(fn_800A8E98(*(u32 *)(lbl_6_bss_260 + 0x4c), e,
                                *(u8 *)(tbl + 6) != 1), 3);
    }
    fn_800A8DA8(0);
}
