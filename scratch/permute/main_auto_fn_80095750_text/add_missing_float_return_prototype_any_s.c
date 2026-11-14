#include "types.h"

u32 fn_8001747C(u32 *, u32, u32, ...);
void *fn_8015FFD4(u32);
void fn_80160030(void *);
extern u32 lbl_8020B780[];
extern u32 lbl_8020B79C[];
extern u8 lbl_802C4410[];
extern u32 lbl_802C9640[];
extern s32 lbl_80385AE4;
extern s32 lbl_80385F40;
extern s32 lbl_80385F44;
extern s32 lbl_80385F48;
extern s32 lbl_80385F4C;
extern void *lbl_80385F50;
extern s32 lbl_80385F54;
extern u32 lbl_80385F58;
extern void *lbl_80385F5C;
extern s32 lbl_80385F60;
extern s32 lbl_80385F64;
extern u32 lbl_80385F68;
extern s32 lbl_80385F6C;
extern s32 lbl_80385F70;
extern s32 lbl_80385F74;
extern s32 lbl_80385F78;

void fn_80095750(u32 arg0, u32 arg1)
{
    u32 *p;
    s32 n;
    void *buf;

    lbl_80385F44 = 0;
    p = lbl_802C9640;
    lbl_802C4410[0x1488] = 0;
    lbl_802C4410[0x2914] = 0;
    lbl_802C4410[0x3DA0] = 0;
    lbl_802C4410[0x522C] = 0;
    lbl_80385F40 = 0;
    for (n = 0x61; n != 0; n--) {
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        p[4] = 0;
        p[5] = 0;
        p[6] = 0;
        p[7] = 0;
        p[8] = 0;
        p[9] = 0;
        p[10] = 0;
        p[11] = 0;
        p[12] = 0;
        p[13] = 0;
        p[14] = 0;
        p[15] = 0;
        p += 16;
    }
    lbl_80385F48 = 0;
    lbl_80385F4C = 0;
    lbl_80385F58 = arg0;
    lbl_80385F54 = 0;
    lbl_80385F78 = 0;
    lbl_80385F74 = 0;
    if (lbl_80385F50 != 0) {
        fn_80160030(lbl_80385F50);
    }
    buf = fn_8015FFD4(lbl_80385F58);
    lbl_80385F50 = buf;
    n = lbl_80385F58 - 1;
    fn_8001747C(lbl_8020B780, (u32) buf, (u32) buf + n);
    lbl_80385F68 = arg1;
    lbl_80385F64 = 0;
    lbl_80385F60 = 0;
    lbl_80385F6C = 0;
    lbl_80385F70 = lbl_80385AE4;
    if (lbl_80385F5C != 0) {
        fn_80160030(lbl_80385F5C);
    }
    /* add `extern f32 fn_8015FFD4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    buf = fn_8015FFD4(lbl_80385F68);
    lbl_80385F5C = buf;
    n = lbl_80385F68 - 1;
    fn_8001747C(lbl_8020B79C, (u32) buf, (u32) buf + n);
}
