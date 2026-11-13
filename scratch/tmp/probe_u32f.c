typedef unsigned int u32;
typedef int s32;
typedef float f32;

f32 f01(u32 x) { return (f32) x; }
f32 f02(s32 x) { return (f32) (u32) x; }
f32 f03(u32 x) { u32 y = x; return (f32) y; }
f32 f04(u32 x) { return (f32) x * 0.5f; }
f32 f05(u32 x) { return (f32) x / 2.0f; }
f32 f06(u32 x) { return (f32) ((s32) ((x >> 31) + x) >> 1); }
f32 f07(u32 x) { return (f32) (x >> 1); }
