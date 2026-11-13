#include "types.h"

typedef struct { f32 x; f32 y; f32 z; } Vec3;

extern Vec3 lbl_802227E0[];

extern __declspec(section ".sdata") u32 lbl_80385C38;
extern __declspec(section ".sdata") u32 lbl_80385C3C;

extern void fn_80177C48(void);
extern u32 fn_80177F38(void *, f32, f32, f32);
extern u32 fn_80177E2C(u32, u32);
extern u32 fn_80177EC8(u32, void *, f32, f32, f32);
extern u32 fn_80177EF0(u32, void *, f32, f32, f32);
extern u32 fn_80177E7C(u32, void *, f32, f32, f32);
extern u32 fn_80177F18(u32, u32);
extern u32 fn_80177DE8(u32, u32);

void fn_80019C7C(void) {
    u32 p;
    p = (u32) lbl_802227E0;
    lbl_80385C38 = 0;
    lbl_80385C3C = 0;
    fn_80177C48();
    fn_80177F38((void *)(p + 0), *(f32 *) (p + 0), *(f32 *) (p + 4), *(f32 *) (p + 8));
    fn_80177E2C(0, 1);
    fn_80177EC8(0, (void *)(p + 0xC), *(f32 *) (p + 0xC), *(f32 *) (p + 0x10), *(f32 *) (p + 0x14));
    fn_80177EF0(0, (void *)(p + 0xC), *(f32 *) (p + 0x18), *(f32 *) (p + 0x1C), *(f32 *) (p + 0x20));
    fn_80177E7C(0, (void *)(p + 0x24), *(f32 *) (p + 0x24), *(f32 *) (p + 0x28), *(f32 *) (p + 0x2C));
    fn_80177F18(0, 0x80);
    fn_80177DE8(0, 1);
}
