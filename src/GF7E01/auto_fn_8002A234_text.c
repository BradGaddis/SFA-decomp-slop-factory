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

extern s32 fn_8001EE30();
extern s32 fn_800203E4();
extern u8 lbl_802A2B60[];
extern f32 lbl_80387188;
extern f32 lbl_8038718C;
extern f32 lbl_80387190;
extern f64 lbl_80387198;

s32 fn_8002A234(s32 p0, s32 p1) { s32 rv = p0; s32 v0, v1, v2, v4; v0 = p1; v1 = p0; v2 = fn_8001EE30(v0); if (v2 != 0) { goto L_8002A268; } rv = 0; goto L_8002A2E4; L_8002A268: if (v2 >= 0) { goto L_8002A2A8; } *(f32 *)((char *)v1 + 244) = (lbl_80387188 + (((f32)(fn_800203E4(30))) / lbl_8038718C)); goto L_8002A2B0; L_8002A2A8: *(f32 *)((char *)v1 + 244) = lbl_80387190; L_8002A2B0: *(u8 *)((char *)v1 + 252) = 1; v4 = (s32)lbl_802A2B60[317]; if (lbl_802A2B60[317] != 1) { goto L_8002A2D4; } *(u16 *)((char *)v1 + 256) = *(u8 *)((char *)v0 + 42); v4 = *(u8 *)((char *)v0 + 42); L_8002A2D4: *(u16 *)((char *)v1 + 6) = ((u32)*(u16 *)((char *)v1 + 6) & 0xfffffffd); rv = 0; L_8002A2E4: return rv; }
