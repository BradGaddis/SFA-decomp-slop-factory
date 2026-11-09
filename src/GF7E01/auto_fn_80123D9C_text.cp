#include "types.h"

extern "C" {

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    f32 unkC;
} Vec_80123D9C;

typedef struct {
    u32 a;
    u32 b;
} Pair_80123D9C;

extern const f32 lbl_8038A7F4;
extern const f32 lbl_8038A80C;
extern const f32 lbl_8038A868;

extern void fn_8009145C(s32, s32, u32, u32, f32, f32);
extern void fn_80160E14(void *, s32, void *);
extern void fn_800D335C(void *, u32, u32, s32, s32, u32, u32, u32, f32);
extern void fn_800D2044(void *, u32);

void fn_80123D9C(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    Vec_80123D9C v __attribute__((aligned(16)));
    Pair_80123D9C p2;
    Pair_80123D9C p1;
    Pair_80123D9C p;
    f32 s;

    fn_8009145C(arg2, arg0, 0, 0, lbl_8038A7F4, lbl_8038A80C);
    fn_80160E14((void *) arg1, -1, &v);
    if (lbl_8038A80C != v.unkC) {
        s = lbl_8038A868 * v.unkC;
    } else {
        s = lbl_8038A7F4;
    }
    fn_800D335C(&p1, 0, 0, arg3, arg0, 0, 0, 1, s);
    /* Retail keeps a second, otherwise dead 8-byte copy of the handle at
     * 0x20 before the live one at 0x10; the volatile word stores keep it and
     * the shared temporaries keep the single pair of loads. */
    u32 b = p1.b;
    u32 a = p1.a;

    ((volatile u32 *) &p2)[0] = a;
    ((volatile u32 *) &p2)[1] = b;
    p.a = a;
    p.b = b;
    fn_800D2044(&p, 1);
}

}
