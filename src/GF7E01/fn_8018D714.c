#include "types.h"

typedef struct Elem {
    s32 a;
    s32 b;
    s32 c;
} Elem;

extern u32 fn_8018D624();
extern void fn_80144230();
extern void ARAlloc();
extern void ARQInit();
extern void DCFlushRangeNoSync();
extern u32 fn_801442F4();
extern void fn_80145DD8();
extern void fn_8018CE8C(u32, ...);
extern void fn_80136388();

__declspec(section ".data") extern u8 lbl_80326960[];
__declspec(section ".data") extern M2C_UNK lbl_80386B1C;
extern u8 lbl_8021617C[];
extern s32 lbl_80385A50;
extern s32 lbl_80385A54;
extern s32 lbl_80386B18;
extern u32 lbl_80386B24;

void fn_8018D714(s32 arg0) {
    s32 i;
    s32 v;
    Elem *p;
    u16 *q;
    s32 *r;
    u8 *base = lbl_80326960;

    fn_80144230((u32) &lbl_80386B1C, 2);
    ARAlloc((s32) arg0);
    ARQInit();
    p = (Elem *) (base + 0x1100);
    q = (u16 *) base;
    for (i = 0; i < 0x80; i++) {
        p->a = -1;
        p->b = 0;
        p->c = 0;
        *q++ = 0;
        p++;
    }
    v = lbl_80385A50;
    lbl_80385A54 = v;
    lbl_80386B18 = (s32) (v + arg0);
    lbl_80386B24 = 1;
    r = (s32 *) (base + 0x1700);
    for (i = 0; i < 0x100; i++) {
        *r++ = 0;
    }
    DCFlushRangeNoSync(lbl_80326960 + 0x1700, 0x100);
    fn_80145DD8((u32) (base + 0x100), 0, 0, 1, (u32) (base + 0x1700), fn_801442F4(), 0x100, (u32) fn_8018D624);
    v = fn_801442F4();
    fn_8018CE8C((u32) lbl_8021617C, v);
    while (lbl_80386B24 != 0) {
        fn_80136388();
    }
}
