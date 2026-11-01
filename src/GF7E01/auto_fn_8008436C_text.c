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

extern s32 fn_80011C68();
extern f32 lbl_803882D4;

void fn_8008436C(s32 p0, s32 p1, s32 p2) { s32 v0, v1, v2; f32 c0; v0 = p1; v1 = p0; *(u32 *)((char *)p0 + 724) = p2; if ((u32)p2 == 0) { goto L_800843E0; } if ((u32)(*(u32 *)((char *)*(u32 *)((char *)v1 + 724) + 0) + 65536) == (u32)65535) { goto L_800843E0; } *(u32 *)((char *)v1 + 728) = *(u32 *)((char *)*(u32 *)((char *)v1 + 724) + 0); v2 = fn_80011C68(v1 + 732, ((char *)p2 + 64)); c0 = lbl_803882D4; *(f32 *)((char *)v1 + 792) = c0; *(f32 *)((char *)v1 + 796) = c0; *(f32 *)((char *)v1 + 800) = c0; *(u16 *)((char *)v1 + 804) = 0; *(u16 *)((char *)v1 + 806) = 0; *(u16 *)((char *)v1 + 808) = 0; *(u8 *)((char *)v1 + 932) = v0; return; L_800843E0: *(u32 *)((char *)v1 + 724) = 0; *(u8 *)((char *)v1 + 932) = 0; *(f32 *)((char *)v1 + 328) = (*(f32 *)((char *)v1 + 328) + *(f32 *)((char *)v1 + 792)); *(f32 *)((char *)v1 + 332) = (*(f32 *)((char *)v1 + 332) + *(f32 *)((char *)v1 + 796)); *(f32 *)((char *)v1 + 336) = (*(f32 *)((char *)v1 + 336) + *(f32 *)((char *)v1 + 800)); }
