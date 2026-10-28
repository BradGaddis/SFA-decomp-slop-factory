#include "types.h"

typedef struct { u8 a, b, c, d; } B4;

extern "C" B4 lbl_8038B698;

extern "C" void fn_800CDEC0(u8 *p, u8 a, u8 b, u8 c, u8 d) {
    B4 v = lbl_8038B698;
    B4 *q = (B4 *)(p + 8);
    v.a = a;
    v.b = b;
    v.c = c;
    v.d = d;
    q->a = v.a;
    q->b = v.b;
    q->c = v.c;
    q->d = v.d;
}
