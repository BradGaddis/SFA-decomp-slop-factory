typedef unsigned int u32;
typedef int s32;
typedef float f32;

f32 f08(u32 x) { return (f32) (x + 0); }
f32 f09(u32 x) { return (f32) (u32) (x & 0xFFFFFFFFu); }
f32 f10(u32 x) { s32 y = x; return (f32) (u32) y; }
f32 f11(u32 x) { return (f32) (u32) (x * 1u); }
f32 f12(u32 x) { return (f32) (x / 1u); }
f32 f13(u32 x) { return (f32) (u32) (x << 0); }
f32 f14(u32 x) { return (f32) (u32) (x | 0u); }
f32 f15(u32 x) { return (f32) (x - 0u); }
f32 f16(u32 x) { return (f32) (u32) (x % 0xFFFFFFFFu); }
f32 f17(u32 x) { u32 y = x + 0u; return (f32) y; }
f32 f18(u32 x) { return 1.0f * (f32) x; }
f32 f19(u32 x) { return (f32) x * 1.0f; }
f32 f20(u32 x) { s32 y = x; return (f32) y; }
