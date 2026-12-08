#include "types.h"

extern u8 *lbl_80386408;
extern u8 *lbl_8038640C;
extern const f32 lbl_8038A418;
extern const f32 lbl_8038A41C;
extern const f32 lbl_8038A424;
extern f32 lbl_8038A428;
extern const f32 lbl_8038A42C;
extern f32 lbl_8038A460;
extern const f32 lbl_8038A464;
extern const f32 lbl_8038A468;

u32 fn_80112D24(s32 arg0, s32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    f32 v1;
    f32 v2;
    f32 v4;
    f32 v5;
    f32 v6;
    f32 v7;
    f32 *p3c;
    f32 *p38;

    if (lbl_8038640C == NULL) {
        return arg0;
    }
    if (arg0 < 0) {
        return arg0;
    }
    if (arg0 < 4) {
        if (arg1 < 0) {
            return arg0;
        }
        if (arg1 < 4) {
            *(f32 *) (lbl_8038640C + 0x1DC) = lbl_8038A418;
            *(u32 *) (lbl_8038640C + 0x19C) = arg1;
            p3c = (f32 *) (lbl_8038640C + 0x3C);
            p38 = (f32 *) (lbl_8038640C + 0x38);
            if (*(s32 *) (lbl_80386408 + 0x34) == 0) {
                *(s32 *) (lbl_80386408 + 0x34) = 1;
                v4 = p3c[arg0 * 4] + lbl_8038A464;
                v5 = p3c[arg1 * 4] + lbl_8038A464;
                v1 = p38[arg0 * 4] + lbl_8038A460;
                v6 = lbl_8038A424;
                v7 = lbl_8038A42C;
                v2 = p38[arg1 * 4] + lbl_8038A460;
                if ((v4 == v5) && (v4 < lbl_8038A42C)) {
                    v7 = lbl_8038A428;
                } else if ((v4 == v5) && (v4 > lbl_8038A42C)) {
                    v7 = lbl_8038A418;
                } else if ((v1 == v2) && (v1 < lbl_8038A424)) {
                    v6 = lbl_8038A468;
                } else if ((v1 == v2) && (v1 > lbl_8038A424)) {
                    v6 = lbl_8038A418;
                }
            } else {
                *(s32 *) (lbl_80386408 + 0x34) = 1;
                v4 = *(f32 *) (lbl_8038640C + 0x94);
                v5 = p3c[arg1 * 4] + lbl_8038A464;
                v1 = *(f32 *) (lbl_8038640C + 0x90);
                v2 = p38[arg1 * 4] + lbl_8038A460;
                v6 = lbl_8038A424;
                v7 = lbl_8038A42C;
                if ((v4 == v5) && (v4 < lbl_8038A42C)) {
                    v7 = lbl_8038A428;
                } else if ((v4 == v5) && (v4 > lbl_8038A42C)) {
                    v7 = lbl_8038A418;
                } else if ((v1 == v2) && (v1 < lbl_8038A424)) {
                    v6 = lbl_8038A468;
                } else if ((v1 == v2) && (v1 > lbl_8038A424)) {
                    v6 = lbl_8038A418;
                }
            }
            *(f32 *) (lbl_8038640C + 0x1B0) = v1;
            *(f32 *) (lbl_8038640C + 0x1B4) = v4;
            *(f32 *) (lbl_8038640C + 0x1B8) = farg7;
            *(f32 *) (lbl_8038640C + 0x1C0) = v6;
            *(f32 *) (lbl_8038640C + 0x1C4) = v7;
            *(f32 *) (lbl_8038640C + 0x1C8) = farg7;
            *(f32 *) (lbl_8038640C + 0x1D0) = v2;
            *(f32 *) (lbl_8038640C + 0x1D4) = v5;
            *(f32 *) (lbl_8038640C + 0x1D8) = farg7;
            *(f32 *) (lbl_8038640C + 0x1D8) = lbl_8038A41C;
            *(f32 *) (lbl_8038640C + 0x1C8) = lbl_8038A41C;
            *(f32 *) (lbl_8038640C + 0x1B8) = lbl_8038A41C;
            return (u32) lbl_8038640C;
        }
    }
    return arg0;
}
