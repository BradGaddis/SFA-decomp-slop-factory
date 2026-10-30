#include "types.h"

typedef struct S99BC {
    u8 pad_00[0x10];
    u8 *f_10;
    u8 pad_14[0xCC - 0x14];
    u8 f_CC;
    u8 pad_CD[0xE8 - 0xCD];
    f32 f_E8;
    u8 pad_EC[0x100 - 0xEC];
    u8 *f_100;
    u8 pad_104[0x10C - 0x104];
    u32 f_10C;
} S99BC;
void fn_17_99BC(S99BC *p) {
    p->f_E8 = ((S99BC *)p->f_10)->f_E8;
    if (*(p->f_100 + p->f_10C + 0x196)) {
        p->f_CC = 0x1E;
    } else {
        p->f_CC = 7;
    }
}
