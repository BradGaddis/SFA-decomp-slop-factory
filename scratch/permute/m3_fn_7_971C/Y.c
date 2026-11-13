#include "types.h"

typedef struct Sel {
    u8  pad00[0x38];
    u32* unk38;
    void* unk3C;
    void* unk40;
    void* unk44;
    u32 unk48;
    u8  pad4C[0x18];
    u8  unk64;
    u8  pad65[0xB];
    s32 unk70;
} Sel;

extern Sel* lbl_7_bss_20;
s32 fn_8009F84C(void*);
void* fn_8015FFD4(u32);
void* fn_8009F818(void*, s32);
void fn_8017AF20(void*, u32, s32, s32);
void fn_8_7CDC(void*, u32);
void* fn_8_68C8(void*);
void fn_8_4D70(void*, void*);
void fn_8_4E04(void*);
void fn_8_4E54(void*, void*);
void fn_7_9888(void);
s32 fn_7_971C(s32 arg) {
    Sel* s; u32 id; u32 h; Sel* g; s32 i, off;
    switch (arg) {
    case 0:
        id = 0x10010000;
        s = lbl_7_bss_20;
        h = s->unk48;
        s->unk70 = fn_8009F84C((void*)h);
        {
            u32 *t = (u32*)fn_8015FFD4(s->unk70 * 4);
            *(u32 **)&off = (u32*)((u8*)t);
            i = 0;
            s->unk38 = (u32*)((u8*)t + off);
        }
        for (; i < s->unk70; i++) {
            *(u32*)((u8*)s->unk38 + off) = id;
            fn_8017AF20(fn_8009F818((void*)h, i), id++, 1, 0xFA);
            off += 4;
        }
        break;
    case 1:
        lbl_7_bss_20->unk44 = fn_8009F818((void*)lbl_7_bss_20->unk48, 0);
        lbl_7_bss_20->unk40 = fn_8015FFD4(0x5000);
        fn_8_7CDC(lbl_7_bss_20->unk40, 0x5000);
        g = lbl_7_bss_20;
        g->unk3C = fn_8_68C8(g->unk44);
        fn_8_4D70(g->unk3C, (void*)fn_7_9888);
        fn_8_4E04(g->unk3C);
        lbl_7_bss_20->unk3C = g->unk3C;
        fn_8_4E54(lbl_7_bss_20->unk3C, lbl_7_bss_20->unk38);
        lbl_7_bss_20->unk64 = 1;
        break;
    }
    return 0;
}
