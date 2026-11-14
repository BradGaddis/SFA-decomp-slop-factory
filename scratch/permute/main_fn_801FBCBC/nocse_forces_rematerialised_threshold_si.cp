#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

/* MSL number-scan core.  The accumulator and the modulus limit are 64-bit
 * (retail returns them in r3:r4 and divides with __div2u), which the m2c lift
 * modelled as separate 32-bit halves. */

extern "C" u8 lbl_80298858[];   /* character class table  (and 0x10 digit / 0xC0 hex) */
extern "C" u8 lbl_80298A58[];   /* digit value table for the hex letters */

typedef s32 (*GetFn)(u32 ctx, s32 c, s32 push);

extern "C" u64 fn_801FBCBC(s32 base, s32 maxlen, GetFn get, u32 ctx, s32 *nread,
                s32 *neg, s32 *overflow) {
    u64 lim;
    u64 val;
    u64 prod;
    s32 c;
    s32 st;
    s32 n;
    s32 d;
    s32 blank;
    s32 v;
    s32 t;

    st = 1;
    n = 0;
    blank = 0;
    val = 0;
    lim = 0;
    *overflow = 0;
    *neg = 0;

    if (base < 0 || base == 1 || base > 0x24 || maxlen < 1) {
        st = 0x40;
    } else {
        c = get(ctx, 0, 0);
        n = 1;
    }

    if (base != 0) {
        lim = (u64) -1 / (u64) base;
    }

    while (n <= maxlen && c != -1 && !(st & 0x60)) {
        switch (st) {
        case 1:
            if (lbl_80298858[(u8) c] & 6) {
                c = get(ctx, 0, 0);
                blank++;
            } else {
                if (c == 0x2B) {
                    n++;
                    c = get(ctx, 0, 0);
                } else if (c == 0x2D) {
                    n++;
                    c = get(ctx, 0, 0);
                    *neg = 1;
                }
                st = 2;
            }
            break;
        case 2:
            if ((base == 0 || base == 0x10) && c == 0x30) {
                st = 4;
                n++;
                c = get(ctx, 0, 0);
            } else {
                st = 8;
            }
            break;
        case 4:
            if (c == 0x58 || c == 0x78) {
                base = 0x10;
                st = 8;
                n++;
                c = get(ctx, 0, 0);
            } else {
                if (base == 0) {
                    base = 8;
                }
                st = 0x10;
            }
            break;
        case 8:
        case 0x10:
            if (base == 0) {
                base = 10;
            }
            if (lim == 0) {
                lim = (u64) -1 / (u64) base;
            }
            t = lbl_80298858[(u8) c];
            if (t & 0x10) {
                c -= 0x30;
                keep the source, add -opt nocse so base is reloaded per chain {
                    st = (st == 0x10) ? 0x20 : 0x40;
                    c += 0x30;
                    break;
                }
            } else {
                if (t & 0xC0) {
                    v = (c == -1) ? -1 : lbl_80298A58[(u8) c];
                    if (v - 0x37 < base) {
                        v = (c == -1) ? -1 : lbl_80298A58[(u8) c];
                        c = v - 0x37;
                        goto add;
                    }
                }
                st = (st == 0x10) ? 0x20 : 0x40;
                break;
            }
        add:
            if (val > lim) {
                *overflow = 1;
            }
            prod = val * base;
            if (prod > (u64) -1 - c) {
                *overflow = 1;
            }
            val = prod + c;
            st = 0x10;
            n++;
            c = get(ctx, 0, 0);
            break;
        }
    }

    if (!(st & 0x34)) {
        *nread = 0;
        val = 0;
    } else {
        *nread = n + (blank - 1);
    }
    get(ctx, c, 1);
    return val;
}
