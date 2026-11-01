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

extern s32 fn_8003D1D4();
extern u8 fn_801057F8[];
extern s32 fn_80105804();
extern u8 fn_80105CF8[];
extern u8 fn_80105D4C[];
extern s32 fn_80107308();
extern s32 fn_80107390();
extern u8 lbl_802B2900[];
extern u32 lbl_80386360;

void fn_80105758(s32 p0) { s32 v0, v1, v2, v3, v4; v0 = fn_8003D1D4(lbl_802B2900, p0, -1, 1024); v1 = v0; if (v1 == 0) { goto L_801057E4; } *(u16 *)((char *)v1 + 14) = 672; v2 = fn_80107390(v0); *(u32 *)((char *)v1 + 224) = v2; v3 = fn_80107308(*(u32 *)((char *)*(u32 *)((char *)v1 + 224) + 0)); *(u32 *)((char *)v1 + 228) = v3; *(u32 *)((char *)v1 + 32) = (u32)fn_80105D4C; *(u32 *)((char *)v1 + 44) = (u32)fn_80105CF8; *(u32 *)((char *)v1 + 40) = (u32)fn_801057F8; v4 = fn_80105804(v1); *(u16 *)((char *)v1 + 6) = (*(u16 *)((char *)v1 + 6) | 1); lbl_80386360 = v1; L_801057E4: return; }
