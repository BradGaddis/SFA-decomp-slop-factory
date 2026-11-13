#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" u8 *lbl_80386450;
extern "C" const f32 lbl_8038A8F8;
extern "C" const f32 lbl_8038A908;
extern "C" u32 fn_801273B4(void *, void *, void *, s32);

extern "C" void fn_801268AC(f32 *dst, f32 *out1, f32 *out2, s32 id)
{
    s32 n;
    s32 i;
    u8 *tbl;
    u8 *v;
    u8 *p;
    s32 cnt;
    s32 off;

    n = id;
    n = ((n >> 31) ^ n) - (n >> 31);
    if (n < 0x2710) {
        if (fn_801273B4(dst, out1, out2, n) == 0) {
            dst[0] = lbl_8038A8F8;
            dst[1] = lbl_8038A8F8;
            dst[2] = lbl_8038A8F8;
            *out1 = lbl_8038A908;
            *out2 = lbl_8038A908;
        }
        return;
    }
    i = 0;
    tbl = lbl_80386450;
    do {
        if (tbl == 0) {
            break;
        }
        keep the source, add -opt nocse so 8 is reloaded per chain {
            v = 0;
        } else if (*(u32 *) tbl == 0xFFFFFFFFU || (v = *(u8 **) (tbl + 4)) == 0) {
            v = 0;
        }
        if (v != 0) {
            off = *(s32 *) (v + 0x14);
            if (off != 0) {
                cnt = *(s32 *) (v + 0x18);
                if (cnt != 0) {
                    p = v + off;
                    for (; cnt > 0; cnt--) {
                        if (*(u32 *) p == (u32) n) {
                            dst[0] = *(f32 *) (p + 0xC);
                            dst[1] = *(f32 *) (p + 0x10);
                            dst[2] = *(f32 *) (p + 0x14);
                            if (out1 != 0) {
                                *out1 = *(f32 *) (p + 0x18);
                            }
                            if (out2 != 0) {
                                *out2 = *(f32 *) (p + 0x1C);
                            }
                            return;
                        }
                        p += 0x20;
                    }
                }
            }
        }
        i++;
        tbl += 0x18;
    } while (i < 8);
}
