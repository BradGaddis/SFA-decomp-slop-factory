extern unsigned char lbl_802B2900[];
extern unsigned char* lbl_803863E0;
extern const float lbl_8038A218;
extern const float lbl_8038A21C;
extern const float lbl_8038A220;
extern void fn_8010C844(void);
extern void fn_8010C850(void);
extern void fn_8010CF7C(void);
extern void* fn_8003D1D4(void*, unsigned int, int, unsigned int);
unsigned char* fn_8010C78C(unsigned int arg)
{
    unsigned char* p = (unsigned char*)fn_8003D1D4(lbl_802B2900, arg, -1, 0x400);
    if (p != 0) {
        lbl_803863E0 = p;
        *(float*)(p + 0x48) = lbl_8038A218;
        *(float*)(p + 0x50) = lbl_8038A21C;
        *(float*)(p + 0x54) = lbl_8038A21C;
        *(float*)(p + 0x60) = lbl_8038A220;
        *(float*)(p + 0x64) = lbl_8038A220;
        *(unsigned int*)(p + 0x68) = 0;
        *(unsigned int*)(p + 0x6C) = 0;
        *(float*)(p + 0x70) = lbl_8038A220;
        *(float*)(p + 0x74) = lbl_8038A220;
        *(float*)(p + 0x78) = lbl_8038A220;
        *(float*)(p + 0x7C) = lbl_8038A220;
        *(void**)(p + 0x80) = (void*)0x01000014;
        *(void**)(p + 0x20) = (void*)fn_8010CF7C;
        *(void**)(p + 0x2C) = (void*)fn_8010C850;
        *(void**)(p + 0x28) = (void*)fn_8010C844;
        *(unsigned short*)(p + 6) = *(unsigned short*)(p + 6) | 1;
    }
    return p;
}
