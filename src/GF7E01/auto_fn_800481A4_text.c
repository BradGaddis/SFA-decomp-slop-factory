#include "types.h"

extern const f32 lbl_8038775C;
extern const f32 lbl_80387768;
extern const f32 lbl_8038777C;
__declspec(section ".data") extern u8 lbl_8022791C;

typedef struct {
    u32 *p1A8;
    u32 v1AC;
} Pair;

typedef struct {
    u8 pad0[0x40];
    u8 f40[0x168];
    Pair pair;
    f32 f1B0;
    f32 f1B4;
    u8 pad1B8[0x24];
    u8 f1DC;
} Obj;

extern void fn_800D335C(void *, void *, void *, u32, void *, u32, u32, u32, f32);
extern void fn_800D2EF8(void *, void *);
extern void fn_800D31D8(void *, u32, f32);

void fn_800481A4(Obj *arg0, u32 arg1) {
    u8 tmp[8];
    Pair pair;
    u8 eq;

    arg0->f1B4 = lbl_8038775C;
    if (arg1 != 0) {
        eq = 0;
        if (arg0->pair.p1A8 != NULL && *arg0->pair.p1A8 == arg0->pair.v1AC) {
            eq = 1;
        }
        if (eq == 0) {
            arg0->f1B0 = lbl_80387768;
            fn_800D335C(tmp, &arg0->pair.p1A8, arg0, 0x27, &lbl_8022791C, 0, 0, 1, arg0->f1B0);
            pair = arg0->pair;
            fn_800D2EF8(&pair, arg0->f40);
        }
    } else {
        fn_800D31D8(&arg0->pair.p1A8, 1, lbl_8038777C);
        fn_800D31D8(&arg0->f1DC, 1, lbl_8038777C);
    }
}
