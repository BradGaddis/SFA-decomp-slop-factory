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

extern u8 lbl_802A2B60[];
extern u32 lbl_80385C88;

s32 fn_8001D2E4(s32 p0) { s32 rv = p0; u32 v0; v0 = lbl_80385C88; lbl_802A2B60[322] = v0; switch (((u32)v0 & 0xff)) { case 0: goto L_8001D318; case 1: goto L_8001D35C; case 2: goto L_8001D324; case 3: goto L_8001D324; case 4: goto L_8001D338; case 5: goto L_8001D344; case 6: goto L_8001D350; case 7: goto L_8001D35C; case 8: goto L_8001D374; case 9: goto L_8001D374; case 10: goto L_8001D388; default: goto L_8001D390; } L_8001D318: *(u16 *)((char *)lbl_802A2B60 + 330) = 2044; goto L_8001D390; L_8001D324: *(u16 *)((char *)lbl_802A2B60 + 330) = 2044; goto L_8001D390; L_8001D338: *(u16 *)((char *)lbl_802A2B60 + 330) = 1120; goto L_8001D390; L_8001D344: *(u16 *)((char *)lbl_802A2B60 + 330) = 0; goto L_8001D390; L_8001D350: *(u16 *)((char *)lbl_802A2B60 + 330) = 64; goto L_8001D390; L_8001D35C: *(u16 *)((char *)lbl_802A2B60 + 330) = (*(u16 *)((char *)lbl_802A2B60 + 330) | 1088); goto L_8001D390; L_8001D374: *(u16 *)((char *)lbl_802A2B60 + 330) = 2047; goto L_8001D390; L_8001D388: *(u16 *)((char *)lbl_802A2B60 + 330) = 2047; L_8001D390: rv = lbl_802A2B60[322]; L_EXIT: return rv; }
