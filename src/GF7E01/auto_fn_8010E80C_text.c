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

extern s32 fn_80020288();
extern s32 fn_8003D1D4();
extern s32 fn_80104F50();
extern s32 fn_80104F68();
extern u8 fn_8010E968[];
extern s32 fn_8010E9A0();
extern u8 fn_8010EE0C[];
extern u8 fn_8010EF00[];
extern u8 fn_8011000C[];
extern u8 fn_80110010[];
extern u8 fn_801100B0[];
extern s32 fn_8015D1C4();
extern s32 fn_8015D25C();
extern u8 lbl_802B2900[];
extern f32 lbl_8038A2D0;
extern f32 lbl_8038A2D4;
extern f32 lbl_8038A2D8;
extern f32 lbl_8038A2DC;

void fn_8010E80C(s32 p0, s32 p1) { s32 v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11, v12, v13, v14; v0 = p1; v1 = fn_8003D1D4(lbl_802B2900, p0, -1, 1024); v2 = v1; if (v2 == 0) { goto L_8010E950; } *(u16 *)((char *)v2 + 14) = 672; v3 = fn_80104F68(v1); *(u32 *)((char *)v2 + 196) = v3 + (v0 << 7); v4 = fn_80104F50(*(u32 *)((char *)*(u32 *)((char *)v2 + 196) + 4)); *(u32 *)((char *)v2 + 200) = v4; *(u32 *)((char *)v2 + 32) = (u32)fn_8010EF00; *(u32 *)((char *)v2 + 44) = (u32)fn_8010EE0C; *(u32 *)((char *)v2 + 40) = (u32)fn_8010E968; v5 = fn_80020288(v2, 0); v6 = fn_8003D1D4(lbl_802B2900, v2, -1, 1024); v7 = v6; v13 = v6; if (v7 == 0) { goto L_8010E938; } *(u32 *)((char *)v7 + 32) = (u32)fn_801100B0; *(u32 *)((char *)v7 + 44) = (u32)fn_80110010; *(u32 *)((char *)v7 + 40) = (u32)fn_8011000C; v8 = fn_80020288(v6, 0); *(f32 *)((char *)v7 + 128) = lbl_8038A2D0; *(f32 *)((char *)v7 + 132) = lbl_8038A2D4; *(f32 *)((char *)v7 + 136) = lbl_8038A2D8; v9 = fn_8015D1C4(); v10 = fn_8015D25C((char *)v7 + 0xC0); v11 = fn_8015D1C4(); v12 = fn_8015D25C((char *)v7 + 0x100); *(u16 *)((char *)v7 + 6) = (*(u16 *)((char *)v7 + 6) | 1); *(u8 *)((char *)v7 + 325) = 0; *(f32 *)((char *)v7 + 328) = lbl_8038A2DC; v13 = (*(u16 *)((char *)v7 + 6) | 1); L_8010E938: *(u32 *)((char *)v2 + 192) = v7; v14 = fn_8010E9A0(v2); *(u16 *)((char *)v2 + 6) = (*(u16 *)((char *)v2 + 6) | 1); L_8010E950: return; }
