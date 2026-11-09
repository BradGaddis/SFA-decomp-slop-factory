#include "types.h"

extern u32 lbl_80389704;
extern f32 lbl_80389710;
extern f32 lbl_80389714;
extern f32 lbl_80389718;
extern f32 lbl_8038971C;
extern void fn_800D5908(void *arg0, u32 *p, s32 mask);
extern s32 fn_800D4BA4(void *arg0);

typedef union {
    u32 word;
    u8 bytes[4];
} WordBytes;

s32 fn_800E8940(void *arg0) {
    u32 out;
    void *p;
    WordBytes tmp;
    f32 t;
    f32 v;

    p = *(void **)((u8 *)arg0 + 0xE4);
    if (p != NULL) {
        t = *(f32 *)((u8 *)p + 8);

        v = (t < lbl_80389710) ? lbl_80389710
                               : ((t > lbl_80389714) ? lbl_80389714 : t);


        tmp.word = lbl_80389704;
        tmp.bytes[3] = (u8)(s32)(lbl_80389718 * ((v - lbl_80389710) / lbl_8038971C));
        out = tmp.word;
        fn_800D5908(arg0, &out, 2);
    }
    return fn_800D4BA4(arg0);
}
