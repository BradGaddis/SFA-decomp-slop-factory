#pragma optimization_level 3
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;

extern s32 fn_8003D75C();
extern s32 fn_800A2404();

void fn_8002AFDC(s32 p0) { s32 v0, v1, v2, v3; v0 = p0; fn_8003D75C(); if ((u32)*(u32 *)((char *)v0 + 192) == 0) { goto L_8002B014; } if (*(u32 *)((char *)*(u32 *)((char *)v0 + 192) + 0) != *(u32 *)((char *)v0 + 196)) { goto L_8002B014; } v2 = *(u32 *)((char *)v0 + 192); goto L_8002B018; L_8002B014: v2 = 0; L_8002B018: if ((u32)v2 == 0) { return; } fn_800A2404(v0, 1, *(u8 *)((char *)v2 + 230), *(u32 *)((char *)v2 + 0)); }
