#include "types.h"

typedef struct {
    u8 pad00[0x06];
    u16 f06;
    u8 pad08[0x0E - 0x08];
    u16 f0e;
    u8 pad10[0x1C - 0x10];
    void *f1c;
    void *f20;
    u8 pad24[0x2C - 0x24];
    void *f2c;
    u8 pad30[0x38 - 0x30];
    void *f38;
    void *f3c;
    u32 f40;
    f32 f44;
    u8 pad48[0x4C - 0x48];
    u16 f4c;
} P;

extern "C" u8 lbl_802B2900[];
extern "C" u8 lbl_802A2B60[];
extern "C" u8 lbl_80229120[];
extern "C" u8 lbl_8020A750[];

extern "C" f32 lbl_80387D08;

extern "C" P *fn_8003D1D4(void *, void *, s32, u32);
extern "C" void fn_8001A8AC(void);
extern "C" void fn_80016FA8(void);
extern "C" void fn_80018960(void);
extern "C" void fn_80067F84(void);
extern "C" void fn_8005760C(void);
extern "C" void fn_80044770(void);
extern "C" void fn_80095750(u32, u32);
extern "C" void fn_800714F8(void);
extern "C" void fn_80071E58(void);
extern "C" void fn_800A984C(void);
extern "C" void fn_800B1578(void);
extern "C" void fn_80019344(s32);
extern "C" void fn_800954EC(s32, s32);
extern "C" void fn_80068420(s32);
extern "C" void fn_80017958(s32);
extern "C" void fn_800715CC(u8);
extern "C" void fn_8005753C(u8);
extern "C" void fn_800446B8(u8);
extern "C" void fn_80104F84(u8);
extern "C" void fn_8001F1BC(s32, s32);
extern "C" void fn_80020D1C(u8);
extern "C" u32 fn_8001A128(void);
extern "C" void fn_8005F040(void);
extern "C" void fn_8005EFCC(void);
extern "C" void fn_800C6808(P *, s32);

extern "C" P *fn_8005F1D8(void *arg0) {
    P *p;
    s32 i;
    s32 v;
    s16 *tbl;

    tbl = (s16 *)lbl_80229120;
    p = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);
    if (p != 0) {
        p->f0e = 0x50;
        (*p).f1c = lbl_8020A750;
        fn_8001A8AC();
        fn_80016FA8();
        fn_80018960();
        fn_80067F84();
        fn_8005760C();
        fn_80044770();
        fn_80095750(0xCD000, 0x96000);
        fn_800714F8();
        fn_80071E58();
        fn_800A984C();
        fn_800B1578();
        fn_80019344(0xB);
        fn_80019344(6);
        fn_80019344(1);
        fn_80019344(2);
        fn_80019344(0);
        fn_80019344(4);
        fn_80019344(0xA);
        fn_80019344(0x16);
        for (i = 0; i < 4; i++) {
            if ((lbl_802A2B60[0x152] & (1 << i)) != 0) {
                fn_80019344(((s16 *)((u8 *)tbl + 0x64))[lbl_802A2B60[0x143 + i]]);
            }
        }
        fn_800954EC(0xB, 3);
        for (i = 0; i < 4; i++) {
            if ((lbl_802A2B60[0x152] & (1 << i)) != 0) {
                fn_800954EC(((s16 *)((u8 *)tbl + 0x58))[lbl_802A2B60[0x143 + i]], 3);
            }
        }
        fn_80068420(0x1E);
        v = ((s16 *)lbl_80229120)[lbl_802A2B60[0x13E]];
        if (v > 0) {
            fn_80068420(v);
        }
        fn_80017958(0x1E);
        for (i = 0; i < 4; i++) {
            if ((lbl_802A2B60[0x152] & (1 << i)) != 0) {
                v = ((s16 *)((u8 *)tbl + 0x40))[lbl_802A2B60[0x143 + i]];
                if (v > 0) {
                    fn_80017958(v);
                }
            }
        }
        v = ((s16 *)lbl_80229120)[lbl_802A2B60[0x13E]];
        if (v > 0) {
            fn_80017958(v);
        }
        fn_800715CC(lbl_802A2B60[0x13E]);
        fn_8005753C(lbl_802A2B60[0x13E]);
        fn_800446B8(lbl_802A2B60[0x13E]);
        fn_80104F84(lbl_802A2B60[0x13E]);
        fn_8001F1BC(1, 0);
        fn_80020D1C(lbl_802A2B60[0x13E]);
        p->f4c = 0;
        {
            u32 /* add `extern f32 fn_8001A128(s32);` at file scope if retail shows a bare `bl` with no conversion */
 r = fn_8001A128();
            p->f3c = (void *)r;
            p->f38 = (void *)r;
        }
        p->f44 = lbl_80387D08;
        p->f40 = 0xF;
        p->f20 = (void *)fn_8005F040;
        p->f2c = (void *)fn_8005EFCC;
        p->f06 |= 1;
        fn_800C6808(p, 2);
    }
    return p;
}
