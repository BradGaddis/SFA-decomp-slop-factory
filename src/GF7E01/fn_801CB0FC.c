#include "types.h"

typedef struct {
    u32 f00;
    u32 f04;
    u32 f08;
    u32 f0c;
    u32 f10;
    u32 f14;
    u32 f18;
} Cfg;

typedef struct {
    u32 f00;
    u32 f04;
    Cfg cfg;
    u32 f24;
    u32 f28;
    u32 f2c;
    u32 f30;
    u32 f34;
    u32 f38;
    u32 f3c;
    u32 f40;
    u32 f44;
    u32 f48;
    u32 f4c;
} Obj;

typedef struct {
    s64 f0;
    s64 f1;
} Pair;

extern Cfg lbl_8036C1B0;
extern void fn_801CB9E8(void);
extern s32 fn_801CEB3C(u32 a, u32 b);
extern s32 fn_801D946C(u32 a, u32 b);
extern void fn_801DC930(u8 *p, u32 v);
extern void fn_801DC928(u8 *p, s32 v);
extern void fn_801DC914(u8 *p, Pair *v);
extern void fn_801DC900(u8 *p, Pair *v);
extern void fn_801DC8EC(u8 *p, Pair *v);
extern void fn_801DC8D8(u8 *p, Pair *v);
extern void fn_801DC8C8(u8 *p, s32 v);
extern void fn_801DF898(s32 v);

s32 fn_801CB0FC(u32 arg0, Obj *arg1) {
    Pair p38;
    Pair p28;
    Pair p18;
    Pair p08;
    u8 *sub;

    if (lbl_8036C1B0.f08 == 0 || lbl_8036C1B0.f18 == 0) {
        return fn_801CEB3C(0, 0xff000c06);
    }
    sub = (u8 *)arg0 + 0x1018;
    arg1->cfg = lbl_8036C1B0;
    arg1->f00 = 0;
    arg1->f04 = 0;
    arg1->f24 = 0xffffffff;
    arg1->f28 = 1;
    arg1->f2c = 0;
    arg1->f30 = 0;
    arg1->f34 = 0;
    arg1->f38 = 0;
    arg1->f3c = (u32)&fn_801CB9E8;
    arg1->f40 = 0;
    arg1->f44 = 0xffffffff;
    arg1->f48 = 0;
    arg1->f4c = 0;
    p38.f0 = fn_801D946C(arg0, 0x3f);
    p38.f1 = 1000000;
    p28.f0 = fn_801D946C(arg0, 0x40);
    p28.f1 = 1000000;
    p18.f0 = fn_801D946C(arg0, 0x41);
    p18.f1 = 1000000;
    p08.f0 = fn_801D946C(arg0, 0x42);
    p08.f1 = 1000000;
    fn_801DC930(sub, 1000000);
    fn_801DC928(sub, fn_801D946C(arg0, 0x48));
    fn_801DC914(sub, &p38);
    fn_801DC900(sub, &p28);
    fn_801DC8EC(sub, &p18);
    fn_801DC8D8(sub, &p08);
    fn_801DC8C8(sub, fn_801D946C(arg0, 0x3e));
    fn_801DF898(fn_801D946C(arg0, 0x3d));
    return 0;
}
