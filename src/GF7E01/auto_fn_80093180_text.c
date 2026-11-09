#include "types.h"

extern s32 fn_80014538(void *, void *, void *);
extern s32 fn_80011CCC(void *, void *);
extern s32 fn_8015D214(void *);
extern s32 fn_80162418(s32, void *, f32);

/* 3x4 matrix: the stack temp built by fn_80014538 (0x30 bytes). */
typedef struct {
    f32 m[12];
} Mtx34;

/* 4x4 matrix: one element of the lbl_802CAFF0 transform table (0x40 bytes). */
typedef struct {
    f32 m[16];
} Mtx44;

typedef struct {
    u8 pad0[4];
    s16 count;
    u8 pad6[0x42];
    Mtx34 a[36];
    Mtx34 b[36];
} Ctx;

__declspec(section ".data") extern M2C_UNK lbl_802CAFF0;
__declspec(section ".data") extern M2C_UNK lbl_802CD490;

u32 fn_80093180(u32 arg0, Ctx *arg1, void *arg2, f32 farg0) {
    Mtx34 m;
    s16 n;
    Mtx34 *pb;
    Mtx34 *pa;
    s32 i;

    if (arg1 == 0) {
        return -1U;
    }
    n = arg1->count;
    pa = arg1->a;
    pb = arg1->b;
    for (i = 0; i < n; i++) {
        fn_80014538(&m, pa, pb);
        fn_80011CCC(&((Mtx44 *)&lbl_802CAFF0)[i], &m);
        pb++;
        pa++;
    }
    fn_80011CCC(&lbl_802CD490, arg2);
    fn_8015D214(&lbl_802CD490);
    fn_80162418(arg0, &lbl_802CAFF0, farg0);
    return 0;
}
