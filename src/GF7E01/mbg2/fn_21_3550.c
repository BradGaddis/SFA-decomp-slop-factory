#define fn_21_3538 fn_21_3550
#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

extern u8 lbl_21_rodata_70[];

extern void fn_8015A218(void);
extern void fn_801577A0(void);
extern void GXSetClipMode(u32);
extern void fn_8015BA04(u32, u32);
extern void fn_80158E10(u32, u32, u32, u32);
extern void fn_8015B99C(u32, u32, u32);
extern void fn_8015B1B8(u32, u32, u32);
extern void GXSetZCompLoc(u32);
extern void fn_8015B944(u32);
extern void fn_8015B0F4(u32, u32, u32, u32, u32);
extern void GXSetTevSwapMode(u32, u32, u32);
extern void fn_8013B230(void *, f32, f32, f32, f32, f32, f32);
extern void fn_8015BC60(void *, u32);
extern void fn_8013AE2C(void *, void *, void *, void *);

void fn_21_3538(u8 *arg0) {
    f32 m2[16];
    Vec c;
    Vec b;
    Vec a;
    f32 *ro = (f32 *) lbl_21_rodata_70;

    c = *(Vec *) ((u8 *) ro + 0x18);
    b = *(Vec *) ((u8 *) ro + 0x24);
    a = *(Vec *) ((u8 *) ro + 0x30);
    fn_8015A218();
    fn_801577A0();
    GXSetClipMode(1);
    fn_8015BA04(0, 0);
    fn_80158E10(0, 0, 0, 0);
    fn_8015B99C(0, 7, 0);
    fn_8015B1B8(0, 0x11, 0);
    GXSetZCompLoc(0);
    fn_8015B944(1);
    fn_8015B0F4(0, 0, 1, 2, 3);
    GXSetTevSwapMode(0, 0, 0);
    GXSetTevSwapMode(1, 0, 0);
    GXSetTevSwapMode(2, 0, 0);
    GXSetTevSwapMode(3, 0, 0);
    fn_8013B230(&m2, ro[0xF], ro[0x10], ro[0xF], ro[0x11], ro[0xF], ro[0x12]);
    fn_8015BC60(&m2, 1);
    fn_8013AE2C(arg0 + 0x8E40, &c, &a, &b);
}
