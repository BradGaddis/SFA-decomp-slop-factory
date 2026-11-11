#include "types.h"

typedef struct LwHdr LwHdr;

struct LwHdr {
    LwHdr *prev;   /* 0x0 */
    LwHdr *next;   /* 0x4 */
    u32    size;   /* 0x8 */
    s32    pool;   /* 0xC */
};

typedef struct Node4 Node4;

struct Node4 {
    Node4 *prev;   /* 0x0 */
    Node4 *next;   /* 0x4 */
    u32    size;   /* 0x8 */
    u8     pad[0x14];
    void  *cb;     /* 0x20 */
    s32   *ref;    /* 0x24 */
};

typedef struct Owner Owner;

struct Owner {
    s32   count;   /* 0x0 */
    void *arg;     /* 0x4 */
    u8    pad[4];
    void *last;    /* 0xC */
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
extern void fn_8_4C4E4(void *a, void *b);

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

void fn_8_42200(Owner *arg0, Node4 **arg1)
{
    Node4 *node;
    Node4 *q;
    void *cb;

    node = *arg1;
    if (node == (Node4 *)arg0->last) {
        if (node->next != NULL) {
            q = node->next;
            while (q->prev != NULL) {
                q = q->prev;
            }
            *arg1 = q;
        } else {
        again:
            q = *arg1;
            {
                Node4 *t = (Node4 *)(q->size & 0xFFFFFFFE);
                if (q != t->prev) {
                    *arg1 = t;
                    goto again;
                }
                *arg1 = t;
            }
        }
        arg0->last = *arg1;
    }
    fn_8_4C4E4(node, arg0->arg);
    if (((u8 *)node + 0xC != 0) && ((u8 *)((u8 *)node + 0x10) != 0) && ((u8 *)((u8 *)node + 0x10) + 0x10 != 0)) {
        if (node->ref != NULL) {
            s32 cnt = *node->ref - 1;
            *node->ref = cnt;
            if (cnt == 0) {
                LW_FREE(node->ref);
                cb = node->cb;
                if (cb != NULL) {
                    ((void (*)(void *, s32)) * ((void **)(*(void **)cb) + 2))(cb, 1);
                }
            }
            node->ref = NULL;
            node->cb = NULL;
        }
    }
    LW_FREE(node);
    arg0->count = arg0->count - 1;
}
