#include "types.h"

extern s32 fn_801AAB54();
extern void fn_80136E34(void *, u32);
extern void fn_80136AD4(void *);

typedef struct { u8 pad0[0xC]; s32 fC; u8 pad10[0xC]; s32 f1C; u8 pad20[8]; u8 f28[1]; u8 pad29[0xC77]; s32 fCA0; s32 fCA4; } B;
typedef struct { void (*fn)(s32); s32 arg; } H;

__declspec(section ".data") extern B lbl_80350F48;
__declspec(section ".data") extern u32 lbl_802971C0[];
__declspec(section ".data") extern H lbl_802971D8;

void fn_801A5040(void) {
    B *b;
    s32 v;

    b = &lbl_80350F48;
    while (b->fCA4 == 1) {
        v = b->f1C;
        b->f1C = v + 1;
        if (fn_801AAB54(v) == 0 || b->fC == 1) {
            if (b->fC == 1) {
                b->fC = 0;
                fn_80136E34(b->f28, lbl_802971C0[5]);
            }
            if (lbl_802971D8.fn != 0) {
                lbl_802971D8.fn(lbl_802971D8.arg);
            }
            fn_80136AD4(b->f28);
        }
    }
    b->fCA0 = 1;
}
