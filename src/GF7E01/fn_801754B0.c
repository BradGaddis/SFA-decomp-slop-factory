#include "types.h"

typedef struct {
    /* 0x00 */ u8 *ptr;
    /* 0x04 */ s32 size;
    /* 0x08 */ u32 unk8;
} Blk_801754B0;

extern u8 lbl_802FB050[];
extern s32 lbl_80386920;
extern void DCFlushRange(s32, s32);

void fn_801754B0(u8 *arg0, u8 *arg1) {
    u8 *base;
    u8 *head;
    u8 *cur;
    Blk_801754B0 *blk;
    s32 size;
    s32 idx;

    size = arg1 - arg0;
    DCFlushRange((s32)arg0, size);
    base = lbl_802FB050;
    idx = lbl_80386920;
    head = *(u8 **)(base + 0x20);
    cur = *(u8 **)(head + 0x14);
    blk = (Blk_801754B0 *)(*(s32 *)(base + idx * 4 + 0x28) - 0xC);
    if (cur == 0) {
        *(u8 **)(head + 0x10) = (u8 *)blk;
    } else {
        *(u8 **)(cur + 4) = (u8 *)blk;
    }
    blk->size = 0;
    blk->ptr = arg0;
    blk->unk8 = size;
    *(u8 **)(head + 0x14) = (u8 *)blk;
    *(u8 **)(base + (idx * 4 + 0x28)) = (u8 *)blk;
}
