#include "types.h"

extern "C" {

extern u8* lbl_80385D50;
extern void fn_8018090C(void*);
extern void fn_80180B28(u32);
extern void fn_8018095C(u32);
extern void fn_80180A2C(u32);
extern void fn_80180BF4(f32, f32, f32);
extern void fn_80180CC4(void*);

void fn_80043B28(u8* o) {
    fn_8018090C(o);
    fn_80180B28(*(u32*)(o + 0x58));
    fn_8018095C(*(u32*)(o + 0x50));
    fn_80180A2C(*(u32*)(o + 0x54));
    fn_80180BF4(*(f32*)(o + 0x40), *(f32*)(o + 0x44), *(f32*)(o + 0x48));
    fn_80180B28(*(u32*)(lbl_80385D50 + 0x28));
    fn_8018095C(*(u32*)(lbl_80385D50 + 0x20));
    fn_80180A2C(*(u32*)(lbl_80385D50 + 0x24));
    fn_80180BF4(*(f32*)(lbl_80385D50 + 0x0), *(f32*)(lbl_80385D50 + 0x4), *(f32*)(lbl_80385D50 + 0x8));
    fn_80180CC4(o + 0x90);
}

}
