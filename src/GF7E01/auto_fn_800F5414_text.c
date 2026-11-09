#include "types.h"

extern u8 lbl_802D4820[9600];
extern s32 lbl_803862C4;
extern const char lbl_802157C0[];

s32 fn_801FA700(void *, const char *);
void fn_801F7320(char *, const char *, ...);

u8 *fn_800F5414(u8 *arg0) {
    u8 *p;
    s16 i;
    char buf[52];

    p = lbl_802D4820;
    i = 0;
    while (i < lbl_803862C4) {
        if (fn_801FA700(arg0, (const char *)p) == 0) {
            return lbl_802D4820 + i * 0xA0;
        }
        p += 0xA0;
        i++;
    }
    if (fn_801FA700(arg0, "*") != 0) {
        fn_801F7320(buf, lbl_802157C0, arg0);
    }
    return lbl_802D4820;
}
