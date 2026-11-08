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

extern s32 fn_8001EEC0();
extern s32 fn_80020FD4();
extern s32 fn_800EB088();
extern u32 lbl_80385FA8;

s32 fn_8009B434(s32 p0, s32 p1, s32 p2) { s32 rv = p0; s32 v0, v1, v2, v3, v4, v6, v7; u32 v5; v0 = p2; v1 = p1; v2 = p0; if (*(u8 *)((char *)p1 + 42) == 0) { goto L_8009B46C; } rv = 0; goto L_8009B520; L_8009B46C: if (*(s16 *)((char *)v2 + 222) > 0) { goto L_8009B480; } rv = 0; goto L_8009B520; L_8009B480: v3 = fn_8001EEC0(v1); v7 = v3; if (v3 <= 0) { goto L_8009B51C; } *(u16 *)((char *)v2 + 226) = *(u16 *)((char *)v2 + 226) + v3; *(u16 *)((char *)v2 + 222) = (*(s16 *)((char *)v2 + 222) - v3); v4 = fn_800EB088(v0 + 8, *(u8 *)((char *)v1 + 42), 5, 0); v5 = lbl_80385FA8; if ((u32)v5 == 0) { goto L_8009B4D0; } *(u8 *)((char *)v5 + 329) = 1; L_8009B4D0: *(u16 *)((char *)v2 + 284) = 4; v7 = v5; if (*(s16 *)((char *)v2 + 222) > 0) { goto L_8009B51C; } v6 = fn_80020FD4(v2, 6, v1, v0); *(u16 *)((char *)v2 + 282) = 1; *(u16 *)((char *)v2 + 222) = 0; *(u32 *)((char *)v2 + 276) = 15360; *(u16 *)((char *)v2 + 6) = ((u32)*(u16 *)((char *)v2 + 6) & 0xfffffffd); v7 = 0; L_8009B51C: rv = 0; L_8009B520: return rv; }
