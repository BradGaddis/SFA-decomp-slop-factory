#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AF4;
extern void memset(void *, s32, u32);
extern void fn_8003B354(void);
extern void fn_8003D47C(void *, void *);

typedef struct {
    u32 v[8];
} T;

extern T lbl_8020A428;

void fn_8003AF6C(void) {
    T tmp;

    memset(&lbl_802B2900, 0, 0x7C);
    fn_8003B354();
    tmp = lbl_8020A428;
    fn_8003D47C(&lbl_802B2900, &tmp);
    lbl_80385AF4 = 0x1E;
}
