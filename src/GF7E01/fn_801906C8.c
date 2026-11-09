#include "types.h"

extern s32 fn_801907F8(s32, s32);
extern u32 strlen();
extern s32 strncmp(void *, void *, s32);
extern void fn_801907EC(void *);

s32 fn_801906C8(s32 arg0, char *arg1, char *arg2) {
    char *p = arg1;
    s32 r;

    fn_801907EC((void *) arg0);
    for (;;) {
        if (strncmp((void *) p, (void *) arg2, strlen(arg2)) == 0) {
            break;
        }
        r = fn_801907F8(arg0, (s32) p);
        if (r != 0) {
            return r;
        }
        while (*p != 0xA) {
            p += 1;
        }
        p += 1;
    }
    return 0;
}
