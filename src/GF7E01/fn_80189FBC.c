#include "types.h"

typedef struct {
    u8 pad[4];
    f32 f4;
    s16 f8;
} E;

extern E lbl_802FCB48[];

extern u32 fn_8018A220(u8);

u32 fn_80189FBC(u32 a, u16 b, f32 v) {
    u8 idx = a;
    E *e = (E *) ((u8 *) lbl_802FCB48 + (idx << 5));

    if (fn_8018A220(idx) == 0) {
        return 0x80000007;
    }
    e->f4 = v;
    e->f8 = b;
    return 0;
}
