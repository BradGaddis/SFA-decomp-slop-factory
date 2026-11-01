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


void fn_80020288(s32 p0, s32 p1) { *(u8 *)((char *)p0 + 4) = p1; switch (p1) { case 0: goto L_800202AC; case 1: goto L_800202B8; case 2: goto L_800202C4; case 3: goto L_800202D0; case 4: goto L_80020300; case 5: goto L_800202DC; case 6: goto L_800202E8; case 7: goto L_800202E8; case 8: goto L_8002030C; case 9: goto L_800202F4; default: goto L_8002030C; } L_800202AC: *(u8 *)((char *)p0 + 5) = 0; return; L_800202B8: *(u8 *)((char *)p0 + 5) = 1; return; L_800202C4: *(u8 *)((char *)p0 + 5) = 3; return; L_800202D0: *(u8 *)((char *)p0 + 5) = 7; return; L_800202DC: *(u8 *)((char *)p0 + 5) = 15; return; L_800202E8: *(u8 *)((char *)p0 + 5) = 31; return; L_800202F4: *(u8 *)((char *)p0 + 5) = 67; return; L_80020300: *(u8 *)((char *)p0 + 5) = 39; return; L_8002030C: *(u8 *)((char *)p0 + 5) = 0; return; }
