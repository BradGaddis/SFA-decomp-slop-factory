#include "types.h"

typedef struct {
    u8 pad00[0x0E];
    s8 field_0E;
    u8 pad0F[0x81];
    u32 field_90;
    u32 field_94;
    s16 field_98;
    u8 pad9A[0x4E];
    u32 field_E8;
    u32 field_EC;
    u32 field_F0;
    u32 field_F4;
} Obj;

extern void fn_8019BCD8(Obj *);
extern void salMalloc(Obj *);
extern void fn_8019D4B8(Obj *);
extern void fn_8019A1AC(Obj *);
extern void fn_8019AD24(Obj *);
extern void fn_80199218(Obj *);



void fn_8019BBFC(Obj *arg0) {
    s32 d;
    s32 a2;
    u32 n;

    if (arg0->field_98 == 0) {
        fn_8019BCD8(arg0);
    } else if (arg0->field_98 == 0xA) {
        salMalloc(arg0);
    } else if (arg0->field_98 == 2) {
        fn_8019D4B8(arg0);
    } else if (arg0->field_98 == 3) {
        fn_8019A1AC(arg0);
    } else if (arg0->field_98 == 4) {
        fn_8019AD24(arg0);
    } else if (arg0->field_98 == 1) {
        fn_80199218(arg0);
    }
    if (arg0->field_F0 != 0) {
        n = arg0->field_90;
        d = arg0->field_94 - arg0->field_E8;
        if (d < 0) {
            d = 0x7FFFFFFF - arg0->field_E8 + arg0->field_94;
        }
        a2 = arg0->field_0E * (n << 1);
        ((void (*)(u32, s32, s32)) arg0->field_F0)(arg0->field_F4, d, a2);
        arg0->field_E8 = arg0->field_94;
    }
}
