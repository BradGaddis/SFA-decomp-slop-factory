typedef unsigned char u8; typedef unsigned short u16; typedef signed short s16; typedef unsigned int u32; typedef signed int s32; typedef float f32; typedef double f64;
typedef struct { f32 x, y, z; } Vec3;
typedef struct { u8 pad0[6]; u16 flags; u8 pad8[0x24 - 8]; void (*f24)(void); u8 pad28[4]; void (*f2c)(void); u8 pad30[0x40 - 0x30]; f64 d[8]; u8 pad80[0x9c - 0x80]; Vec3 v; } Obj;
typedef struct { f64 d[8]; } D8;
extern void fn_80026060(void); extern void fn_800260A4(void);
extern const Vec3 lbl_80223460; extern const f64 lbl_80223490[8];
void fn_80020080(Obj *o) {
    o->f2c = fn_80026060;
    o->f24 = fn_800260A4;
    o->v.x = lbl_80223460.x; o->v.y = lbl_80223460.y; o->v.z = lbl_80223460.z;
    o->flags |= 1;
    o->d[0] = lbl_80223490[0]; o->d[1] = lbl_80223490[1]; o->d[2] = lbl_80223490[2]; o->d[3] = lbl_80223490[3];
    o->d[4] = lbl_80223490[4]; o->d[5] = lbl_80223490[5]; o->d[6] = lbl_80223490[6]; o->d[7] = lbl_80223490[7];
}
