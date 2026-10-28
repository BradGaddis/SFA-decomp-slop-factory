#include "types.h"

extern void fn_801B1F00(void);
extern void fn_801B21B0(void);

typedef struct {
    s32 f0;
    u8 pad[0xFC];
} Entry;

typedef struct {
    void (*cb)(u32, u32);
    u32 arg;
    u32 cmd;
    s32 count;
    Entry entry[1];
} Handler;

__declspec(section ".data") extern Handler *lbl_8036A4E8;
__declspec(section ".data") extern u32 *lbl_8036A4E0;

void fn_801B2540(void) {
    Handler *h;
    Entry *p;
    s32 st;
    s32 i;
    s32 n;

    h = lbl_8036A4E8;
    n = h->count;
    p = h->entry;
    for (i = 0; i < n; i++) {
        if (p->f0 == 1) {
            goto next;
        }
        lbl_8036A4E0 = (u32 *)p;
        if (p == NULL) {
            st = -1;
        } else if (p->f0 == 1) {
            st = -1;
        } else {
            st = 0;
        }
        if (st != 0) {
            h = lbl_8036A4E8;
            h->cmd = 0xFF020103;
            if (h->cb != NULL) {
                h->cb(h->arg, 0xFF020103);
            }
        } else {
            p->f0 = 1;
        }
    next:
        p++;
    }
    fn_801B1F00();
    fn_801B21B0();
}
