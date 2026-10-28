#include "types.h"

extern u32 lbl_802FA458[];
extern u32 lbl_802FA5EC[];

u32 *fn_80169524(u32 key) {
    u32 *p;

    lbl_802FA5EC[0] = key;
    p = (u32 *)lbl_802FA458[key % 0x65];
    while (key != p[0]) {
        if (key > p[0]) {
            p = (u32 *)p[1];
        } else {
            p = (u32 *)p[2];
        }
    }
    if (p == lbl_802FA5EC) {
        return NULL;
    }
    return p;
}
