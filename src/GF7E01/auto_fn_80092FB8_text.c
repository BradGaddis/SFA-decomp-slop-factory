#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802CAE80;
__declspec(section ".data") extern M2C_UNK lbl_802CAFF0;
__declspec(section ".sdata") extern s32 lbl_80385F5C;
__declspec(section ".sdata") extern s32 lbl_80385F60;
__declspec(section ".sdata") extern s32 lbl_80385F64;
__declspec(section ".sdata") extern s32 lbl_80385F68;
__declspec(section ".sdata") extern s32 lbl_80385F6C;

typedef struct {
    u8 b[64];
} Rec;

extern s32 fn_8016625C();
extern void fn_80166408();
extern void fn_801668C8();
extern void fn_80014538();
extern void fn_80011CCC();

s32 fn_80092FB8(u32 arg0, u8 *arg1) {
    u8 sp8[56];
    s16 n;
    s32 idx;
    s32 size;
    s32 i;
    s32 base;
    Rec *p;
    u8 *q;
    u8 *p1;
    u8 *r;

    if (!p1) {
        return -1;
    }
    n = *(s16 *) (p1 + 4);
    size = (fn_8016625C(arg0, p1) + 0x1F) & ~0x1F;
    idx = lbl_80385F64;
    if (idx < 0x20 && size < lbl_80385F68 - lbl_80385F60) {
        base = lbl_80385F60;
        lbl_80385F60 = base + size;
        ((u32 *) &lbl_802CAE80)[idx] = lbl_80385F5C + lbl_80385F6C + base;
        lbl_80385F64 = idx + 1;
    } else {
        idx = -1;
    }
    if (idx < 0) {
        goto end;
    }
    r = p1 + 1800;
    q = p1 + 72;
    i = 0;
    p = (Rec *) &lbl_802CAFF0;
    for (; i < n; i++) {
        fn_80014538(sp8, q, r);
        fn_80011CCC(p, sp8);
        q += 48;
        r += 48;
        p++;
    }
    fn_80166408(arg0, ((u32 *) &lbl_802CAE80)[idx]);
    fn_801668C8(arg0, (u8 *) &lbl_802CAFF0);
end:
    return idx;
}
