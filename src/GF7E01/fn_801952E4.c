#include "types.h"

typedef struct Item {
    u8  pad00[0x34];
    s32 f34;               /* 0x34 */
    u8  pad38[0x58 - 0x38];
    s32 f58;               /* 0x58 */
    u8  pad5C[0x5C - 0x5C];
} Item;

extern Item lbl_803358E8[];
s32 fn_80197868(s32);

s32 fn_801952E4(s32 idx) {
    if (idx < 0 || idx >= 0x10) {
        return -1;
    }
    switch (lbl_803358E8[idx].f58) {
    case 0:
    case 1:
    case 4:
        return (lbl_803358E8[idx].f34 + 0x1f) & ~0x1f;
    case 2:
    case 3:
        return fn_80197868(idx);
    default:
        return 0;
    }
}
