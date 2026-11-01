#pragma optimization_level 3
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;


s32 fn_80025960(s32 p0, s32 p1) { s32 rv = p0; if (*(u32 *)((char *)p1 + 0) == 0) { goto L_8002598C; } if (((u32)*(u8 *)((char *)*(u32 *)((char *)p1 + 0) + 5) & 0x2) != 0) { goto L_80025994; } L_8002598C: rv = 0; goto L_800259DC; L_80025994: if ((*(u32 *)((char *)*(u32 *)((char *)p1 + 0) + 0) + 65536) != 65535) { goto L_800259AC; } rv = 0; goto L_800259DC; L_800259AC: if (*(u32 *)((char *)*(u32 *)((char *)p1 + 0) + 196) != 0) { goto L_800259C0; } rv = 0; goto L_800259DC; L_800259C0: if (*(u16 *)((char *)p0 + 40) >= 168) { goto L_800259D8; } rv = ((s32 (*)())*(u32 *)((char *)*(u32 *)((char *)p1 + 0) + 196))(*(u32 *)((char *)p1 + 0), p0, p1, *(u32 *)((char *)*(u32 *)((char *)p1 + 0) + 0)); goto L_800259DC; L_800259D8: rv = 0; L_800259DC: return rv; }
