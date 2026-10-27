#include "types.h"

extern void fn_80078B64();
extern const f32 lbl_803882D4;

void fn_80081A1C(u8 *arg0) {
    if (*(f32 *)(arg0 + 0x260) <= lbl_803882D4) {
        fn_80078B64();
        *(u8 *)(arg0 + 0x1FE) = 0x17;
        *(u8 *)(arg0 + 0x1FF) = 0;
        *(u8 *)(arg0 + 0x367) = 1;
    }
}
