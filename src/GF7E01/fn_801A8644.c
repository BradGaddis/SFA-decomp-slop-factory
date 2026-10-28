#include "types.h"

extern char lbl_80218DA8[];

void *memset(void *, int, u32);
void fn_801A8084(char *, ...);
void fn_801A167C(u32);

void fn_801A8644(char *p) {
    if (p != 0) {
        if (p == 0) {
            fn_801A8084(lbl_80218DA8);
        } else {
            if (p[1] != 0) {
                p[1] = 0;
                if (*(u32 *)(p + 0x28) != 0) {
                    if (p[2] == 1) {
                        fn_801A167C(*(u32 *)(p + 0x28));
                        p[2] = 0;
                    }
                }
                *(u32 *)(p + 0x2C) = 0;
                if (p == 0) {
                    fn_801A8084(lbl_80218DA8);
                } else if (p[1] == 0) {
                    *(u32 *)(p + 0x1C) = 0;
                    *(u32 *)(p + 0x20) = 0;
                    *(u32 *)(p + 0x24) = 0;
                }
                *(u32 *)(p + 0x34) = 0;
            }
        }
        p[0] = 0;
        memset(p, 0, 0x238);
    }
}
