#include "types.h"

void fn_80044C18(u8 *, u8 *, u32, u32);
typedef struct { u8 pad[0x20]; u8 f20; u8 f21; } S2;
__declspec(section ".data") extern S2 lbl_802A2D20;

u32 fn_8005711C(u8 *arg0, u8 *arg1) {
    u32 unk;
    u8 *p;
    u8 *p2;
    u8 type;
    u32 res;
    u32 cnt;

    if (*(s16 *)(arg0 + 0x268) > 0) {
        p = *(u8 **)arg1;
        if (p != NULL) {
            res = 0;
            type = *(u8 *)(p + 4);
            switch (type) {
            case 5:
                if (*(s8 *)(p + 0x1FB) == 0) {
                    res = 1;
                }
                break;
            case 6:
            case 7:
                p2 = *(u8 **)(p + 0xF0);
                if ((p2 != NULL) && (*(s8 *)(p2 + 0x1FB) == 0)) {
                    res = 1;
                }
                break;
            }
            if (res != 0) {
                lbl_802A2D20.f21 = *(u8 *)(arg0 + 0x2B0);
                lbl_802A2D20.f20++;
            }
        }
        fn_80044C18(arg0, arg1, unk, 2);
        if ((*(u8 *)(arg0 + 0x101) == 2) && (*(u8 *)(arg0 + 0xE6) == *(u8 *)(arg1 + 0x2A))) {
            *(s8 *)(*(u32 *)(arg0 + 0x338) + 0x48) = 1;
        }
    }
    return 0;
}
