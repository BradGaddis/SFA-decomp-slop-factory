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

extern u32 lbl_803863D8;

s32 fn_8010C6BC(s32 p0) { s32 rv = p0; s32 v0 = 0; if (lbl_803863D8 != 0) { goto L_8010C6D4; } rv = -1; goto L_EXIT; L_8010C6D4: if (p0 < 31) { goto L_8010C6E4; } rv = 0; goto L_EXIT; L_8010C6E4: switch (p0) { case 0: goto L_8010C704; case 1: goto L_8010C750; case 2: goto L_8010C750; case 3: goto L_8010C750; case 4: goto L_8010C750; case 5: goto L_8010C70C; case 6: goto L_8010C750; case 7: goto L_8010C750; case 8: goto L_8010C750; case 9: goto L_8010C714; case 10: goto L_8010C750; case 11: goto L_8010C71C; case 12: goto L_8010C750; case 13: goto L_8010C750; case 14: goto L_8010C750; case 15: goto L_8010C724; case 16: goto L_8010C750; case 17: goto L_8010C750; case 18: goto L_8010C750; case 19: goto L_8010C72C; case 20: goto L_8010C734; case 21: goto L_8010C750; case 22: goto L_8010C750; case 23: goto L_8010C750; case 24: goto L_8010C73C; case 25: goto L_8010C750; case 26: goto L_8010C750; case 27: goto L_8010C744; case 28: goto L_8010C750; case 29: goto L_8010C74C; default: goto L_8010C750; } L_8010C704: v0 = 1; goto L_8010C750; L_8010C70C: v0 = 2; goto L_8010C750; L_8010C714: v0 = 3; goto L_8010C750; L_8010C71C: v0 = 4; goto L_8010C750; L_8010C724: v0 = 5; goto L_8010C750; L_8010C72C: v0 = 6; goto L_8010C750; L_8010C734: v0 = 7; goto L_8010C750; L_8010C73C: v0 = 8; goto L_8010C750; L_8010C744: v0 = 9; goto L_8010C750; L_8010C74C: v0 = 10; L_8010C750: rv = v0; L_EXIT: return rv; }
