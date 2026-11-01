typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef signed short s16; typedef unsigned int u32; typedef signed int s32; typedef float f32;
typedef struct { f32 x, y, z; } Vec3;
extern u32 lbl_8029E2C0[];
s32 fn_8001AF34(void) { s32 n; s32 i; for (i = n = 0; i < 0x60; i++) { if (lbl_8029E2C0[i] != 0) n++; } return n; }
