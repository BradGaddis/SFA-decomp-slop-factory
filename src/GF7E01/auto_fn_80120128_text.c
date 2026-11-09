#include "types.h"

typedef struct Ent Ent;
struct Ent {
    u8 pad00[0x40];
    u8 unk40[0x68];
    void *unkA8;
    u8 padAC[0x5];
    u8 b0 : 5;
    u8 flag : 1;
    u8 b67 : 2;
    u8 padB2[0xE];
};

s32 fn_8001CDA4(void);
f32 fn_80070990(void *, void *, f32);
u32 fn_8015D214(void *);
void fn_801621B0(void *, f32);

extern const f32 lbl_8038A6D8;
extern const f32 lbl_8038A6DC;

void fn_80120128(void *arg0) {
    Ent *e = *(Ent **)((u8 *)arg0 + 0xC0);
    s32 i = 0;
    f32 lim = lbl_8038A6D8;
    f32 t;
    s32 n;

    while (i < (n = fn_8001CDA4() ? 0x11 : 0x14)) {
        t = fn_80070990(e->unkA8, e->unk40, lbl_8038A6DC);
        if (t > lim) {
            fn_8015D214(e->unk40);
            fn_801621B0(e->unkA8, t);
            e->flag = 1;
        } else {
            e->flag = 0;
        }
        i++;
        e = (Ent *)((u8 *)e + 0xC0);
    }
}
