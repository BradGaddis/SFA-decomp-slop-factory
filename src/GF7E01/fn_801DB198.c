typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

s32 fn_801DB198(u8* o, s32 idx, u32 n, u32 a, u32 b) {
    u8* p = o + idx * 0x44;
    void** tbl = *(void***)(p + 0x1f34);

    if (tbl == 0) {
        return 0;
    }
    return ((s32(*)(u8*, u32, u32, u32))tbl[n])(o, a, b, 0);
}
