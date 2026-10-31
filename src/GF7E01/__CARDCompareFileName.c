typedef unsigned char u8;
typedef int s32;
typedef signed char s8;

s32 __CARDCompareFileName(u8* a, u8* b) {
    u8* p;
    s8 ca;
    s8 cb;
    s32 i;

    p = a + 8;
    for (i = 0x20; --i >= 0;) {
        ca = (s8)*p++;
        cb = (s8)*b++;
        if (ca != cb) {
            return 0;
        }
        if (cb == 0) {
            return 1;
        }
    }
    if ((s8)*b == 0) {
        return 1;
    }
    return 0;
}
