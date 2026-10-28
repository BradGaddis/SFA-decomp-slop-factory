#include "types.h"

/* GX FIFO writer: file-private ring buffer flushed by fn_8018199C. */
typedef struct {
    u8 pad[8];
    u8 *cur;
    u8 *end;
} Fifo;

extern Fifo *lbl_80386AF0;

/* 16-byte byte table in .data. */
extern u8 lbl_80295DD8[];

void fn_8018199C(void);

#define FIFO_CHECK(n)                                                         \
    do {                                                                      \
        if (lbl_80386AF0->cur + (n) > lbl_80386AF0->end) {                     \
            fn_8018199C();                                                     \
        }                                                                      \
    } while (0)

/* The reservation is a separate statement from the byte store: the retail
   object reloads the writer pointer for each byte and advances it first. */
#define FIFO_PUT(v) (*lbl_80386AF0->cur++ = (u8)(v))

void fn_801862C0(s32 p0, u32 p1, s32 p2, u32 p3, u32 p4, s32 p5, u32 p6) {
    u32 val;

    val = ((u32)((p2 & 7) | ((p1 & 7) << 3)) |
           ((u32)(p2 != 0xFF && !(p2 & 0x100)) << 6) |
           ((u32)lbl_80295DD8[p3 & 0xF] << 7) |
           ((p5 & 7) << 12) |
           ((p4 & 7) << 15) |
           ((u32)(p5 != 0xFF && !(p5 & 0x100)) << 18) |
           ((u32)lbl_80295DD8[p6 & 0xF] << 19) |
           ((u32)((p0 / 2) + 0x28) << 24));

    FIFO_CHECK(1);
    FIFO_PUT(0x61);
    FIFO_CHECK(4);
    FIFO_PUT(val >> 24);
    FIFO_PUT(val >> 16);
    FIFO_PUT(val >> 8);
    FIFO_PUT(val);
}
