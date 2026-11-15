#include "types.h"

typedef struct {
    u8 pad[8];
    u8 *fifo;
} GXData;

extern GXData *lbl_80386AF0;
extern const f32 lbl_8038AF80;
extern const f32 lbl_8038AF84;
extern const f32 lbl_8038AF88;

void fn_801891D4(void *arg0, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6) {
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f6;
    f32 temp_f5;
    f32 temp_f9;
    u8 *p;

    if (arg0 == NULL) {
        f2 -= lbl_8038AF80;
    }
    p = lbl_80386AF0->fifo;
    lbl_80386AF0->fifo = p + 1;
    temp_f9 = f3 * lbl_8038AF80;
    *p = 0x10;
    sp1C = temp_f9;
    p = lbl_80386AF0->fifo;
    sp18 = -f4 * lbl_8038AF80;
    lbl_80386AF0->fifo = p + 2;
    *(u16 *) p = 5;
    temp_f6 = lbl_8038AF84 * f6;
    temp_f5 = lbl_8038AF84 * f5;
    sp14 = temp_f6 - temp_f5;
    p = lbl_80386AF0->fifo;
    sp10 = lbl_8038AF88 + (f1 + temp_f9);
    lbl_80386AF0->fifo = p + 2;
    *(u16 *) p = 0x101A;
    spC = lbl_8038AF88 + ((f4 * lbl_8038AF80) + f2);
    sp8 = temp_f6;
    p = lbl_80386AF0->fifo;
    lbl_80386AF0->fifo = p + 4;
    *(u32 *) p = M2C_FIELD(&sp1C, u32 *, 0);
    p = lbl_80386AF0->fifo;
    lbl_80386AF0->fifo = p + 4;
    *(u32 *) p = M2C_FIELD(&sp18, u32 *, 0);
    p = lbl_80386AF0->fifo;
    lbl_80386AF0->fifo = p + 4;
    *(u32 *) p = M2C_FIELD(&sp14, u32 *, 0);
    p = lbl_80386AF0->fifo;
    lbl_80386AF0->fifo = p + 4;
    *(u32 *) p = M2C_FIELD(&sp10, u32 *, 0);
    p = lbl_80386AF0->fifo;
    lbl_80386AF0->fifo = p + 4;
    *(u32 *) p = M2C_FIELD(&spC, u32 *, 0);
    p = lbl_80386AF0->fifo;
    lbl_80386AF0->fifo = p + 4;
    *(u32 *) p = M2C_FIELD(&sp8, u32 *, 0);
}
