#include "types.h"

extern u8 lbl_803358E8[];
extern s32 DVDGetCommandBlockStatus(u8*);

s32 fn_801953FC(s32 idx) {
    s32 val;
    u8* rec;

    if (idx < 0 || idx >= 0x12) {
        return -1;
    }
    rec = lbl_803358E8 + idx * 0x5C;
    val = *(s32*)(rec + 0x54);
    switch (DVDGetCommandBlockStatus(rec)) {
    case -1:
        val = -7;
        break;
    case 4:
        val = -2;
        break;
    case 5:
        val = -3;
        break;
    case 6:
        val = -4;
        break;
    case 7:
        val = -5;
        break;
    case 9:
        val = -6;
        break;
    case 10:
    case 11:
        break;
    }
    return val;
}

