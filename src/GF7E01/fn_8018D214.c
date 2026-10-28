#include "types.h"

extern s16 lbl_80326960[];

s32 fn_8018D214(u16 arg0, u16 *arg1) {
    if (arg0 >= 0x80) {
        return 0x8000001D;
    }
    if (arg1 == NULL) {
        return 0x80000022;
    }
    *arg1 = lbl_80326960[arg0];
    return 0;
}
