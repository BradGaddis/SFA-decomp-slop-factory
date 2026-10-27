#include "types.h"

typedef struct {
    u8 _00[0x28];
    u8 f28;
    u8 _29[0xF];
} Elem;

extern Elem lbl_802D94D0[];


Elem *fn_80101CE0(s32 arg0, u8 arg1) {
    Elem *p;
    s32 off;

    if (arg0 < 0 || arg0 >= 4) {
        return (Elem *)arg0;
    }
        off = arg0 * 0x38;
        p = (Elem *)lbl_802D94D0;
        p = (Elem *)((u8 *)p + off);
        p->f28 = arg1;
        return p;
}
