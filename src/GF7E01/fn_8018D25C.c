#include "types.h"

typedef struct Elem {
    s32 a;
    s32 b;
    s32 c;
} Elem;

extern void fn_8018AA20();
extern void fn_8018CE8C(u32, ...);
__declspec(section ".data") extern Elem lbl_80327A60[0x80];
__declspec(section ".data") extern u16 lbl_80326960[0x80];
extern u8 lbl_80216074[];
extern s32 lbl_80385A50;
extern volatile s32 lbl_80385A54;

s32 fn_8018D25C(void) {
    s32 i;
    s32 v;

    fn_8018AA20();
    v = lbl_80385A50;
    {
        Elem *p = lbl_80327A60;
        u16 *q = &lbl_80326960[0];
        for (i = 0; i < 0x80; i++) {
            p->a = -1;
            p->b = 0;
            p->c = 0;
            *q++ = 0;
            p++;
        }
    }
    lbl_80385A54 = v;
    fn_8018CE8C((u32) lbl_80216074, lbl_80385A54);
    return 0;
}
