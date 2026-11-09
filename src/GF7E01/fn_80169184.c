#include "types.h"

extern u32 lbl_802FA458[];
extern u32 lbl_802FA5EC[];
extern u32 lbl_80386958;
extern u32 lbl_8038695C;
extern u32 lbl_80386960;
extern u32 lbl_80386964;

void *fn_8015FFD4(u32);
void fn_80160428(void *, u32);
void fn_8016925C(void);

u32 fn_80169184(u32 arg0) {
    u32 i;
    u8 *p;
    u8 *q;
    u32 *t;

    if (lbl_8038695C != 0) {
        fn_8016925C();
    }
    p = fn_8015FFD4(arg0 << 4);
    lbl_8038695C = (u32) p;
    if (p == NULL) {
        return 0;
    }
    fn_80160428(p, arg0 << 4);
    lbl_80386964 = 0;
    lbl_80386960 = arg0;
    lbl_80386958 = lbl_8038695C;
    q = (u8 *) lbl_8038695C;
    for (i = 0; i < lbl_80386960 - 1; i++) {
        *(u32 *) (q + 4) = (u32) (q + 0x10);
        q += 0x10;
    }
    t = lbl_802FA458;
    *(u32 *) (q + 4) = 0;
    for (i = 0x65; i != 0; i--) {
        *t++ = (u32) lbl_802FA5EC;
    }
    return 1;
}
