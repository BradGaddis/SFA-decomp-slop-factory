#include "types.h"

extern void fn_80143B14(s32);
extern s32 fn_801437F4(void);
extern void fn_21_9180(void);
extern void fn_21_9720(void *, s32);
extern s32 fn_80143700(void *);
extern void fn_21_9800(void);
extern s32 fn_801437CC(void);
extern void fn_80143744(void *, s32);
extern void fn_801437DC(void);

typedef struct { u8 data[0xC80]; } Buf;
typedef struct {
    u32 unk0;
    u32 unk4;
    u8 pad8[0x18];
    Buf *buf;
} Obj;

extern Obj lbl_21_bss_8500;

void fn_21_98C0(void) {
    Obj *p = &lbl_21_bss_8500;
    if (fn_801437F4() == 0) fn_80143B14(0);
    fn_21_9180();
    fn_21_9720(p->buf[0].data, 0xC80);
    fn_21_9720(p->buf[1].data, 0xC80);
    p->unk0 = 0;
    p->unk4 = fn_80143700(fn_21_9800);
    if (fn_801437CC() == 0) { fn_80143744(p->buf[0].data, 0x80); fn_801437DC(); }
}
