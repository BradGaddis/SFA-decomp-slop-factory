#include "types.h"

extern const u32 lbl_8038A7E0;
extern const u32 lbl_8038A7D8;
extern const u16 lbl_8038A7DC;
extern const f32 lbl_8038A7F4;
extern const f32 lbl_8038A80C;
extern u8 lbl_8021D220[];

void fn_800C9BF0(void *, s32, void *, void *, void *, void *, f32);

void fn_80123C54(void *a, void *b, void *c, void *d, s32 mode, f32 x) {
    struct {
        u32 b;
        u16 c;
    } t;
    u32 q;
    void *qp;
    s32 id;

    switch (mode) {
    case 0:
        id = 0xa6;
        break;
    case 2:
        id = 0xa6;
        break;
    case 3:
        id = 0x10e;
        break;
    default:
        id = 0x10d;
        break;
    }
    qp = &q;
    t.b = lbl_8038A7D8;
    t.c = lbl_8038A7DC;
    q = lbl_8038A7E0;
    fn_800C9BF0(a, id, c ? c : (void *) lbl_8021D220,
                d ? d : (void *) &t, b, qp,
                x != lbl_8038A80C ? x : lbl_8038A7F4);
}
