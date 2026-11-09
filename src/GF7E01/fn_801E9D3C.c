#include "types.h"

extern s32 fn_801EAEF4(void);
extern void fn_801EAEE8(s32);
extern void OSReport(const char*);

s32 fn_801E9D3C(u8* str) {
    s8 buf[2];
    s32 saved;
    s32 rc = 0;
    s8 c;

    while (rc == 0 && (c = *str++) != 0) {
        saved = fn_801EAEF4();
        buf[0] = c;
        buf[1] = 0;
        fn_801EAEE8(0);
        OSReport((const char*)buf);
        fn_801EAEE8(saved);
        rc = 0;
    }
    return rc;
}
