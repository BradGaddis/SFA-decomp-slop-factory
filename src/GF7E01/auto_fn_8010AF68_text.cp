extern "C" {
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

extern u8 lbl_802B2900[];
extern u32 lbl_803863C8;

u8 *fn_8003D1D4(u8 *, u32, s32, u32);
void fn_80020288(void *, s32);
void fn_8010B120(void *);
void fn_8010AFE8(void *);
void fn_8010AFF4(void *);

void fn_8010AF68(u32 arg0) {
    u8 *p = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);

    if (p != 0) {
        fn_80020288(p, 0);
        *(void **)(p + 0x20) = (void *)fn_8010B120;
        *(void **)(p + 0x2C) = (void *)fn_8010AFF4;
        *(void **)(p + 0x28) = (void *)fn_8010AFE8;
        *(u16 *)(p + 6) |= 1;
        lbl_803863C8 = (u32)p;
    }
}
}
