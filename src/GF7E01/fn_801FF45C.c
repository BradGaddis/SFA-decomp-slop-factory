#include "types.h"

extern const f64 lbl_8038B610;
extern const f64 lbl_8038B618;

union DblU {
    f64 d;
    u32 w[2];
};

f64 fn_801FF45C(f64 x) {
    union DblU u;
    u32 h;
    u32 l;
    s32 e;
    u32 mask;

    u.d = x;
    h = u.w[0];
    l = u.w[1];
    e = (s32)((h >> 20) & 0x7FF) - 0x3FF;

    if (e < 0x14) {
        if (e < 0) {
            if (lbl_8038B610 + x > lbl_8038B618) {
                if ((s32)h < 0) {
                    h = 0x80000000;
                    l = 0;
                } else if ((h | l) != 0) {
                    h = 0x3FF00000;
                    l = 0;
                }
            }
        } else {
            mask = 0xFFFFF >> e;
            if ((l | (h & mask)) == 0) {
                return x;
            }
            if (lbl_8038B610 + x > lbl_8038B618) {
                if ((s32)h > 0) {
                    h += 0x100000 >> e;
                }
                h &= ~mask;
                l = 0;
            }
        }
    } else if (e > 0x33) {
        if (e == 0x400) {
            x = x + x;
        }
        return x;
    } else {
        mask = 0xFFFFFFFF >> (e - 0x14);
        if ((l & mask) == 0) {
            return x;
        }
        if (lbl_8038B610 + x > lbl_8038B618) {
            if ((s32)h > 0) {
                if (e == 0x14) {
                    h += 1;
                } else {
                    u32 t = l + (1 << (0x34 - e));
                    if (t < l) {
                        h += 1;
                    }
                    l = t;
                }
            }
            l &= ~mask;
        }
    }
    u.w[0] = h;
    u.w[1] = l;
    return u.d;
}
