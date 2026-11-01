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

extern s32 fn_8003CFD0();
extern u8 lbl_802B2900[];

void fn_800D5A64(s32 p0, s32 p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7) { s32 v0, v1, v2, v3, v4, v5, v6, v7, v8; v0 = p1; v1 = p0; v2 = p2; v3 = p3; v4 = p4; v5 = p5; v6 = p6; v7 = p7; if ((u32)*(u32 *)((char *)p0 + 420) == (u32)0) { goto L_800D5AB4; } v8 = fn_8003CFD0(lbl_802B2900, *(u32 *)((char *)p0 + 420)); *(u32 *)((char *)v1 + 420) = 0; L_800D5AB4: *(u8 *)((char *)v1 + 424) = v0; if ((u32)*(u8 *)((char *)v1 + 424) == (u32)0) { goto L_800D5AEC; } *(u32 *)((char *)v1 + 396) = v2; *(u32 *)((char *)v1 + 400) = v3; *(u32 *)((char *)v1 + 404) = v4; *(u32 *)((char *)v1 + 408) = v5; *(u32 *)((char *)v1 + 412) = v6; *(u32 *)((char *)v1 + 416) = v7; *(u16 *)((char *)v1 + 68) = (*(u16 *)((char *)v1 + 68) | 2048); return; L_800D5AEC: *(u16 *)((char *)v1 + 68) = ((u32)*(u16 *)((char *)v1 + 68) & 0xfffff7ff); }
