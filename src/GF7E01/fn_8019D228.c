#include "types.h"

typedef struct {
    u8 data[0xF8];
} Slot;

extern Slot lbl_8034C570[16];
extern void *memset(void *, int, u32);
extern u32 fn_801A4BC0();
extern void fn_801A4AE4();
extern void fn_8019D40C();
extern void fn_8019D3F0();

u8 *fn_8019D228(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
Slot *p;
u8 *q;
s32 i;

    p = lbl_8034C570;
    for (i = 0; i < 0x10; i++) {
        if (*(s16 *) &p[i] == 0) {
            break;
        }
    }
    if (i == 0x10) {
        return NULL;
    }
    q = (u8 *) &lbl_8034C570[i];
    memset(q, 0, 0xF8);
    *(s16 *) q = 1;
    *(u32 *) (q + 8) = fn_801A4BC0();
    if (*(u32 *) (q + 8) == 0) {
        if (q != NULL) {
            *(u32 *) (q + 8) = 0;
            fn_801A4AE4();
            memset(q, 0, 0xF8);
            *(s16 *) q = 0;
        }
        return NULL;
    }
    *(u32 *) (q + 0x38) = arg0;
    *(u32 *) (q + 0x3C) = arg1;
    *(u32 *) (q + 0x40) = arg2;
    *(u32 *) (q + 0x44) = arg3;
    *(u32 *) (q + 0x78) = (u32) fn_8019D40C;
    *(u32 *) (q + 0x7C) = (u32) q;
    *(u32 *) (q + 0x80) = (u32) fn_8019D3F0;
    *(u32 *) (q + 0x84) = (u32) q;
    *(u32 *) (q + 0xC0) = 0;
    *(s16 *) (q + 0xD4) = 0;
    *(s16 *) (q + 0xD6) = -0x80;
    *(s16 *) (q + 0xD8) = -0x80;
    memset(q + 0xC4, 0, 0x10);
    return q;
}
