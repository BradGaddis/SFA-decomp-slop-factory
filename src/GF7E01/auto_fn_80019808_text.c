typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern void fn_80177E2C();
extern void fn_80177EC8();
extern void fn_80177EF0();
extern void fn_80177E7C();
extern void fn_80177F18();

void fn_80019808(void * p0, f32 *p1, f32 *p2) {
    fn_80177E2C((s32)p0, 1);
    fn_80177EC8((s32)p0, p2[0], p2[1], p2[2]);
    fn_80177EF0((s32)p0, p2[3], p2[4], p2[5]);
    fn_80177E7C((s32)p0, p1[0], p1[1], p1[2]);
    fn_80177F18((s32)p0, 0x80);
}
