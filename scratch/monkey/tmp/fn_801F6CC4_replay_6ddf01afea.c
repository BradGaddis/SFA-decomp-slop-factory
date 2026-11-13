#include "types.h"

s32 is_utf8_complete(void* arg0, u32 arg1);

u32 fn_801F6CC4(u16* arg0, u8* arg1, u32 arg2) {
    u32 ret;
    u16 c;
    s32 n;
    u8* p;
    s32 e;

    ret = 0;
    c = 0;
    if (arg1 == 0) {
        goto end;
    }
    if (arg2 == 0) {
        ret = 0xFFFFFFFF;
        goto end;
    }
    n = is_utf8_complete(arg1, arg2);
    if (n < 0) {
        ret = 0xFFFFFFFF;
        goto end;
    }
    p = arg1;
    switch (n) {
        case 3:
            c = (arg1[0] << 6) & 0x3C0;
            p = arg1 + 1;
            /* fallthrough */
        case 2:
            c = ((c | (p[0] & 0x3F)) << 6) & 0xFFC0;
            p++;
            /* fallthrough */
        case 1:
            c = (c | (p[0] & 0x7F)) & 0xFFFF;
            break;
    }
    if (c == 0) {
        e = 0;
    } else if (c < 0x80) {
        e = 1;
    } else if (c < 0x800) {
        e = 2;
    } else {
        e = 3;
    }
    if (e != n) {
        ret = 0xFFFFFFFF;
        goto end;
    }
    if (arg0 != 0) {
        *arg0 = c;
    }
    ret = n;
end:
    return ret;
}
