#pragma optimization_level 3
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;

extern s32 fn_8003D1D4();
extern u8 fn_801020BC[];
extern u8 fn_801020C8[];
extern u8 fn_80102D04[];
extern u8 lbl_802A2B60[];
extern u8 lbl_802B2900[];
extern u32 lbl_80386348;

void fn_80101FF0(s32 p0) { s32 v0; v0 = fn_8003D1D4(lbl_802B2900, p0, -1, 1024); if ((u32)v0 == 0) { goto L_801020AC; } *(u32 *)((char *)v0 + 144) = 0; *(u32 *)((char *)v0 + 148) = 0; *(u32 *)((char *)v0 + 152) = 0; *(u32 *)((char *)v0 + 156) = 0; *(u32 *)((char *)v0 + 144) = 1; *(u32 *)((char *)v0 + 32) = (u32)fn_80102D04; *(u32 *)((char *)v0 + 44) = (u32)fn_801020C8; *(u32 *)((char *)v0 + 40) = (u32)fn_801020BC; *(u16 *)((char *)v0 + 6) = (*(u16 *)((char *)v0 + 6) | 1); lbl_80386348 = v0; *(s8 *)((char *)lbl_802A2B60 + 16) = -1; *(u32 *)((char *)v0 + 160) = 5461; *(u32 *)((char *)v0 + 176) = 5461; *(s8 *)((char *)lbl_802A2B60 + 88) = -1; *(u32 *)((char *)v0 + 164) = 5461; *(u32 *)((char *)v0 + 180) = 5461; *(s8 *)((char *)lbl_802A2B60 + 160) = -1; *(u32 *)((char *)v0 + 168) = 5461; *(u32 *)((char *)v0 + 184) = 5461; *(s8 *)((char *)lbl_802A2B60 + 232) = -1; *(u32 *)((char *)v0 + 172) = 5461; *(u32 *)((char *)v0 + 188) = 5461; L_801020AC: return; }
