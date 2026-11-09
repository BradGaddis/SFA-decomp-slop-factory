#include "types.h"

extern void *fn_8003D1D4(void *, void *, s32, u32);
extern void fn_800A0EE4(void *);
extern void fn_8001AF74(void *);
extern void fn_800C4A8C(void *);
extern void fn_8000EC70(void);
extern void fn_8000ECC8(void);

extern u8 lbl_802995E0[];
extern u8 lbl_802B2900[];
extern u32 lbl_80385B98;
extern u32 lbl_80385B9C;
extern s8 lbl_80386148;

void fn_8000EBAC(void *arg0) {
    void *temp;

    arg0 = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x98);
    if (arg0 != 0) {
        lbl_80385B9C = (u32) arg0;
        fn_800A0EE4(arg0);
        fn_8001AF74(arg0);
        temp = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x98);
        if (temp != 0) {
            *(void **)((u8 *) temp + 0x20) = (void *) &fn_8000ECC8;
            *(void **)((u8 *) temp + 0x28) = (void *) &fn_8000EC70;
            *(s32 *)((u8 *) temp + 0x40) = 0;
            lbl_80386148 = 1;
            lbl_80385B98 = (u32) temp;
            *(s32 *)((u8 *) temp + 0x34) = 0x23;
        }
        fn_800C4A8C(arg0);
        *(s8 *)(lbl_802995E0 + 1) = 0;
    }
}
