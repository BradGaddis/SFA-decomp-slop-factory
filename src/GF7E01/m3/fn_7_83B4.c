typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

extern u8 *lbl_7_bss_10;
extern void *fn_8015FFD4(u32);
extern void fn_80160030(u32);
extern void fn_800B0340(u32, u32, u32, u32);

s32 fn_7_83B4(u8 *self, u32 a, u32 b)
{
    u32 n0 = b << 7;
    u32 n1 = b << 1;
    void *p;

    p = fn_8015FFD4(n0);
    *(u32 *)(self + 0x204) = (u32)p;
    if (p == 0) {
        return -1;
    }
    p = fn_8015FFD4(n0);
    *(u32 *)(self + 0x208) = (u32)p;
    if (p == 0) {
        fn_80160030(*(u32 *)(self + 0x204));
        return -2;
    }
    p = fn_8015FFD4(n1 << 5);
    *(u32 *)(self + 0x200) = (u32)p;
    if (p == 0) {
        fn_80160030(*(u32 *)(lbl_7_bss_10 + 0x204));
        fn_80160030(*(u32 *)(lbl_7_bss_10 + 0x208));
        return -3;
    }
    fn_800B0340(a, *(u32 *)(self + 0x208), *(u32 *)(self + 0x204), *(u32 *)(self + 0x200));
    return 0;
}
