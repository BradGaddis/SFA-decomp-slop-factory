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

extern s32 fn_8014FA7C();
extern s32 fn_801521DC();
extern s32 fn_80152F68();
extern u8 fn_80196B4C[];
extern u8 fn_80196C84[];
extern s32 fn_80197AB4();
extern u8 lbl_80296F80[];
extern u32 lbl_80386B84;
extern u32 lbl_80386B88;

s32 fn_80197918(s32 p0) { s32 rv = p0; u8 stk8[0x10]; s32 v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11, vb1, vb3; s8 vb2; v0 = p0; v1 = fn_80197AB4(); v2 = *((u8 *)((char *)v0 + 4)); if ((s8)v2 != 0) { goto L_8019794C; } v3 = fn_8014FA7C(*((u32 *)((char *)v0 + 0))); *((u32 *)((char *)v0 + 16)) = v3; goto L_80197954; L_8019794C: *((u32 *)((char *)v0 + 16)) = -3; L_80197954: vb1 = (s32)*((u32 *)((char *)v0 + 16)); if (vb1 == -1) { goto L_80197A90; } v4 = *((u8 *)((char *)v0 + 7)); if ((s8)v4 != 0) { goto L_80197A90; } v5 = *((u8 *)((char *)v0 + 8)); if ((s8)v5 != 0) { goto L_80197A90; } v6 = *((u8 *)((char *)v0 + 10)); if ((s8)v6 != 0) { goto L_80197A90; } v7 = *((u8 *)((char *)v0 + 4)); if ((s8)v7 == 0) { goto L_80197A90; } vb2 = *((s8 *)((char *)v0 + 12)); if (vb2 != 2) { goto L_801979F8; } *((u8 *)((char *)v0 + 12)) = 3; v8 = fn_801521DC(*((u32 *)((char *)v0 + 0)), (&stk8), fn_80196C84); if (v8 != -6) { goto L_80197A90; } *((u8 *)((char *)v0 + 8)) = 1; if (lbl_80386B84 == 0) { goto L_80197A90; } v9 = ((s32 (*)())lbl_80386B84)(((s32)((char *)lbl_80296F80 + (*((u32 *)((char *)v0 + 0)) << 3))), lbl_80386B88, (*((u32 *)((char *)v0 + 0)) << 3)); goto L_80197A90; L_801979F8: vb3 = ((s8)*((u8 *)((char *)v0 + 12))); if (vb3 != 0) { goto L_80197A90; } *((u8 *)((char *)v0 + 12)) = 1; v10 = fn_80152F68(*((u32 *)((char *)v0 + 0)), v0 + 64, 0, fn_80196B4C); if (v10 == -128) { goto L_80197A44; } if (v10 == -5) { goto L_80197A44; } if ((u32)(v10 + 3) <= 1) { goto L_80197A44; } if (v10 != -1) { goto L_80197A90; } L_80197A44: if (v10 != -2) { goto L_80197A54; } *((u8 *)((char *)v0 + 9)) = 1; L_80197A54: if (v10 != -5) { goto L_80197A64; } *((u8 *)((char *)v0 + 7)) = 1; L_80197A64: if (lbl_80386B84 == 0) { goto L_80197A90; } v11 = ((s32 (*)())lbl_80386B84)(((s32)((char *)lbl_80296F80 + (*((u32 *)((char *)v0 + 0)) << 3))), lbl_80386B88, (*((u32 *)((char *)v0 + 0)) << 3)); L_80197A90: *((u32 *)((char *)v0 + 56)) = *((u32 *)((char *)v0 + 56)) + 1; rv = 1; L_EXIT: return rv; }
