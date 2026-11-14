#include "types.h"




#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

typedef struct {
    u8 pad0[8];
    s16 f8;
    u8 pad2[2];
} Entry;

typedef struct {
    u8 pad0[6];
    s16 f6;
} Node;

extern "C" Entry lbl_8022C1E0[];
extern "C" u8 lbl_802A2B60[];
extern "C" u8 lbl_8022BB20[];
extern "C" s16 lbl_8022C364[];
extern "C" f32 lbl_803882D0;
extern "C" const f32 lbl_803882D4;
extern "C" const f32 lbl_80388308;
extern "C" f32 lbl_80388324;
extern "C" f32 lbl_80388338;

extern "C" s32 fn_80015AFC(s32);
extern "C" void fn_8001D100(f32);
extern "C" s32 fn_8001E258(void);
extern "C" void fn_800213AC(u8, s32, s32, s32);
extern "C" s32 fn_8003A290(void *);
extern "C" void fn_80091A44(s32, s32, s32, s32, void *, f32, f32);
extern "C" void fn_80094B80(void *, s32, f32);
extern "C" void fn_80094D18(void *, s32);
extern "C" void fn_8012632C(s32, s32);

extern "C" s32 fn_80083C70(u8 *self, s32 a1, s32 a2, s32 a3)
{
    s32 ret = 0;
    s32 v;
    s32 tgt;
    u8 *tbl;

    if (*(u32 *)(self + 0x104) != 0) {
        a1 = a1 - fn_8003A290((void *)((void *)((void *)((void *)(*(u32 *)(self + 0x104) + 0x98)))));
    }
    if (*(s8 *)(self + 0x216) != 0) {
        goto out;
    }
    if (lbl_803882D4 != *(f32 *)(self + 0x254)) {
        goto out;
    }
    if (a1 <= 0) {
        goto out;
    }
    {
        f32 z = lbl_803882D4;

        *(f32 *)(self + 0x264) = z;
        *(u8 *)(self + 0x219) = 0;
        *(f32 *)(self + 0x26C) = z;
    }
    {
        u32 *p = *(u32 **)(self + 0x38C);
        u32 z = 0;

        if (!(p != 0 && *p == *(u32 *)(self + 0x390))) {
            p = 0;
        }
        if (p != 0) {
            *(u32 *)(self + 0x38C) = z;
        } else {
            *(u32 *)(self + 0x390) = z;
        }
    }
    fn_800213AC(*(u8 *)(self + 0xE6), 0, a3, a2);
    if (*(u32 *)(self + 0x104) != 0) {
        u8 *p = *(u8 **)(self + 0x104);
        s32 n = *(s16 *)(p + 0x22E);

        ((s16 *)(p + 0x228))[n] = 0x2580;
        n++;
        if (n >= 3) {
            n = 0;
        }
        *(s16 *)(*(u8 **)(self + 0x104) + 0x22E) = n;
    }
    tbl = lbl_802A2B60;
    if (*(u8 *)(tbl + 0x13D) == 0 && a3 >= 0 && a3 <= 3 && a3 != *(s8 *)(self + 0x1FA)
        && *(u32 *)(self + 0x130) != 0) {
        v = 0;
        *(u8 *)(*(u32 *)(self + 0x130) + 0x10D) = 1;
    } else {
        v = 0;
        if (a1 > 0) {
            if (fn_8001E258() != 0) {
                *(s16 *)(self + 0xDE) = 0;
                v = 1;
            }
            if (*(s8 *)(self + 0x139) != 0) {
                {
                    s16 t = *(s16 *)(self + 0xDE);

                    if (t > 0) {
                        if (t <= 1) {
                            *(s16 *)(self + 0xDE) = 0;
                            v = 1;
                        } else if (a1 < t) {
                            *(s16 *)(self + 0xDE) = t - a1;
                        } else {
                            *(s16 *)(self + 0xDE) = 1;
                        }
                    }
                }
            } else {
                *(s16 *)(self + 0xDE) = *(s16 *)(self + 0xDE) - a1;
            }
            if (*(s8 *)(self + 0x136) == 3) {
                if (*(s16 *)(self + 0xDE) <= 0x40) {
                    *(s16 *)(self + 0xDE) = 0x40;
                }
            } else {
                if (*(s16 *)(self + 0xDE) <= 0) {
                    *(s16 *)(self + 0xDE) = 0;
                    v = 1;
                }
            }
        }
    }
    *(u8 *)(self + 0x216) = 1;
    if (v != 0) {
        *(u8 *)(self + 0x216) = 1;
        if (*(s8 *)(self + 0x1FE) < 0x13) {
            fn_800213AC(*(u8 *)(self + 0xE6), 1, a3, a2);
            *(u8 *)(self + 0x216) = 1;
            *(u8 *)(self + 0x1FE) = 0x13;
            *(u8 *)(self + 0x1FF) = 0;
            *(u8 *)(self + 0x367) = 1;
            *(s16 *)(self + 0xDE) = 0;
            *(f32 *)(self + 0x260) = lbl_80388324;
            {
                f32 z = lbl_803882D4;

                *(f32 *)(self + 0x268) = z;
                *(f32 *)(self + 0x26C) = z;
            }
            *(u32 *)(self + 0x38C) = 0;
            *(u32 *)(self + 0x390) = 0;
            {
                s32 k;
                Node *n;
                Node *q = (Node *)(self + 0x330);

                k = lbl_8022C1E0[*(s8 *)(self + 0x1FE)].f8;
                n = *(Node **)(self + 0x32C);
                if (k != 1) {
                    if (n->f6 != 0x1E) {
                        fn_80094B80((void *)((void *)((void *)(n))),0x1E,__fres(lbl_80388338));
                        if (k == 0) {
                            fn_80094B80(q, 0x1E, __fres(lbl_80388338));
                        }
                    }
                }
            }
            if (*(u8 *)(tbl + 0x13D) == 0 && *(s8 *)(self + 0x1FA) == 0) {
                fn_8001D100(lbl_80388308);
            }
            fn_80091A44(*(s8 *)(self + 0x1FA), 0xD1, 0, *(s16 *)(lbl_8022C364 + *(s8 *)(self + 0x1FB)),
                        self, lbl_803882D0, lbl_803882D4);
            fn_8012632C(*(s8 *)(self + 0x1FA), 1);
            ret = 4;
            goto out;
        }
    } else {
        keep the source, add -opt nocse so 0xC8 is reloaded per chain {
            *(u8 *)(self + 0x367) = 1;
            *(u8 *)(self + 0x1FE) = 0x12;
            *(u8 *)(self + 0x1FF) = 0;
            v = 2;
            ret = 3;
            {
                s32 k;
                Node *n;
                Node *q = (Node *)(self + 0x330);

                k = lbl_8022C1E0[*(s8 *)(self + 0x1FE)].f8;
                n = *(Node **)(self + 0x32C);
                if (k != 1) {
                    if (n->f6 != 0x1C) {
                        fn_80094D18((void *)((void *)((void *)(n))),0x1C);
                        if (k == 0) {
                            fn_80094D18(q, 0x1C);
                        }
                    }
                }
            }
        } else if (a1 >= 0x64) {
            *(u8 *)(self + 0x1FE) = 0x11;
            *(u8 *)(self + 0x1FF) = 0;
            *(u8 *)(self + 0x367) = 1;
            v = 1;
            ret = 2;
            tgt = 0x1A;
            if ((fn_80015AFC(0) & 1) != 0) {
                tgt = 0x1B;
            }
            {
                s32 k;
                Node *n;
                Node *q = (Node *)(self + 0x330);

                k = lbl_8022C1E0[*(s8 *)(self + 0x1FE)].f8;
                n = *(Node **)(self + 0x32C);
                if (k != 1) {
                    if (n->f6 != tgt) {
                        fn_80094D18((void *)((void *)((void *)(n))),tgt);
                        if (k == 0) {
                            fn_80094D18(q, tgt);
                        }
                    }
                }
            }
        } else if (*(u8 *)(tbl + 0x13D) == 0) {
            *(u8 *)(self + 0x1FE) = 0x11;
            *(u8 *)(self + 0x1FF) = 0;
            *(u8 *)(self + 0x367) = 1;
            v = 0;
            ret = 1;
            tgt = 0x1A;
            if ((fn_80015AFC(0) & 1) != 0) {
                tgt = 0x1B;
            }
            {
                s32 k;
                Node *n;
                Node *q = (Node *)(self + 0x330);

                k = lbl_8022C1E0[*(s8 *)(self + 0x1FE)].f8;
                n = *(Node **)(self + 0x32C);
                if (k != 1) {
                    if (n->f6 != tgt) {
                        fn_80094D18((void *)((void *)((void *)(n))),tgt);
                        if (k == 0) {
                            fn_80094D18(q, tgt);
                        }
                    }
                }
            }
        } else {
            s16 *tab = (s16 *)((u8 *)lbl_8022C1E0 + 8);
            s32 k;

            *(u8 *)(self + 0x1FF) = 9;
            v = 0;
            ret = 1;
            k = tab[*(s8 *)(self + 0x1FE) * 6];
            if ((s16)k == 0) {
                Node *n = *(Node **)(self + 0x32C);
                Node *q = (Node *)(self + 0x330);

                if (k != 1) {
                    if (n->f6 != 2) {
                        fn_80094D18((void *)((void *)((void *)(n))),2);
                        if (k == 0) {
                            fn_80094D18(q, 2);
                        }
                    }
                }
            }
            *(u8 *)(self + 0x1FE) = 1;
            *(u8 *)(self + 0x367) = 0;
            *(u8 *)(self + 0x215) = 0;
            *(u32 *)(self + 0x100) = 0;
            {
                s32 b = *(s8 *)(self + 0x200);

                if ((*(u32 *)(lbl_8022BB20 + b * 0x24 + 0x20) & 0x10) != 0) {
                    if (*(s8 *)(self + 0x3A2) == 0) {
                        s32 kk = tab[*(s8 *)(self + 0x1FE) * 6];
                        Node *n = *(Node **)(self + 0x32C);
                        Node *q = (Node *)(self + 0x330);

                        if (kk != 0) {
                            if (q->f6 != 0x7C) {
                                fn_80094D18(q, 0x7C);
                                if (kk == 1) {
                                    fn_80094D18((void *)((void *)((void *)(n))),0x7C);
                                }
                            }
                        }
                    } else {
                        s32 kk = tab[*(s8 *)(self + 0x1FE) * 6];
                        Node *n = *(Node **)(self + 0x32C);
                        Node *q = (Node *)(self + 0x330);

                        if (kk != 0) {
                            if (q->f6 != b + 0x6B) {
                                fn_80094D18(q, b + 0x6B);
                                if (kk == 1) {
                                    fn_80094D18((void *)((void *)((void *)(n))),b + 0x6B);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (v == 2 || *(u8 *)(tbl + 0x13D) == 0) {
        if (a2 == 0x26) {
            fn_80091A44(*(s8 *)(self + 0x1FA), 0xD2, 0, *(s16 *)(lbl_8022C364 + *(s8 *)(self + 0x1FB)),
                        self, lbl_803882D0, lbl_803882D4);
        } else {
            fn_80091A44(*(s8 *)(self + 0x1FA), 0xD8, 0, *(s16 *)(lbl_8022C364 + *(s8 *)(self + 0x1FB)),
                        self, lbl_803882D0, lbl_803882D4);
        }
    }
    fn_8012632C(*(s8 *)(self + 0x1FA), v);
out:
    return ret;
}
