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

extern s32 fn_8015CD34();
extern s32 fn_8015CD98();
extern s32 fn_8015D1C4();
extern s32 fn_8015D2A4();
extern s32 fn_8015D484();
extern s32 fn_8015D660();
extern s32 fn_8015D840();
extern s32 fn_801621B0();
extern u8 lbl_12_rodata_234[];
extern u8 lbl_12_rodata_2A0[];
extern u8 lbl_12_rodata_2A4[];
extern u8 lbl_12_rodata_2A8[];
extern u8 lbl_12_rodata_2AC[];
extern u8 lbl_12_rodata_2B0[];
extern u8 lbl_12_rodata_2B4[];
extern u8 lbl_12_rodata_2B8[];

s32 fn_12_2C54(s32 p0, s32 p1) { s32 rv = p0; u8 stk8; u8 stk9; s32 v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11, v12, v13, v14, v15, v16, v17, v18, v19, v20, v21, v22, v23, v24; *((s32 *) &v0) = p0; if ((u32)((s8)((*(u8 *)((char *)p0 + 496)))) == (u32)1) { goto L_00002C88; } if ((u32)((s8)((*(u8 *)((char *)p0 + 496)))) != (u32)9) { goto L_00002E24; } L_00002C88: stk8 = -1; v1 = *(u32 *)((char *)v0 + 564); if ((u32)*(u32 *)((char *)v0 + 564) == (u32)0) { goto L_00002CB8; } v1 = *(u32 *)((char *)v0 + 568); if ((u32)*(u32 *)((char *)*(u32 *)((char *)v0 + 564) + 0) != (u32)*(u32 *)((char *)v0 + 568)) { goto L_00002CB8; } stk8 = 0; v1 = *(u32 *)((char *)v0 + 568); L_00002CB8: stk9 = -1; if ((u32)*(u32 *)((char *)v0 + 572) == (u32)0) { goto L_00002CDC; } if ((u32)*(u32 *)((char *)*(u32 *)((char *)v0 + 572) + 0) != (u32)*(u32 *)((char *)v0 + 576)) { goto L_00002CDC; } stk9 = 0; L_00002CDC: L_00002CE8: v2 = fn_8015D1C4(p0, p1, -1); v3 = fn_8015D840(v0 + (((s8)((*(u8 *)((char *)v0 + 932)))) * 12), *(f32 *)((char *)v0 + (((s8)((*(u8 *)((char *)v0 + 932)))) * 12) + 580), *(f32 *)((char *)v0 + (((s8)((*(u8 *)((char *)v0 + 932)))) * 12) + 584), *(f32 *)((char *)v0 + (((s8)((*(u8 *)((char *)v0 + 932)))) * 12) + 588)); v4 = *(s16 *)((v0 + 776 + (((s8)((*(u8 *)((char *)v0 + 932)))) * 6))); v6 = v4; if ((s16)(((((((((((((v4 == 0)))))))))))))) { goto L_00002D1C; } v5 = fn_8015D660(v4); v6 = v5; L_00002D1C: v7 = *(s16 *)((v0 + 772 + (((s8)((*(u8 *)((char *)v0 + 932)))) * 6))); v9 = v7; if ((s16)v4 == 0) { goto L_00002D2C; } v8 = fn_8015D2A4(v7); v9 = v8; L_00002D2C: v10 = *(s16 *)((v0 + 774 + (((s8)((*(u8 *)((char *)v0 + 932)))) * 6))); v12 = v10; if ((s16)!v4) { goto L_00002D3C; } v11 = fn_8015D484(v10); v12 = v11; L_00002D3C: if ((u32)((char *)((s8)((*(u8 *)((char *)v0 + 932)))) + 1) < (u32)16) { goto L_00002D58; }  L_00002D58: rv = 5813; v13 = fn_801621B0(rv, *(f32 *)((char *)v0 + (s32)((char *)(((s8)((*(u8 *)((char *)v0 + 932)))) << 2) + 868))); v14 = (s32)(&stk8); L_00002D6C: if ((u32)((char *)((s8)((*(u8 *)((char *)v0 + 932)))) + 1) < (u32)16) { goto L_00002E08; } v15 = fn_8015CD34(v13); v17 = v15; if (((u32)0 & 0x1) == 0) { goto L_00002D90; } rv = rv + -32768; v16 = fn_8015D660(); v17 = v16; L_00002D90: v18 = fn_8015D840(*(f32 *)lbl_12_rodata_2A0, *(f32 *)lbl_12_rodata_2A4, *(f32 *)lbl_12_rodata_2A8); rv = 5817; v19 = fn_801621B0(rv, *(f32 *)((char *)v0 + (s32)((char *)(((s8)((*(u8 *)((char *)v0 + 932)))) << 2) + 868))); v20 = fn_8015D840(*(f32 *)lbl_12_rodata_2AC, *(f32 *)lbl_12_rodata_2B0, *(f32 *)lbl_12_rodata_2B4); rv = 5815; v21 = fn_801621B0(rv, *(f32 *)((char *)v0 + (s32)((char *)(((s8)((*(u8 *)((char *)v0 + 932)))) << 2) + 868))); v22 = fn_8015D840(*(f32 *)lbl_12_rodata_234, *(f32 *)lbl_12_rodata_2B8, *(f32 *)lbl_12_rodata_234); rv = 5814; v23 = fn_801621B0(rv, *(f32 *)((char *)v0 + (s32)((char *)(((s8)((*(u8 *)((char *)v0 + 932)))) << 2) + 868))); v24 = fn_8015CD98(v23); L_00002E08: if (0 + 1 < 2) { goto L_00002D6C; } if (0 + 1 < 16) { goto L_00002CE8; } L_00002E24: return rv; }
