#include "types.h"

extern u8 lbl_8036C614[];
extern u32 lbl_8036C610[];

extern s32 fn_801CEB3C(s32, u32);
extern s32 fn_801B2624(s32, u8 *);

s32 fn_801D0B08(void) {
    s32 kA = 0x168;
    s32 r;

    if (kA > 0x200) {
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
        return fn_801CEB3C(0, 0xFF000D01);
    }
    lbl_8036C610[0] = 0;
    return 0;
}
