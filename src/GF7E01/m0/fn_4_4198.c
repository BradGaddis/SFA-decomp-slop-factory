#include "types.h"

typedef struct {
    void *p0;
    void *p1;
    void *p2;
} CVec;

typedef struct {
    s32 count;
    s32 f04;
    void *fn[8];
} CArgs;

typedef struct {
    u8 pad00[0x38];
    s16 f38;
    s16 f3A;
    void *p3C;
    u32 f40;
} Obj;

extern u8 lbl_8029A8B0[];
extern u8 lbl_802A2B60[];
extern const CArgs lbl_4_rodata_148;
extern const f32 lbl_4_rodata_170;

extern void *fn_8001DBB8(s32);
extern void fn_8003E14C(s32, CArgs *, CVec *, f32, u32);

void fn_4_4198(Obj *a) {
    s16 flag;
    s32 i;
    CVec vec;
    CArgs args;
    void *o;
    u32 f;

    flag = 0;
    if (a->p3C != 0) {
        if (*(u32 *) a->p3C != a->f40) {
            a->p3C = 0;
        }
    }

    f = *(u32 *) (lbl_8029A8B0 + a->f38 * 0x98 + 0x10);
    if (f & 0x100) {
        flag = 1;
    }
    if (f & 0x200) {
        flag = -1;
    }
    if (a->p3C == 0 && flag == 0) {
        flag = 1;
    }
    if (flag == 0) {
        return;
    }

    for (i = 0; i < 3; i++) {
        a->f3A = (a->f3A + flag) & 3;
        if ((lbl_802A2B60[0x152] & (1 << a->f3A)) == 0) {
            continue;
        }
        a->p3C = fn_8001DBB8(a->f3A);
        if (a->p3C == 0) {
            continue;
        }
        a->f40 = *(u32 *) a->p3C;
        o = a->p3C;
        args = lbl_4_rodata_148;
        vec.p0 = o;
        vec.p1 = (u8 *) o + 0x80;
        vec.p2 = (u8 *) o + 0x90;
        fn_8003E14C(a->f38, &args, &vec, lbl_4_rodata_170, 0);
        break;
    }
}
