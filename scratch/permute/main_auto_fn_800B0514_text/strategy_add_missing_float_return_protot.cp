#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" u8 *lbl_80386070;
extern "C" const f32 lbl_80388F78;

typedef struct {
    void *p;
    u8 pad[0x18];
    f32 f;
    u8 pad2[0x10];
} Tmp;

extern "C" void fn_801776B8();
extern "C" void fn_80160A74(void *, u32, u32);
extern "C" void fn_80177F4C(void *, void *);
extern "C" void fn_80160F48(u32, s32, u32 *, u32 *);
extern "C" u32 fn_8015FFD4(u32);
extern "C" void fn_80160030(u32);
extern "C" void fn_80160B24(u32);
extern "C" void fn_800B0074(u8 *, u32, u32);

extern "C" u32 fn_800B0514(u8 *arg0, u32 arg1, u32 *arg2) {
    Tmp sp8;
    u32 r28;
    u32 r29;
    u32 i;
    u32 j;
    u32 old1cc;
    u32 old1c8;
    u8 *e;
    u8 *rec;
    u8 *q;
    u8 *dst;
    u8 *src;
    u32 cmd;
    s32 t2;
    u32 t;
    u32 v;
    u32 x;

    if (lbl_80386070 == NULL) {
        return 0;
    }

    M2C_FIELD(arg0, u32 *, 0x20) = M2C_FIELD(arg0, u32 *, 0x20) + (u32) arg0;
    r28 = arg1;
    r29 = 0;

    if (M2C_FIELD(arg0, u32 *, 0x18) != 0) {
        M2C_FIELD(arg0, u32 *, 0x1C) = M2C_FIELD(arg0, u32 *, 0x1C) + (u32) arg0;
        {
            u8 *g = lbl_80386070;
            old1cc = M2C_FIELD(g, u32 *, 0x1CC);
            if (old1cc != 0) {
                old1c8 = M2C_FIELD(g, u32 *, 0x1C8);
            }
            M2C_FIELD(g, u32 *, 0x1C8) = M2C_FIELD(arg0, u32 *, 0x18);
        }
        M2C_FIELD(lbl_80386070, u32 *, 0x1CC) = M2C_FIELD(arg0, u32 *, 0x1C);
        e = (u8 *) M2C_FIELD(lbl_80386070, u32 *, 0x1CC);
        i = 0;
        while (i < M2C_FIELD(arg0, u32 *, 0x18)) {
            if (M2C_FIELD(e, u32 *, 4) != 0) {
                M2C_FIELD(e, u32 *, 4) = M2C_FIELD(e, u32 *, 4) + (u32) arg0;
                switch (M2C_FIELD(e, s8 *, 0)) {
                case 0:
                    fn_801776B8();
                    fn_80160A74((void *)((void *) M2C_FIELD(e, u32 *, 4)),arg1 + (i + 1),1);
                    break;
                }
            }
            i++;
            e += 8;
        }
        if (old1cc != 0) {
            dst = (u8 *) M2C_FIELD(lbl_80386070, u32 *, 0x1CC);
            src = (u8 *) old1cc;
            for (j = 0; (s32) j < (s32) old1c8; j++) {
                if (M2C_FIELD(src, u32 *, 4) != 0) {
                    M2C_FIELD(dst, u8 *, 0) = M2C_FIELD(src, u8 *, 0);
                    M2C_FIELD(dst, u8 *, 1) = M2C_FIELD(src, u8 *, 1);
                    M2C_FIELD(dst, u8 *, 2) = M2C_FIELD(src, u8 *, 2);
                    M2C_FIELD(dst, u8 *, 3) = M2C_FIELD(src, u8 *, 3);
                    M2C_FIELD(dst, u32 *, 4) = M2C_FIELD(src, u32 *, 4);
                }
                if (M2C_FIELD(dst, u32 *, 4) == 0) {
                    for (;;) {
                    }
                }
                dst += 8;
                src += 8;
            }
        }
    }

    e = (u8 *) M2C_FIELD(arg0, u32 *, 0x20);
    i = 0;
    while (i < M2C_FIELD(arg0, u32 *, 0x10)) {
        M2C_FIELD(e, u32 *, 4) = M2C_FIELD(e, u32 *, 4) + (u32) arg0;
        cmd = M2C_FIELD(e, u8 *, 0);
        switch (cmd) {
            case 8:
                rec = (u8 *) M2C_FIELD(e, u32 *, 4);
                if (M2C_FIELD(rec, u32 *, 0xC) != 0) {
                    M2C_FIELD(rec, u32 *, 0xC) = M2C_FIELD(rec, u32 *, 0xC) + (u32) arg0;
                }
                if (M2C_FIELD(arg0, u32 *, 0x18) != 0) {
                    M2C_FIELD(rec, u32 *, 0) = M2C_FIELD(rec, u32 *, 0) + arg1;
                    fn_80177F4C((void *)(&sp8),(void *)((void *)((u32 *)((u8 *) M2C_FIELD(lbl_80386070, u32 *, 0x1CC)
                                                       + M2C_FIELD(rec, u32 *, 4) * 8 - 4))[0]));
                } else {
                    M2C_FIELD(rec, u32 *, 4) = M2C_FIELD(rec, u32 *, 4) + (u32) arg0;
                    M2C_FIELD(rec, u32 *, 0x10) = M2C_FIELD(rec, u32 *, 0x10) + (u32) arg0;
                    M2C_FIELD(rec, u32 *, 8) = M2C_FIELD(rec, u32 *, 8) + (u32) arg0;
                    t = M2C_FIELD(rec, u32 *, 0);
                    M2C_FIELD(rec, u32 *, 0) = r28;
                    r28++;
                    fn_80160A74((void *)((void *) (t + (u32) arg0)),M2C_FIELD(rec, u32 *, 0),1);
                    fn_80177F4C((void *)(&sp8),(void *)((void *) M2C_FIELD(rec, u32 *, 4)));
                }
                sp8.f = lbl_80388F78;
                v = (u32) ((s32) M2C_FIELD(sp8.p, u16 *, 2) >> 1);
                if (v > r29) {
                    r29 = v;
                }
                break;
            case 15:
            case 16:
                rec = (u8 *) M2C_FIELD(e, u32 *, 4);
                if (M2C_FIELD(arg0, u32 *, 0x18) == 0) {
                    M2C_FIELD(rec, u32 *, 8) = M2C_FIELD(rec, u32 *, 8) + (u32) arg0;
                }
                if (M2C_FIELD(rec, u32 *, 0xC) != 0) {
                    M2C_FIELD(rec, u32 *, 0xC) = M2C_FIELD(rec, u32 *, 0xC) + (u32) arg0;
                }
                if (M2C_FIELD(e, u8 *, 0) != 0xF) {
                    break;
                }
                if (M2C_FIELD(arg0, u32 *, 0x18) != 0) {
                    fn_80177F4C((void *)(&sp8),(void *)((void *)((u32 *)((u8 *) M2C_FIELD(lbl_80386070, u32 *, 0x1CC)
                                                       + M2C_FIELD(rec, u32 *, 4) * 8 - 4))[0]));
                } else {
                    M2C_FIELD(rec, u32 *, 4) = M2C_FIELD(rec, u32 *, 4) + (u32) arg0;
                    M2C_FIELD(rec, u32 *, 0x10) = M2C_FIELD(rec, u32 *, 0x10) + (u32) arg0;
                    fn_80177F4C((void *)(&sp8),(void *)((void *) M2C_FIELD(rec, u32 *, 4)));
                }
                sp8.f = lbl_80388F78;
                v = (u32) ((s32) M2C_FIELD(sp8.p, u16 *, 2) >> 1);
                if (v > r29) {
                    r29 = v;
                }
                break;
            case 9:
            case 18:
                rec = (u8 *) M2C_FIELD(e, u32 *, 4);
                if (M2C_FIELD(rec, u32 *, 4) != 0) {
                    M2C_FIELD(rec, u32 *, 4) = M2C_FIELD(rec, u32 *, 4) + (u32) arg0;
                }
                t = M2C_FIELD(rec, u32 *, 0);
                if (t == 0) {
                    break;
                }
                if (M2C_FIELD(arg0, u32 *, 0x18) != 0) {
                    M2C_FIELD(rec, u32 *, 0) = t + arg1;
                } else {
                    M2C_FIELD(rec, u32 *, 0) = r28;
                    r28++;
                    fn_80160A74((void *)((void *) (t + (u32) arg0)),M2C_FIELD(rec, u32 *, 0),1);
                }
                break;
            case 14:
                rec = (u8 *) M2C_FIELD(e, u32 *, 4);
                if (M2C_FIELD(rec, u32 *, 4) != 0) {
                    M2C_FIELD(rec, u32 *, 4) = M2C_FIELD(rec, u32 *, 4) + (u32) arg0;
                }
                break;
            case 10:
                rec = (u8 *) M2C_FIELD(e, u32 *, 4);
                t = M2C_FIELD(rec, u32 *, 0);
                if (t == 0) {
                    break;
                }
                if (M2C_FIELD(arg0, u32 *, 0x18) != 0) {
                    M2C_FIELD(rec, u32 *, 0) = t + arg1;
                } else {
                    M2C_FIELD(rec, u32 *, 0) = r28;
                    r28++;
                    fn_80160A74((void *)((void *) (t + (u32) arg0)),M2C_FIELD(rec, u32 *, 0),1);
                }
                break;
            case 11:
                rec = (u8 *) M2C_FIELD(e, u32 *, 4);
                if (M2C_FIELD(rec, u32 *, 4) != 0) {
                    M2C_FIELD(rec, u32 *, 4) = M2C_FIELD(rec, u32 *, 4) + (u32) arg0;
                }
                t = M2C_FIELD(rec, u32 *, 0);
                if (t == 0) {
                    break;
                }
                if (M2C_FIELD(arg0, u32 *, 0x18) != 0) {
                    M2C_FIELD(rec, u32 *, 0) = t + arg1;
                } else {
                    M2C_FIELD(rec, u32 *, 0) = r28;
                    r28++;
                    fn_80160A74((void *)((void *) (t + (u32) arg0)),M2C_FIELD(rec, u32 *, 0),1);
                }
                q = rec;
                for (j = 0; j < M2C_FIELD(rec, u32 *, 0xC); j++) {
                    if (M2C_FIELD(arg0, u32 *, 0x18) != 0) {
                        M2C_FIELD(q, u32 *, 0x10) = M2C_FIELD(q, u32 *, 0x10) + arg1;
                    } else {
                        t = M2C_FIELD(q, u32 *, 0x10);
                        M2C_FIELD(q, u32 *, 0x10) = r28;
                        r28++;
                        fn_80160A74((void *)((void *) (t + (u32) arg0)),M2C_FIELD(q, u32 *, 0x10),1);
                    }
                    q += 4;
                }
                fn_80160F48(M2C_FIELD(rec, u32 *, 0),-1,(u32 *)(&M2C_FIELD(lbl_80386070, u32 *, 0x40)),(u32 *)(&M2C_FIELD(lbl_80386070, u32 *, 0x44)));
                if (M2C_FIELD(lbl_80386070, u32 *, 0x40) != 0) {
                    x = fn_8015FFD4(M2C_FIELD(lbl_80386070, u32 *, 0x40) * 0xC);
                    M2C_FIELD(rec, u32 *, 0x54) = x;
                    if (x == 0) {
                        if (lbl_80386070 != NULL) {
                            q = (u8 *) M2C_FIELD(arg0, u32 *, 0x20);
                            j = 0;
                            while (j < M2C_FIELD(arg0, u32 *, 0x10)) {
                                dst = (u8 *) M2C_FIELD(q, u32 *, 4);
                                switch (M2C_FIELD(q, u8 *, 0)) {
                                case 11:
                                    if (M2C_FIELD(dst, u32 *, 0x54) != 0) {
                                        fn_80160030(M2C_FIELD(dst, u32 *, 0x54));
                                    }
                                    if (M2C_FIELD(dst, u32 *, 0x58) != 0) {
                                        fn_80160030(M2C_FIELD(dst, u32 *, 0x58));
                                    }
                                    src = dst;
                                    for (i = 0; i < M2C_FIELD(dst, u32 *, 0xC); i++) {
                                        if (M2C_FIELD(src, u32 *, 0x10) != 0) {
                                            fn_80160B24(M2C_FIELD(src, u32 *, 0x10));
                                        }
                                        src += 4;
                                    }
                                    /* fallthrough */
                                case 8:
                                case 9:
                                case 10:
                                case 18:
                                    fn_80160B24(M2C_FIELD(dst, u32 *, 0));
                                    break;
                                }
                                j++;
                                q += 0x30;
                            }
                        }
                        return 3;
                    }
                }
                if (M2C_FIELD(lbl_80386070, u32 *, 0x44) != 0) {
                    /* add `extern f32 fn_8015FFD4(s32);` at file scope if retail shows a bare `bl` with no conversion */
                    x = fn_8015FFD4(M2C_FIELD(lbl_80386070, u32 *, 0x44) * 0xC);
                    M2C_FIELD(rec, u32 *, 0x58) = x;
                    if (x == 0) {
                        if (lbl_80386070 != NULL) {
                            q = (u8 *) M2C_FIELD(arg0, u32 *, 0x20);
                            j = 0;
                            while (j < M2C_FIELD(arg0, u32 *, 0x10)) {
                                dst = (u8 *) M2C_FIELD(q, u32 *, 4);
                                switch (M2C_FIELD(q, u8 *, 0)) {
                                case 11:
                                    if (M2C_FIELD(dst, u32 *, 0x54) != 0) {
                                        fn_80160030(M2C_FIELD(dst, u32 *, 0x54));
                                    }
                                    if (M2C_FIELD(dst, u32 *, 0x58) != 0) {
                                        fn_80160030(M2C_FIELD(dst, u32 *, 0x58));
                                    }
                                    src = dst;
                                    for (i = 0; i < M2C_FIELD(dst, u32 *, 0xC); i++) {
                                        if (M2C_FIELD(src, u32 *, 0x10) != 0) {
                                            fn_80160B24(M2C_FIELD(src, u32 *, 0x10));
                                        }
                                        src += 4;
                                    }
                                    /* fallthrough */
                                case 8:
                                case 9:
                                case 10:
                                case 18:
                                    fn_80160B24(M2C_FIELD(dst, u32 *, 0));
                                    break;
                                }
                                j++;
                                q += 0x30;
                            }
                        }
                        return 4;
                    }
                }
                break;
            case 20:
                rec = (u8 *) M2C_FIELD(e, u32 *, 4);
                if (M2C_FIELD(rec, u32 *, 4) != 0) {
                    M2C_FIELD(rec, u32 *, 4) = M2C_FIELD(rec, u32 *, 4) + (u32) arg0;
                }
                t = M2C_FIELD(rec, u32 *, 0);
                if (t == 0) {
                    break;
                }
                fn_80160F48(t,-1,(u32 *)(&M2C_FIELD(lbl_80386070, u32 *, 0x40)),(u32 *)(&M2C_FIELD(lbl_80386070, u32 *, 0x44)));
                if (M2C_FIELD(lbl_80386070, u32 *, 0x40) != 0) {
                    x = fn_8015FFD4(M2C_FIELD(lbl_80386070, u32 *, 0x40) * 0xC);
                    M2C_FIELD(rec, u32 *, 0x54) = x;
                    if (x == 0) {
                        if (lbl_80386070 != NULL) {
                            q = (u8 *) M2C_FIELD(arg0, u32 *, 0x20);
                            j = 0;
                            while (j < M2C_FIELD(arg0, u32 *, 0x10)) {
                                dst = (u8 *) M2C_FIELD(q, u32 *, 4);
                                switch (M2C_FIELD(q, u8 *, 0)) {
                                case 11:
                                    if (M2C_FIELD(dst, u32 *, 0x54) != 0) {
                                        fn_80160030(M2C_FIELD(dst, u32 *, 0x54));
                                    }
                                    if (M2C_FIELD(dst, u32 *, 0x58) != 0) {
                                        fn_80160030(M2C_FIELD(dst, u32 *, 0x58));
                                    }
                                    src = dst;
                                    for (i = 0; i < M2C_FIELD(dst, u32 *, 0xC); i++) {
                                        if (M2C_FIELD(src, u32 *, 0x10) != 0) {
                                            fn_80160B24(M2C_FIELD(src, u32 *, 0x10));
                                        }
                                        src += 4;
                                    }
                                    /* fallthrough */
                                case 8:
                                case 9:
                                case 10:
                                case 18:
                                    fn_80160B24(M2C_FIELD(dst, u32 *, 0));
                                    break;
                                }
                                j++;
                                q += 0x30;
                            }
                        }
                        return 3;
                    }
                }
                if (M2C_FIELD(lbl_80386070, u32 *, 0x44) != 0) {
                    x = fn_8015FFD4(M2C_FIELD(lbl_80386070, u32 *, 0x44) * 0xC);
                    M2C_FIELD(rec, u32 *, 0x58) = x;
                    if (x == 0) {
                        if (lbl_80386070 != NULL) {
                            q = (u8 *) M2C_FIELD(arg0, u32 *, 0x20);
                            j = 0;
                            while (j < M2C_FIELD(arg0, u32 *, 0x10)) {
                                dst = (u8 *) M2C_FIELD(q, u32 *, 4);
                                switch (M2C_FIELD(q, u8 *, 0)) {
                                case 11:
                                    if (M2C_FIELD(dst, u32 *, 0x54) != 0) {
                                        fn_80160030(M2C_FIELD(dst, u32 *, 0x54));
                                    }
                                    if (M2C_FIELD(dst, u32 *, 0x58) != 0) {
                                        fn_80160030(M2C_FIELD(dst, u32 *, 0x58));
                                    }
                                    src = dst;
                                    for (i = 0; i < M2C_FIELD(dst, u32 *, 0xC); i++) {
                                        if (M2C_FIELD(src, u32 *, 0x10) != 0) {
                                            fn_80160B24(M2C_FIELD(src, u32 *, 0x10));
                                        }
                                        src += 4;
                                    }
                                    /* fallthrough */
                                case 8:
                                case 9:
                                case 10:
                                case 18:
                                    fn_80160B24(M2C_FIELD(dst, u32 *, 0));
                                    break;
                                }
                                j++;
                                q += 0x30;
                            }
                        }
                        return 4;
                    }
                }
                break;
            case 17:
                rec = (u8 *) M2C_FIELD(e, u32 *, 4);
                if (M2C_FIELD(rec, u32 *, 0x14) != 0) {
                    M2C_FIELD(rec, u32 *, 0x14) = M2C_FIELD(rec, u32 *, 0x14) + (u32) arg0;
                }
                break;
            case 2:
                rec = (u8 *) M2C_FIELD(e, u32 *, 4);
                if (M2C_FIELD(rec, u32 *, 8) != 0) {
                    M2C_FIELD(rec, u32 *, 8) = M2C_FIELD(rec, u32 *, 8) + (u32) arg0;
                }
                break;
        default:
            break;
        }
        i++;
        e += 0x30;
    }

    if (arg2 != NULL) {
        *arg2 = r29;
    } else if (r29 != 0) {
        v = r29 * 2;
        x = fn_8015FFD4(r29 << 7);
        M2C_FIELD(arg0, u32 *, 8) = x;
        if (x == 0) {
            return 1;
        }
        x = fn_8015FFD4(v << 5);
        M2C_FIELD(arg0, u32 *, 0xC) = x;
        if (x == 0) {
            fn_80160030(M2C_FIELD(M2C_FIELD(lbl_80386070, u32 *, 0x94), u32 *, 8));
            return 2;
        }
        fn_800B0074(arg0, M2C_FIELD(arg0, u32 *, 8), M2C_FIELD(arg0, u32 *, 0xC));
    }
    return 0;
}
