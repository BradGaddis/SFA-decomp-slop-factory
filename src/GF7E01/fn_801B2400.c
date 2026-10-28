#include "types.h"

typedef struct {
    void (*cb)(u32, u32);
    u32 arg;
    u32 cmd;
} Handler;

typedef struct {
    s32 f0;
    u32 f4;
    u32 f8;
} Obj;

__declspec(section ".data") extern Handler *lbl_8036A4E8;
__declspec(section ".data") extern u32 *lbl_8036A4E0;

s32 fn_801B2400(Obj *p, u32 a, u32 b) {
    Handler *h;
    s32 st;

    if (p == NULL) {
        h = lbl_8036A4E8;
        h->cb = (void (*)(u32, u32))a;
        h->arg = b;
    } else {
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
            h->cmd = 0xFF020101;
            if (h->cb != NULL) {
                h->cb(h->arg, 0xFF020101);
            }
            return 0xFF020101;
        }
        p->f4 = a;
        p->f8 = b;
    }
    return 0;
}
