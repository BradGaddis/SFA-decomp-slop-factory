#include "types.h"

typedef struct Item {
    u8  pad00[0x34];
    s32 f34;               /* 0x34 */
    u32 f38;               /* 0x38 */
    s32 f3C;               /* 0x3C */
    u8  pad40[0x58 - 0x40];
    s32 f58;               /* 0x58 */
    u8  pad5C[0x5C - 0x5C];
} Item;

extern void DVDClose(void *);
extern void fn_80197020(s32, void *);
extern Item lbl_803358E8[];

s32 fn_80194930(s32 arg0) {
    if (arg0 < 0 || arg0 >= 0x10) {
        return -1;
    }
    if (lbl_803358E8[arg0].f3C == -1) {
        return -1;
    }
    switch (lbl_803358E8[arg0].f58) {
    case 0:
    case 1:
    case 4:
        DVDClose(&lbl_803358E8[arg0]);
        break;
    case 2:
    case 3:
        fn_80197020(arg0, &lbl_803358E8[arg0]);
        break;
    }
    lbl_803358E8[arg0].f3C = -1;
    return 0;
}
