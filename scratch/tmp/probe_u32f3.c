typedef unsigned int u32;
typedef int s32;
typedef float f32;

f32 f21(s32 x) { return (f32) x; }
s32 f22(s32 x) { return x / 2; }
f32 f23(s32 x) { return (f32) (x / 2); }
f32 f24(s32 x) { s32 y = x / 2; return (f32) x * 0.5f / 2.0f; }
