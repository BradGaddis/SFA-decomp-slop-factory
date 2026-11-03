typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

extern u8 lbl_802FA0B0[];

extern void fn_8008C92C(Vec *, Vec *, Vec *, f32 *, s32, s32, s32);
extern void fn_80177E7C(s32, f32, f32, f32);
extern void fn_80177EC8(s32, f32, f32, f32);
extern void fn_80177F38(f32, f32, f32);

void fn_800AA800(void)
{
    Vec d;
    Vec c;
    Vec b;
    f32 a[4] __attribute__((aligned(16)));

    c.x = *(f32 *) (lbl_802FA0B0 + 0x30);
    c.y = *(f32 *) (lbl_802FA0B0 + 0x34);
    c.z = *(f32 *) (lbl_802FA0B0 + 0x38);
    fn_8008C92C(&c, &d, &b, a, 0, 2, 0);
    fn_80177E7C(0, b.x, b.y, b.z);
    fn_80177EC8(0, d.x, d.y, d.z);
    fn_80177F38(a[0], a[1], a[2]);
}
