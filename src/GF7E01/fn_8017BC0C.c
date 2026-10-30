#include "types.h"

extern void fn_801778A0(void *);
extern u32 lbl_80295AD4[10];
extern u32 lbl_80295AFC[11];
extern u32 lbl_80295B6C[3];

void *fn_8017BC0C(void *p, s16 n)
{
    if (p != NULL) {
        *(u32 *)p = (u32)lbl_80295AD4;
        if (p != NULL) {
            *(u32 *)p = (u32)lbl_80295AFC;
            if (p != NULL) {
                *(u32 *)p = (u32)lbl_80295B6C;
            }
        }
        if (n > 0) {
            fn_801778A0(p);
        }
    }
    return p;
}
