#include "types.h"

typedef struct UnkC535C {
    u8 pad_00[0x38];
    s32 f38;                 /* 0x38 */
    s32 f3C;                 /* 0x3C */
    s32 count;               /* 0x40 */
    s32 f44;                 /* 0x44 */
    u8 pad_48[0x4C - 0x48];
    s32 f4C;                 /* 0x4C */
    s32 f50;                 /* 0x50 */
    u8 pad_54[0x64 - 0x54];
    s32 *f64;                /* 0x64 */
    u8 pad_68[0x75 - 0x68];
    s8 f75;                  /* 0x75 */
    u8 pad_76[0x80 - 0x76];
    u8 flags[0x40];          /* 0x80 */
    s32 a[0x40];             /* 0xC0 */
    s32 b[0x48];             /* 0x1C0 */
    s32 c[0x48];             /* 0x2E0 */
} UnkC535C;

extern UnkC535C *lbl_8038614C;

s32 fn_800C535C(s32 arg0, s32 arg1, s32 arg2) {
    if (lbl_8038614C == NULL) {
        return 0;
    }
    if (lbl_8038614C->count >= 0x40) {
        return -1;
    }
    lbl_8038614C->flags[lbl_8038614C->count] = 1;
    lbl_8038614C->a[lbl_8038614C->count] = arg0;
    lbl_8038614C->b[lbl_8038614C->count] = arg1;
    lbl_8038614C->c[lbl_8038614C->count] = arg2;
    lbl_8038614C->count++;
    return lbl_8038614C->count - 1;
}

s32 fn_800C53EC(s32 arg0, s32 arg1) {
    if (lbl_8038614C == NULL) {
        return 0;
    }
    if (lbl_8038614C->count >= 0x40) {
        return -1;
    }
    lbl_8038614C->flags[lbl_8038614C->count] = 0;
    lbl_8038614C->a[lbl_8038614C->count] = arg0;
    lbl_8038614C->c[lbl_8038614C->count] = arg1;
    lbl_8038614C->count++;
    return lbl_8038614C->count - 1;
}

s32 fn_800C5468(void) {
    if (lbl_8038614C == NULL) {
        return 0;
    }
    if (lbl_8038614C->f75 == 0) {
        if (lbl_8038614C->f38 >= 0) {
            return lbl_8038614C->f4C;
        }
        return 0;
    }
    return lbl_8038614C->f50 + lbl_8038614C->f64[lbl_8038614C->f3C + 1] -
           lbl_8038614C->f64[lbl_8038614C->f44 + 2];
}

s32 fn_800C54D8(void) {
    if (lbl_8038614C == NULL || lbl_8038614C->f75 == 0) {
        return 0;
    }
    return lbl_8038614C->f64[lbl_8038614C->count + 2] -
           lbl_8038614C->f64[lbl_8038614C->count + 1] - 0x20;
}

s32 fn_800C551C(s32 arg0) {
    if (lbl_8038614C == NULL || lbl_8038614C->f75 == 0) {
        return 0;
    }
    return lbl_8038614C->f64[lbl_8038614C->count + arg0 + 2] -
           lbl_8038614C->f64[lbl_8038614C->count + arg0 + 1] - 0x20;
}

u8 fn_800C5564(void) {
    return (u8) ((lbl_8038614C->f38 < 0) || (lbl_8038614C->f75 != 0));
}
