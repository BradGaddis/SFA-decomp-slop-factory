#include "types.h"

extern u8* lbl_10_bss_0;
extern f32 lbl_10_rodata_38C;
extern f32 lbl_10_rodata_44C;
extern f32 lbl_10_rodata_4A0;
extern f32 lbl_10_rodata_4A4;
extern f32 lbl_10_rodata_4A8;
extern f32 lbl_10_rodata_4AC;
extern f32 lbl_802BD060;
extern f32 lbl_80385ED0;

void fn_801775E4(void);
void fn_8015CD34(void);
void fn_8008ADB4(f32 a, f32 b);
void fn_80162610(u32 a);
void fn_8016255C(u32 a, f32 b, f32 c);
void fn_8003CA20(void* p);
void fn_8015CD98(void);
void fn_80177604(void);

void fn_10_11F0(void) {
    f32 value;

    fn_801775E4();
    fn_8015CD34();
    if (*(u32*)(lbl_10_bss_0 + 0x250) & 0x200) {
        value = lbl_10_rodata_38C;
        lbl_80385ED0 = value;
        fn_8008ADB4(value, lbl_10_rodata_44C);
    } else {
        fn_80162610(0);
        fn_8016255C(0xA, lbl_10_rodata_38C, lbl_10_rodata_4A0);
        fn_8008ADB4(lbl_10_rodata_4A4, lbl_10_rodata_4A8);
        lbl_802BD060 = lbl_10_rodata_4AC;
    }
    fn_8003CA20(*(void**)(lbl_10_bss_0 + 0x3C));
    fn_8015CD98();
    fn_80177604();
}
