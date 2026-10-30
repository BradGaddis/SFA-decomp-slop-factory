#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u8 *pos;
    u8 *end;
} Stream;

extern Stream *lbl_80386AF0;
extern void fn_8018199C(void);

void fn_80186E00(u32 arg0, u32 arg1, u32 arg2) {
    u32 v;

    if (lbl_80386AF0->pos + 1 > lbl_80386AF0->end) {
        fn_8018199C();
    }
    *lbl_80386AF0->pos++ = 0x61;
    if (lbl_80386AF0->pos + 4 > lbl_80386AF0->end) {
        fn_8018199C();
    }
    *lbl_80386AF0->pos++ = 0xFE;
    *lbl_80386AF0->pos++ = 0xFF;
    *lbl_80386AF0->pos++ = 0xFF;
    *lbl_80386AF0->pos++ = 0;

    if (lbl_80386AF0->pos + 1 > lbl_80386AF0->end) {
        fn_8018199C();
    }
    *lbl_80386AF0->pos++ = 0x61;
    if (lbl_80386AF0->pos + 4 > lbl_80386AF0->end) {
        fn_8018199C();
    }
    *lbl_80386AF0->pos++ = 0x0F;
    *lbl_80386AF0->pos++ = 0;
    *lbl_80386AF0->pos++ = 0;
    *lbl_80386AF0->pos++ = 0;

    if (lbl_80386AF0->pos + 1 > lbl_80386AF0->end) {
        fn_8018199C();
    }
    *lbl_80386AF0->pos++ = 0x61;
    if (lbl_80386AF0->pos + 4 > lbl_80386AF0->end) {
        fn_8018199C();
    }
    v = ((arg0 + 0x80000000U) >> 5) | 0x64000000;
    *lbl_80386AF0->pos++ = (u8)(v >> 24);
    *lbl_80386AF0->pos++ = (u8)(v >> 16);
    *lbl_80386AF0->pos++ = (u8)(v >> 8);
    *lbl_80386AF0->pos++ = (u8)v;

    if (lbl_80386AF0->pos + 1 > lbl_80386AF0->end) {
        fn_8018199C();
    }
    *lbl_80386AF0->pos++ = 0x61;
    if (lbl_80386AF0->pos + 4 > lbl_80386AF0->end) {
        fn_8018199C();
    }
    v = (((arg1 - 0x80000) >> 9) | (arg2 << 10)) | 0x65000000;
    *lbl_80386AF0->pos++ = (u8)(v >> 24);
    *lbl_80386AF0->pos++ = (u8)(v >> 16);
    *lbl_80386AF0->pos++ = (u8)(v >> 8);
    *lbl_80386AF0->pos++ = (u8)v;

    if (lbl_80386AF0->pos + 1 > lbl_80386AF0->end) {
        fn_8018199C();
    }
    *lbl_80386AF0->pos++ = 0x61;
    if (lbl_80386AF0->pos + 4 > lbl_80386AF0->end) {
        fn_8018199C();
    }
    *lbl_80386AF0->pos++ = 0xFE;
    *lbl_80386AF0->pos++ = 0xFF;
    *lbl_80386AF0->pos++ = 0xFF;
    *lbl_80386AF0->pos++ = 0;

    if (lbl_80386AF0->pos + 1 > lbl_80386AF0->end) {
        fn_8018199C();
    }
    *lbl_80386AF0->pos++ = 0x61;
    if (lbl_80386AF0->pos + 4 > lbl_80386AF0->end) {
        fn_8018199C();
    }
    *lbl_80386AF0->pos++ = 0x0F;
    *lbl_80386AF0->pos++ = 0;
    *lbl_80386AF0->pos++ = 0;
    *lbl_80386AF0->pos++ = 0;
}
