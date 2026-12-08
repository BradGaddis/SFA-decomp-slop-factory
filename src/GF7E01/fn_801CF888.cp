#include "types.h"


typedef void (*Cb1)(u32, u32);
typedef void (*Cb2)(void *, u32);

typedef s32 (*Fn24)(void *, s32);
typedef void (*Fn18)(void *, s32, void *);
typedef void (*Fn20)(void *, s32, void *);

#define VCALL(T, o, off) (*(T)(*(u32 *)(o) + (off)))


extern "C" s32 fn_801CE870(u32, u32, u32, u32, void *);
extern "C" u32 fn_801CD2D8(u32, u32, u32, void *);
extern "C" u32 fn_801B0C68(u32, u32, u32);

extern "C" s32 lbl_8036C610;

typedef struct {
    s32 f0;
    s32 f4;
} Pair24;

typedef struct {
    s32 sp8;
    Pair24 q0;
    Pair24 q1;
    Pair24 q2;
    Pair24 q3;
    u8 pad2C[0x10];
    void *obj;
    Cb1 cb1;
    Cb2 cb2;
    u32 cb2arg;
} Locals;

extern "C" u32 fn_801CF888(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    Locals l;
    s32 r0;
    s32 r24;

    if (fn_801CE870(arg0, arg1, arg2, arg3, &l.sp8) != 0) {
        if (l.sp8 != 0) {
            s32 kind = *(s32 *)(arg0 + 0x1F88);
            if (kind != 8) {
                fn_801CD2D8(arg0, kind, 0, &l.obj);
                if (l.obj != 0) {
                    void *o = l.obj;
                    Cb1 cb1 = l.cb1;
                    Cb2 cb2 = l.cb2;
                    u32 cb2arg = l.cb2arg;
                    r24 = arg3 + 0x12;
                    if (VCALL(Fn24, o, 0x24)(o, 0) < r24) {
                        r0 = 0;
                    } else {
                        VCALL(Fn18, o, 0x18)(o, 0, &l.q3);
                        fn_801B0C68((u32)l.q3.f0, arg2 - 0x12, (u32)l.q3.f4);
                        VCALL(Fn20, o, 0x20)(o, 1, &l.q3);
                        if (l.q3.f4 == 0) {
                            r0 = 0;
                        } else {
                            s32 left = r24 - l.q3.f4;
                            if (left > 0) {
                                VCALL(Fn18, o, 0x18)(o, 0, &l.q2);
                                fn_801B0C68((u32)l.q2.f0, (arg2 - 0x12) + l.q3.f4,
                                            (u32)l.q2.f4);
                                VCALL(Fn20, o, 0x20)(o, 1, &l.q2);
                                if (l.q2.f4 != left) {
                                    lbl_8036C610 += 1;
                                }
                            }
                            r0 = 1;
                        }
                    }
                    if (r0 == 1) {
                        if (cb1 != 0) {
                            cb1(arg0, 0);
                        }
                        if (cb2 != 0) {
                            cb2((void *)cb2arg, 0);
                        }
                    }
                }
            }
        }
        return 1;
    }
    {
        s32 kind = *(s32 *)(arg0 + 0x1F88);
        if (kind == 8) {
            r24 = 1;
        } else {
            fn_801CD2D8(arg0, kind, arg1, &l.obj);
            if (l.obj == 0) {
                r24 = 1;
            } else {
                void *o = l.obj;
                Cb1 cb1 = l.cb1;
                Cb2 cb2 = l.cb2;
                u32 cb2arg = l.cb2arg;
                if (VCALL(Fn24, o, 0x24)(o, 0) < (s32)arg3) {
                    r24 = 0;
                } else {
                    VCALL(Fn18, o, 0x18)(o, 0, &l.q1);
                    fn_801B0C68((u32)l.q1.f0, arg2, (u32)l.q1.f4);
                    VCALL(Fn20, o, 0x20)(o, 1, &l.q1);
                    if (l.q1.f4 == 0) {
                        r24 = 0;
                    } else {
                        s32 left = arg3 - l.q1.f4;
                        if (left > 0) {
                            VCALL(Fn18, o, 0x18)(o, 0, &l.q0);
                            fn_801B0C68((u32)l.q0.f0, arg2 + l.q1.f4, (u32)l.q0.f4);
                            VCALL(Fn20, o, 0x20)(o, 1, &l.q0);
                            if (l.q0.f4 != left) {
                                lbl_8036C610 += 1;
                            }
                        }
                        r24 = 1;
                    }
                }
                if (r24 == 1) {
                    if (cb1 != 0) {
                        cb1(arg0, arg1);
                    }
                    if (cb2 != 0) {
                        cb2((void *)cb2arg, arg1);
                    }
                }
            }
        }
    }
    return (u32)r24;
}
