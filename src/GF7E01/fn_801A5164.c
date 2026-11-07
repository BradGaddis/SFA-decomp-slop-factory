#include "types.h"

extern void fn_80140570();
extern void fn_801AAD04(s32, s32);
extern void fn_8013684C(void *);
__declspec(section ".data") extern u32 lbl_8034AEB0;
typedef struct { u8 pad[0x14]; s32 f14; u8 pad18[0x10]; u8 f28[1]; u8 pad2[0xC6F]; s32 fC98; s32 fC9C; s32 fCA0; } B;
__declspec(section ".data") extern B lbl_80350F48;
typedef struct { void (*fn)(s32); s32 arg; } H;
__declspec(section ".data") extern H lbl_802971D8;
void fn_801A5164(void) {
    B *b;
    H *h;
    s32 a;
    s32 c;

    b = &lbl_80350F48;
    h = &lbl_802971D8;
    while (b->fC9C == 1) {
        fn_80140570();
        c = b->f14;
        a = lbl_8034AEB0;
        c++;
        a++;
        b->f14 = c;
        lbl_8034AEB0 = a;
        fn_801AAD04(a - 1, c);
        if (b->fCA0 == 0) {
            fn_8013684C(b->f28);
            if (h->fn != 0) h->fn(h->arg);
        }
    }
    b->fC98 = 1;
}
