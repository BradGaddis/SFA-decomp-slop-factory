#include "types.h"

extern u32 fn_801AA628(u32 *, u32 *, u32 *, u32 *);
extern void fn_801AF1E0(u32, u32, u32);
typedef struct { u8 pad[0x18]; u32 f18; u32 f1C; u32 f20; u8 pad24[4]; u32 f28; } S;
__declspec(section ".data") extern u8 lbl_80219C88;
__declspec(section ".data") extern u8 lbl_80219C90;
void fn_801AD590(S *s, u32 a, u32 b) {
    u32 in[2];
    u32 out[2];
    u32 f;

    f = s->f28;
    s->f1C = a;
    s->f20 = b;
    in[0] = a;
    in[1] = b;
    if (fn_801AA628(in, (u32 *)&lbl_80219C88, (u32 *)&lbl_80219C90, out) == 0) {
        fn_801AF1E0(f, 0, 0);
    } else {
        fn_801AF1E0(f, out[0], out[1]);
    }
    s->f18 = 1;
}
