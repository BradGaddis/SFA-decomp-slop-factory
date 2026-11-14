typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
extern f32 Ki;

f32 f1(u32 x) { return Ki - (f32)x; }
f32 f2(u32 x) { return Ki - (f32)(x & 1); }
f32 f3(s32 x) { return Ki - (f32)(x & 1); }
f32 f4(u32 x, u32 *p) { *p = x & 1; return Ki - (f32)(x & 1); }
f32 f5(u32 x) { u32 k = x & 1; return Ki - (f32)k; }
f32 f6(u32 x) { return Ki - (f32)(x % 2); }
