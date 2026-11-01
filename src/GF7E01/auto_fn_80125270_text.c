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

extern s32 fn_8001F4C0();
extern s32 fn_8002010C();
extern s32 fn_80022CFC();
extern s32 fn_8003CFD0();
extern s32 fn_8003D1D4();
extern u8 fn_80125468[];
extern u8 fn_80125490[];
extern u8 fn_8012555C[];
extern u8 lbl_802A2B60[];
extern u8 lbl_802B2900[];

s32 fn_80125270(s32 p0, s32 p1) { s32 rv = p0; s32 v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11; v0 = p1; v1 = fn_8003D1D4(lbl_802B2900, p0, -1, 288); v2 = v1; v11 = v1; if (v2 == 0) { goto L_8012544C; } v3 = fn_8002010C(v1, 4, 26); *(u16 *)((char *)v2 + 6) = ((u32)*(u16 *)((char *)v2 + 6) & 0xfffc); *(u32 *)((char *)v2 + 32) = (u32)fn_80125490; *(u32 *)((char *)v2 + 40) = (u32)fn_80125468; *(u16 *)((char *)v2 + 266) = *(s16 *)((char *)v0 + 44); *(u32 *)((char *)v2 + 276) = v0; switch ((*(u16 *)((char *)v0 + 2) - 44)) { case 0: goto L_80125310; case 1: goto L_80125318; case 2: goto L_80125320; case 3: goto L_80125328; case 4: goto L_80125330; case 5: goto L_80125338; case 6: goto L_80125340; case 7: goto L_80125348; default: goto L_80125350; } L_80125310: v4 = 27; goto L_80125354; L_80125318: v4 = 17; goto L_80125354; L_80125320: v4 = 18; goto L_80125354; L_80125328: v4 = 20; goto L_80125354; L_80125330: v4 = 21; goto L_80125354; L_80125338: v4 = 26; goto L_80125354; L_80125340: v4 = 24; goto L_80125354; L_80125348: v4 = 26; goto L_80125354; L_80125350: v4 = -1; L_80125354: *(u16 *)((char *)v2 + 264) = v4; v5 = *(s16 *)((char *)v2 + 264); if ((s16)v5 >= 0) { goto L_8012537C; } v6 = fn_8003CFD0(lbl_802B2900, v2); rv = 0; goto L_80125450; L_8012537C: if ((u32)*(u16 *)((char *)v0 + 2) != (u32)49) { goto L_801253B8; } if (((s8)lbl_802A2B60[21]) <= 1) { goto L_801253B8; } v7 = fn_8003CFD0(lbl_802B2900, v2); rv = 0; goto L_80125450; L_801253B8: if ((s16)v5 == 24) { goto L_80125400; } v8 = fn_80022CFC(v0 + 16, ((u32)v5 & 0xff)); *(u32 *)((char *)v2 + 256) = v8; if ((u32)*(u32 *)((char *)v2 + 256) != (u32)0) { goto L_801253F4; } v9 = fn_8003CFD0(lbl_802B2900, v2); rv = 0; goto L_80125450; L_801253F4: *(u32 *)((char *)v2 + 260) = *(u32 *)((char *)*(u32 *)((char *)v2 + 256) + 0); v11 = *(u32 *)((char *)v2 + 256); goto L_8012544C; L_80125400: *(u16 *)((char *)v2 + 200) = 256; *(u16 *)((char *)v2 + 6) = (*(u16 *)((char *)v2 + 6) | 3); *(f32 *)((char *)v2 + 128) = *(f32 *)((char *)v0 + 16); *(f32 *)((char *)v2 + 132) = *(f32 *)((char *)v0 + 20); *(f32 *)((char *)v2 + 136) = *(f32 *)((char *)v0 + 24); v10 = fn_8001F4C0(v2, 300); *(u16 *)((char *)v2 + 228) = 0; *(u32 *)((char *)v2 + 32) = (u32)fn_8012555C; v11 = (s32)fn_8012555C; L_8012544C: rv = v2; L_80125450: return rv; }
