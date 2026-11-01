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
extern s32 fn_800FB918();
extern s32 fn_800FE94C();
extern u8 fn_80101E80[];
extern u8 fn_80101E8C[];
extern u8 fn_80101F34[];
extern u8 fn_80101F38[];
extern s32 fn_80101FF0();
extern s32 fn_80102D38();
extern s32 fn_801083F0();
extern s32 fn_80109044();
extern s32 fn_80109B08();
extern s32 fn_80109FE0();
extern s32 fn_8010A7D0();
extern s32 fn_8010AF68();
extern s32 fn_8010B1F8();
extern s32 fn_8010C78C();
extern s32 fn_8010D72C();
extern s32 fn_80111474();
extern s32 fn_801131C0();
extern u8 lbl_802A2B60[];
extern u8 lbl_802A2E54[];
extern u8 lbl_802B2900[];
extern u32 lbl_80386340;

void fn_80101D0C(s32 p0) { s32 v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11, v12, v13, v15, v16, v17, v18, v19; v0 = p0; p0 = fn_8003D1D4(lbl_802B2900, v0, -1, 160);
v1 = (p0); v2 = v1; if (v2 == 0) { goto L_80101E68; } v3 = fn_800FE94C(v1, lbl_802A2B60[318]); v4 = fn_80102D38(v2); v5 = fn_800FB918(v2); v6 = fn_80101FF0(v2); v7 = fn_8010D72C(v2); v8 = fn_80109FE0(v2); v9 = fn_8010A7D0(v2); v10 = fn_8010AF68(v2); if (lbl_802A2B60[317] != 0) { goto L_80101DCC; } v11 = fn_8010B1F8(v2); v12 = fn_801131C0(v2); if (lbl_802A2B60[316] != 14) { goto L_80101DCC; } v13 = fn_80111474(v2); L_80101DCC: if (lbl_802A2B60[317] != 1) { goto L_80101E14; } v15 = (s32)(s32)lbl_802A2E54; if (((u32)lbl_802A2E54[1] & 0x2) == 0) { goto L_80101DF4; } v15 = (s32)(fn_80111474(v2)); L_80101DF4: v16 = fn_801083F0(v2); v17 = fn_80109044(v2); v18 = fn_80109B08(v2); v19 = fn_8010C78C(v2); L_80101E14: *(u32 *)((char *)v2 + 32) = (u32)fn_80101F38; *(u32 *)((char *)v2 + 36) = (u32)fn_80101F34; *(u32 *)((char *)v2 + 44) = (u32)fn_80101E8C; *(u32 *)((char *)v2 + 40) = (u32)fn_80101E80; *(u16 *)((char *)v2 + 6) = (*(u16 *)((char *)v2 + 6) | 1); lbl_80386340 = v2; *(u8 *)((char *)v2 + 144) = 1; *(u8 *)((char *)v2 + 145) = 1; *(u8 *)((char *)v2 + 146) = 1; *(u8 *)((char *)v2 + 147) = 1; L_80101E68: return; }
