#include "types.h"

typedef struct LwHdr LwHdr;
typedef struct LwNode LwNode;

struct LwHdr {
    LwHdr *prev;   /* 0x0 */
    LwHdr *next;   /* 0x4 */
    u32    size;   /* 0x8 */
    s32    pool;   /* 0xC */
};

struct LwNode {
    LwNode *prev;  /* 0x0 */
    LwNode *next;  /* 0x4 */
    void   *cb;    /* 0x8 */
    s32    *ref;   /* 0xC */
};

typedef struct LwHand LwHand;

struct LwHand {
    void *cb;      /* node + 0x8 */
    s32  *ref;     /* node + 0xC */
};

extern u32 lbl_8_bss_10;
extern s32 lbl_8_bss_14;
extern u8 *lbl_8_bss_18;
extern s32 lbl_8_bss_1C;
extern u32 *lbl_8_bss_24;
extern LwHdr *lbl_8_bss_28;
extern LwHdr *lbl_8_bss_2C;
extern s32 lbl_8_bss_30;
extern u32 lbl_8_bss_34;

extern char lbl_8_rodata_304[];
extern char lbl_8_rodata_330[];
extern char lbl_8_rodata_364[];

extern void fn_801F75F0(const char *fmt, ...);

#define LW_FREE(P)                                                           \
    do {                                                                     \
        u8 *p_ = (u8 *)(P);                                                  \
        LwHdr *h_ = (LwHdr *)(p_ - 0x10);                                    \
        s32 sz_;                                                             \
        if (!p_) {                                                           \
        } else if (((u32)h_) & 0xF) {                                        \
            fn_801F75F0(lbl_8_rodata_304, p_);                               \
        } else if (h_->pool != 0) {                                          \
            fn_801F75F0(lbl_8_rodata_330, h_->pool, 0);                      \
        } else if (((u32)p_ < lbl_8_bss_10) ||                               \
                   ((u32)p_ >= (u32)(lbl_8_bss_10 + lbl_8_bss_14))) {        \
            fn_801F75F0(lbl_8_rodata_364, lbl_8_bss_10, p_);                 \
        } else {                                                             \
            if (h_->next != NULL) {                                          \
                h_->next->prev = h_->prev;                                   \
            }                                                                \
            if (h_->prev != NULL) {                                          \
                h_->prev->next = h_->next;                                   \
            }                                                                \
            if (lbl_8_bss_2C == h_) {                                        \
                lbl_8_bss_2C = h_->prev;                                     \
            }                                                                \
            sz_ = (s32)(0x10 + (1 << (h_->size + lbl_8_bss_30 + 1)));        \
            if (h_->size >= lbl_8_bss_34) {                                  \
                sz_ = (s32)(0x10 + ((h_->size + 0xF) & ~0xF));               \
            }                                                                \
            if ((u8 *)lbl_8_bss_18 == ((u8 *)h_ + sz_)) {                    \
                lbl_8_bss_18 = (u8 *)h_;                                     \
                lbl_8_bss_1C += sz_;                                         \
            } else if (h_->size >= lbl_8_bss_34) {                           \
                if (lbl_8_bss_28 != NULL) {                                  \
                    lbl_8_bss_28->next = h_;                                 \
                }                                                            \
                h_->next = NULL;                                             \
                h_->prev = lbl_8_bss_28;                                     \
                lbl_8_bss_28 = h_;                                           \
            } else {                                                         \
                h_->prev = (LwHdr *)lbl_8_bss_24[h_->size];                  \
                lbl_8_bss_24[h_->size] = (u32)h_;                            \
            }                                                                \
        }                                                                    \
    } while (0)

void fn_8_8C24(LwNode **arg0, s32 *arg1, LwNode **arg2, LwNode **arg3)
{
    LwNode *first;
    LwNode *last;
    LwNode *node;
    LwNode *popped;

    first = *arg2;
    last = *arg3;
    if (first == last) {
        *arg0 = last;
        return;
    }
    {
        LwNode *h = last->prev;
        first->prev->next = h->next;
        h->next->prev = first->prev;
    }
    while (*arg2 != *arg3) {
        node = *arg2;
        {
            LwHand *w = (LwHand *)((u8 *)node + 8);
            if (w != NULL) {
                if (w->ref != NULL) {
                    s32 cnt = *w->ref - 1;
                    *w->ref = cnt;
                    if (cnt == 0) {
                        LW_FREE(w->ref);
                        if (w->cb != NULL) {
                            ((void (*)(void *, s32)) * ((void **)(*(void **)w->cb) + 2))(w->cb, 1);
                        }
                    }
                    w->ref = NULL;
                    w->cb = NULL;
                }
            }
        }
        popped = *arg2;
        *arg2 = popped->next;
        LW_FREE(popped);
        *arg1 = *arg1 - 1;
    }
    *arg0 = *arg3;
}
