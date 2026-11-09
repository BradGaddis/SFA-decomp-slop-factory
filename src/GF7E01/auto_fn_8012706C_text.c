#include "types.h"

typedef struct Rec { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; } Rec;

extern s8 lbl_80386148;
extern u8 *lbl_80386450;

extern s32 fn_800C54D8(void);
extern s32 fn_80057E34(void *);
extern s32 fn_8015FFD4(s32);
extern s32 fn_800C53EC(s32, void *);
extern s32 fn_8001A884(s32, s32, s32, void *);
extern void fn_80127158(void);

void fn_8012706C(s32 arg0) {
    s32 size;
    s32 p;
    s32 ret;

    if (lbl_80386148 != 0) {
        ret = fn_800C54D8();
    } else {
        ret = fn_80057E34(NULL);
    }
    size = (ret + 0x1F) & 0xFFFFFFE0;
    if (size != 0) {
        p = fn_8015FFD4(size);
        if (p != 0) {
            if (lbl_80386148 != 0) {
                ret = fn_800C53EC(p, fn_80127158);
            } else {
                ret = fn_8001A884(p, 0, size, fn_80127158);
            }
            if (ret >= 0) {
                if (arg0 == 0) {
                    *(s32 *)(lbl_80386450 + 0x240) = p;
                    *(s32 *)(lbl_80386450 + 0xC0) = 0;
                    return;
                }
                {
                    Rec *base = (Rec *)lbl_80386450;
                    base[*(s32 *)(lbl_80386450 + 0xC0)].f4 = p;
                }
                *(s32 *)(lbl_80386450 + 0xC0) = *(s32 *)(lbl_80386450 + 0xC0) + 1;
            }
        }
    }
}
