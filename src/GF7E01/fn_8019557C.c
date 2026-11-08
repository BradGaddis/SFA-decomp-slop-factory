#pragma optimization_level 3
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;
typedef unsigned long long u64;
typedef signed long long s64;

extern s32 fn_801603CC();
extern u8 fn_80195C04[];
extern u8 fn_80195C08[];
extern s32 fn_801A4E08();
extern s32 fn_801A5020();
extern s32 fn_801A5E94();
extern s32 fn_801A7DC8();
extern s32 fn_801E3EF8();
extern u8 lbl_80335F60[];
extern f32 lbl_8038B0BC;
extern f32 lbl_8038B0C0;
extern void * lbl_8038B0B8;

void fn_8019557C(s32 p0) { s32 v0, v1, v2, v3, v4, v5, v6; u8 *o; v0 = p0; v1 = fn_801A5E94(); v2 = fn_801A7DC8((s32)&lbl_8038B0B8, fn_80195C08, 0); v3 = fn_801A4E08(0); v4 = fn_801A5020(fn_80195C04, 0); v5 = fn_801603CC(lbl_80335F60, 392); o = lbl_80335F60; *(u32 *)(o + 80) = 0; if (v0 == 1) { goto L_801955F4; } *(f32 *)(o + 0) = lbl_8038B0BC; goto L_801955FC; L_801955F4: *(f32 *)(o + 0) = lbl_8038B0C0; L_801955FC: *(u32 *)(o + 4) = 1; *(u32 *)(o + 8) = 1; *(u32 *)(o + 12) = 0; v6 = fn_801E3EF8(o, 1); }
