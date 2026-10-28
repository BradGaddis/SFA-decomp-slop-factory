#include "types.h"

extern void fn_80136E34(void *, u32);
extern void fn_8013684C(void *);
extern void fn_80136690(void *);
extern void fn_801AA9D4();
typedef struct { u8 pad[4]; s32 f4; u8 pad8[0x20]; u8 f28[1]; u8 pad29[0x317]; u8 f340[1]; u8 pad341[0x317]; u8 f658[1]; u8 pad659[0x317]; u8 f970[1]; u8 pad971[0x32B]; s32 fC9C; s32 fCA0; s32 fCA4; s32 fCA8; s32 fCAC; } B;
__declspec(section ".data") extern B lbl_80350F48;
void fn_801A4D48(void) {
    B *p;

    p = &lbl_80350F48;
    if (--p->f4 != 0) return;
    p->fCA4 = 0;
    fn_80136E34(p->f28, 1);
    while (p->fCA0 == 0) {
        fn_8013684C(p->f28);
    }
    fn_80136690(p->f340);
    fn_80136690(p->f658);
    p->fCAC = 0;
    fn_8013684C(p->f970);
    while (p->fCA8 == 0) {
        fn_8013684C(p->f970);
    }
    fn_801AA9D4();
}
