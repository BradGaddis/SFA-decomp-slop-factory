#include "types.h"

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

extern "C" f32 lbl_8038A6DC;
extern "C" f32 lbl_8038A6D8;
extern "C" f32 lbl_8038A728;

extern "C" f32 fn_80070990(void *, void *, f32);
extern "C" void fn_8001DA20(u32, void *);
extern "C" void fn_8002045C(void *, void *);
extern "C" void fn_8015D214(void *);
extern "C" void fn_80019BE0(void);
extern "C" void fn_80019A1C(u32);
extern "C" void fn_80019C50(void *);
extern "C" void fn_80019808(u32, void *, void *);
extern "C" void fn_80019898(u32, u32);
extern "C" void fn_801621B0(void *, f32);
extern "C" void fn_800198B8(void);
extern "C" void fn_80019B90(void);

extern "C" void fn_8011BDA0(u8 *a) {
    Vec3 v2 __attribute__((aligned(16)));
    Vec3 v1 __attribute__((aligned(16)));
    u8 *p;
    f32 f;

    p = a + 0x40;
    if (*(s8 *)(a + 0xC1) != 0) {
        return;
    }
    f = fn_80070990(*(void **)(p + 0x68), p, lbl_8038A6DC);
    if (lbl_8038A6D8 == f) {
        return;
    }
    fn_8001DA20(0, &v2);
    fn_8002045C(&v2, &v2);
    fn_8002045C(&v1, p + 0x30);
    if (v1.z <= v2.z) {
        f = lbl_8038A728;
    }
    fn_8015D214(p);
    fn_80019BE0();
    fn_80019A1C(0);
    fn_80019A1C(1);
    fn_80019C50(a + 0xE0);
    fn_80019808(0, a + 0x108, a + 0xF0);
    fn_80019898(0, 1);
    fn_801621B0(*(void **)(p + 0x68), f);
    fn_800198B8();
    fn_800198B8();
    fn_80019B90();
}
