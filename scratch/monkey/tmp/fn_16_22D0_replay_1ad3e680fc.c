#include "types.h"

extern void fn_16_217C();
extern void fn_16_21BC();
extern void fn_8002010C(void *, s32, s32);
extern void fn_80025FD0(void *, s32, s32, s32);
extern void *fn_8003D1D4(void *, s32, s32, s32);

typedef struct { f32 f00; f32 f04; f32 f08; s16 h0C; s16 h0E; s16 h10; s16 h12; s16 h14; s16 h16; } Row;
typedef struct { u8 hi : 1; u8 lo : 7; } Bits80;
typedef struct { u8 b[5]; } Blob5;

extern Row lbl_16_data_37C[5];
extern u8 lbl_16_bss_260[];
extern Blob5 lbl_16_rodata_140[];
extern u8 lbl_802B2900;

void fn_16_22D0(s32 arg0, s32 arg1) {
    Row *row;
    u8 *cursor;
    u32 *slot;
    u8 *obj;
    s32 i;
    Blob5 tbl;
    obj = (u8 *)arg0;
    cursor = (u8 *)&tbl;
    slot = (u32 *)(lbl_16_bss_260 + arg1 * 0x10);
    row = lbl_16_data_37C;
    i = 0;
    do {
        obj = fn_8003D1D4(&lbl_802B2900, (s32)obj, -1, 0x400);
        if (obj != NULL) {
            fn_8002010C(obj, 2, row->h14);
            if (row->h14 > 0) {
                if (row->h16 >= 0) {
                    *(u16 *)(obj + 0xC8) |= 0x100;
                    fn_80025FD0(obj, row->h16, arg0, 0x1FF);
                    *(u16 *)(obj + 0xC8) |= 0x100;
                }
            }
            *(void **)(obj + 0x20) = (void *)&fn_16_21BC;
            *(void **)(obj + 0x2C) = (void *)&fn_16_217C;
            *(f32 *)(obj + 0x80) = row->f00;
            *(f32 *)(obj + 0x84) = row->f04;
            *(f32 *)(obj + 0x88) = row->f08;
            *(s32 *)(obj + 0x90) = row->h0C;
            *(s32 *)(obj + 0x94) = row->h0E;
            *(s32 *)(obj + 0x98) = row->h10;
            *(s32 *)(obj + 0xE0) = arg0;
            *(s32 *)(obj + 0xA8) = row->h12;
            ((Bits80 *)(obj + 0xB0))->hi = 1;
            *(s8 *)(obj + 0xAC) = 2;
            *(s32 *)(obj + 0xE4) = arg1;
            *(s32 *)(obj + 0xE8) = i;
            tbl = *lbl_16_rodata_140;
            if (i < 5) {
                s8 k = (s8)*cursor;
                if (k != -1) {
                    slot[k] = (u32)(obj + 0x70);
                }
            }
        }
        i++;
        cursor++;
        row++;
    } while (i < 5);
}
