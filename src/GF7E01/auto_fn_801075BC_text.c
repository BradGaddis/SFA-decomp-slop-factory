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
extern s32 fn_800D35D0();
extern s32 fn_80107660();
extern s32 fn_80112178();
extern s32 fn_801136AC();
extern u8 lbl_802A2B60[];
extern u8 lbl_802A2E54[];
extern u8 lbl_802B2900[];
extern u32 lbl_80386378;

void fn_801075BC(s32 p0) { s32 v0, v1, v2, v6; v0 = p0; p0 = fn_8003D1D4(lbl_802B2900, v0, -1, 56);
v1 = (p0); v2 = v1; if (v2 == 0) { goto L_8010764C; } if (lbl_802A2B60[317] != 1) { goto L_80107628; } if (lbl_802A2E54[5] != 7) { goto L_80107620; } v6 = (s32)(fn_80112178(v1, lbl_802A2E54)); goto L_8010762C; L_80107620: v6 = (s32)(fn_80107660(v1, lbl_802A2E54)); goto L_8010762C; L_80107628: v6 = (s32)(fn_801136AC(v1, lbl_802A2B60)); L_8010762C: *(u16 *)((char *)v2 + 6) = (*(u16 *)((char *)v2 + 6) | 1); lbl_80386378 = (s32)(fn_800D35D0(v2, 60, 0)); L_8010764C: return; }
