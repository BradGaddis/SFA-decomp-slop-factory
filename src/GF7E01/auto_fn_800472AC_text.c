typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef struct { s32 a, b; } P;

extern f32 lbl_803876E0;
extern s32 fn_80091020(s32, f32);
extern void fn_800D32DC(void *, s32, f32, f32);

void fn_800472AC(s32 p0) {
    P buf;
    *(s32 *)((char *)p0 + 0x23C) = fn_80091020(*(s32 *)((char *)p0 + 0x23C), 0.0f);
    *(P *)&buf = *(P *)((char *)p0 + 0x240);
    fn_800D32DC(&buf, 0, 0.0f, lbl_803876E0);
    *(u32 *)((char *)p0 + 0x240) = 0;
    *(s32 *)((char *)p0 + 0x244) =
        *(u32 *)((char *)p0 + 0x240) != 0 ? *(s32 *)(*(u32 *)((char *)p0 + 0x240)) : -1;
    *(f32 *)((char *)p0 + 0x14C) = 0.0f;
}
