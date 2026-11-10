#include "types.h"

extern void *lbl_803861D8;
extern void *lbl_803861DC;
extern void *lbl_803861E0;
extern void *lbl_803861E4;

extern u32 fn_800D6E60(u8 *);
extern void fn_800D7268(u32, void *, void *, u32);
extern void fn_800E1948(void *);

/* Advance the global cursor to the next flagged entry of the current node list. */
static inline u8 *next_item(u8 *arg0) {
    void *node;
    u8 *p;
    u32 i;

    while ((node = *(void **)*(void **)(arg0 + 0x30)) != NULL) {
        for (; *(u8 *)(arg0 + 0x34) < *(u8 *)((u8 *)node + 4); (*(u8 *)(arg0 + 0x34))++) {
            if (*(u8 *)((u8 *)node + 5) & (1 << *(u8 *)(arg0 + 0x34))) {
                p = (u8 *)node + 8 + (*(u8 *)(arg0 + 0x35) * *(u8 *)(arg0 + 0x34));
                lbl_803861E4 = *(void **)node ? *(void **)node : NULL;
                return p;
            }
        }
        for (i = 0; i < *(u8 *)(*(u32 *)(arg0 + 0x10) + 0x76); i++) {
            *(void **)(arg0 + 0x30) = *(void **)*(void **)(arg0 + 0x30);
        }
        *(u8 *)(arg0 + 0x34) = 0;
    }
    return NULL;
}

u32 fn_800D8AAC(u8 *arg0) {
    void *node;
    u8 *p;

    *(void **)(arg0 + 0x30) = (void *)(arg0 + 0x2C);
    *(u8 *)(arg0 + 0x34) = 0;
    lbl_803861D8 = *(void **)(arg0 + 4);
    lbl_803861DC = arg0;
    lbl_803861E0 = *(void **)(arg0 + 0x10);

    p = next_item(arg0);
    while (p != NULL) {
        fn_800E1948(next_item(arg0));
        node = *(void **)*(void **)(arg0 + 0x30);
        *(u8 *)((u8 *)node + 5) &= ~(1 << *(u8 *)(arg0 + 0x34));
        if (*(u8 *)((u8 *)(*(void **)*(void **)(arg0 + 0x30)) + 5) == 0) {
            fn_800D7268(*(u32 *)(*(u32 *)(arg0 + 4) + 0x40), arg0 + 0x28,
                        *(void **)*(void **)(arg0 + 0x30),
                        *(u8 *)(*(u32 *)(arg0 + 0x10) + 0x76));
            *(u8 *)(arg0 + 0x34) = 0;
        }
        p = next_item(arg0);
    }
    return fn_800D6E60(arg0 + 0x14);
}
