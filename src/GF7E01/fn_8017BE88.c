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

extern s32 fn_801778A0();
extern u8 fn_8017C148[];
extern s32 fn_801EF160();
extern u8 lbl_80295AD4[];
extern u8 lbl_80295AFC[];
extern u8 lbl_80295B44[];
extern u8 lbl_80295B6C[];
extern u8 lbl_80295B78[];
extern u8 lbl_80295C34[];

s32 fn_8017BE88(s32 p0, s32 p1) { s32 rv = p0; s32 v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11, stk20; v0 = p1; v1 = p0; if (v1 == 0) { goto L_8017BFC0; } *((u32 *)((char *)v1 + 0)) = (u32)lbl_80295B78; v3 = *((u32 *)((char *)v1 + 4)); if ((u32)*((u32 *)((char *)v1 + 4)) == (u32)0) { goto L_8017BED8; } v3 = *((u32 *)((char *)v1 + 4)); if ((u32)*((u32 *)((char *)v1 + 4)) == (u32)0) { goto L_8017BED8; } v2 = ((s32 (*)())*(u32 *)((char *)*(u32 *)((char *)*((u32 *)((char *)v1 + 4)) + 72) + 8))(*((u32 *)((char *)v1 + 4)), 1); v3 = v2; L_8017BED8: v5 = *((u32 *)((char *)v1 + 8)); if ((u32)*((u32 *)((char *)v1 + 8)) == (u32)0) { goto L_8017BEFC; } v5 = *((u32 *)((char *)v1 + 8)); if ((u32)*((u32 *)((char *)v1 + 8)) == (u32)0) { goto L_8017BEFC; } v4 = ((s32 (*)())*(u32 *)((char *)*(u32 *)((char *)*((u32 *)((char *)v1 + 8)) + 140) + 8))(*((u32 *)((char *)v1 + 8)), 1); v5 = v4; L_8017BEFC: v7 = *((u32 *)((char *)v1 + 12)); if ((u32)*((u32 *)((char *)v1 + 12)) == (u32)0) { goto L_8017BF20; } v7 = *((u32 *)((char *)v1 + 12)); if ((u32)*((u32 *)((char *)v1 + 12)) == (u32)0) { goto L_8017BF20; } v6 = ((s32 (*)())*(u32 *)((char *)*(u32 *)((char *)*((u32 *)((char *)v1 + 12)) + 108) + 8))(*((u32 *)((char *)v1 + 12)), 1); v7 = v6; L_8017BF20: if ((u32)*((u32 *)((char *)v1 + 16)) == (u32)0) { goto L_8017BF38; } v8 = fn_801EF160(*((u32 *)((char *)v1 + 16)), fn_8017C148); L_8017BF38: v9 = (v1 + 76); if ((v1 + 76) == 0) { goto L_8017BF74; } *((u32 *)((char *)v1 + 76)) = (u32)lbl_80295AD4; v9 = (s32)lbl_80295AD4; if ((v1 + 76) == 0) { goto L_8017BF74; } *((u32 *)((char *)v1 + 76)) = (u32)lbl_80295AFC; v9 = (s32)lbl_80295AFC; if ((v1 + 76) == 0) { goto L_8017BF74; } *((u32 *)((char *)v1 + 76)) = (u32)lbl_80295B6C; v9 = (s32)lbl_80295B6C; L_8017BF74: v10 = (v1 + 20); if ((v1 + 20) == 0) { goto L_8017BFB0; } *((u32 *)((char *)v1 + 20)) = (u32)lbl_80295B44; v10 = (s32)lbl_80295B44; if ((v1 + 20) == 0) { goto L_8017BFB0; } *((u32 *)((char *)v1 + 20)) = (u32)lbl_80295C34; v10 = (s32)lbl_80295C34; if ((v1 + 20) == 0) { goto L_8017BFB0; } *((u32 *)((char *)v1 + 20)) = (u32)lbl_80295B6C; v10 = (s32)lbl_80295B6C; L_8017BFB0: if (((s16)v0) <= 0) { goto L_8017BFC0; } v11 = fn_801778A0(v1); L_8017BFC0: rv = v1; L_EXIT: return rv; }
