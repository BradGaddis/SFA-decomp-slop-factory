#include "types.h"

extern u32 fn_801CEB3C(u32 a, u32 b);
extern s32 fn_801B2624(s32 a, u8 *b);
extern u8 lbl_8036C610[];
extern u8 lbl_8036C614[];

static s32 kA = 0x168;
static s32 kB = 0x200;

s32 fn_801D0B08(void) {
    s32 r;

    if (!(kA > kB)) {
        return r;
    }
        r = fn_801CEB3C(0, 0xFF000D0C);
        } else {
        r = 0;
        }
        if (r != 0) {
        for (;;) {
        }
        }
        r = fn_801B2624(8, lbl_8036C614);
        if (r != 0) {
        fn_801CEB3C(0, 0xFF000D01);
        } else {
        *(s32 *)lbl_8036C610 = 0;
        r = 0;
}
