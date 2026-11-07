#include "types.h"

extern "C" {
extern u8 *lbl_80386390;
extern s32 lbl_80386394;
extern s32 lbl_80386398;
extern void *lbl_8038639C;
extern void *lbl_803863A0;
extern void *lbl_803863A4;
extern f32 fn_8001A598(s32 arg0, void *buf);
extern void fn_80108A84(f32 f);

s32 fn_80108F88(s32 arg0) {
    u8 buf[0x40];
    f32 f;
    s32 n;
    s32 off;

    f = fn_8001A598(arg0, buf);
    if (*(s16 *)(buf + 0x38) == 3) {
        lbl_80386394 = *(s32 *)(lbl_80386390 + 0);
        n = *(s32 *)(lbl_80386390 + 4);
        off = n * 4;
        lbl_80386398 = n;
        lbl_8038639C = lbl_80386390 + 8;
        lbl_803863A0 = lbl_80386390 + off + 8;
        lbl_803863A4 = lbl_80386390 + off + off + 8;
        fn_80108A84(f);
        return 0;
    }
    return 1;
}
}
