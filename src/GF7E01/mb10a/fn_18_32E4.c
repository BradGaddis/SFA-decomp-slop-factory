#include "types.h"

extern void fn_8002010C(void *, s32, s32);
extern void fn_8003D75C(void);
extern u32 fn_8003D1D4(void *, s32, s32, s32);
extern s32 fn_80067D2C(s32, void *, s32, void *, s32);
extern void fn_8001F4C0(void *, u16);
extern void fn_18_3570(void);
extern void fn_18_35C0(void);
extern void fn_18_36A0(void);
extern void fn_18_37EC(void);
extern void fn_18_382C(void);
extern void fn_18_5DA8(void);
extern void fn_18_5DF4(void);
extern void fn_18_5E3C(void);

extern u8 lbl_18_bss_268;
__declspec(section ".data") extern u8 lbl_18_data_14;
__declspec(section ".data") extern const f32 lbl_18_rodata_74;
extern u8 lbl_802B2900;

typedef struct {
    u8 pad[0xB0];
    u8 f1 : 1;
} Bf;

void fn_18_32E4(s32 arg0)
{
    u8 *obj;
    u8 *d;
    u8 *q;

    obj = (u8 *) fn_8003D1D4(&lbl_802B2900, arg0, -1, 0x110);
    if (obj == NULL) {
        goto chk2;
    }
    fn_8002010C(obj, 4, 0);
    *(void **) (obj + 0x24) = (void *) fn_8003D75C;
    *(void **) (obj + 0x2C) = (void *) fn_18_5DA8;
    d = &lbl_18_data_14;
    if (*(s32 *) (d + 0x8C) >= 0) {
        *(s32 *) (obj + 0xA8) = *(s32 *) (d + 0x8C);
    } else {
        *(s32 *) (obj + 0xA8) = 0;
        *(void **) (obj + 0x2C) = NULL;
        *(u16 *) (obj + 6) = *(u16 *) (obj + 6) & 0xFFFE;
    }
    *(f32 *) (obj + 0x80) = *(f32 *) (d + 0x94);
    *(f32 *) (obj + 0x84) = *(f32 *) (d + 0x98);
    *(f32 *) (obj + 0x88) = *(f32 *) (d + 0x9C);
    *(s32 *) (obj + 0x98) = 0;
    *(s32 *) (obj + 0x94) = 0;
    *(s32 *) (obj + 0x90) = 0;
    ((Bf *) obj)->f1 = 1;
    if (*(s32 *) (d + 0x90) >= 0) {
        if (*(s32 *) (d + 0x90) == 0x20D) {
            *(s16 *) (obj + 0xDC) = fn_80067D2C(*(s32 *) (d + 0x90), obj, 0,
                                                 obj + 0x40, 0x1002);
        } else {
            *(s16 *) (obj + 0xDC) = fn_80067D2C(*(s32 *) (d + 0x90), obj, 0,
                                                 obj + 0x40, 0x19FF);
            *(u16 *) (obj + 0xC8) = *(u16 *) (obj + 0xC8) | 0x2000;
        }
        *(void **) (obj + 0x28) = (void *) fn_18_5E3C;
    } else {
        *(s16 *) (obj + 0xDC) = -1;
    }
    *(void **) (obj + 0xC4) = (void *) fn_18_5DF4;
    *(u8 *) (obj + 0xCC) = 0x11;
chk2:
    if (obj == NULL) {
        return;
    }
    *(void **) (obj + 0x100) = *(void **) (*(u8 **) (obj + 0x10) + 0x10);
    *(void **) (obj + 0x104) = *(void **) (obj + 0x10);
    fn_8001F4C0(obj, (u16) * (u32 *) (*(u8 **) &lbl_18_bss_268 + 0xC));
    q = *(u8 **) &lbl_18_bss_268;
    *(u16 *) (obj + 0xE4) = *(u32 *) (q + 0x10);
    *(s32 *) (*(u8 **) (obj + 0x100) + 0x124) = *(s16 *) (obj + 0xDE);
    *(s32 *) (*(u8 **) (obj + 0x100) + 0x128) = *(s16 *) (obj + 0xE0);
    *(void **) (obj + 0x20) = (void *) fn_18_35C0;
    *(void **) (obj + 0x2C) = (void *) fn_18_3570;
    obj = (u8 *) fn_8003D1D4(&lbl_802B2900, (s32) obj, -1, 0x110);
    if (obj == NULL) {
        return;
    }
    fn_8002010C(obj, 4, 0xD6);
    *(s32 *) (obj + 0xA8) = 0;
    *(f32 *) (obj + 0x88) = lbl_18_rodata_74;
    *(f32 *) (obj + 0x84) = lbl_18_rodata_74;
    *(f32 *) (obj + 0x80) = lbl_18_rodata_74;
    *(s32 *) (obj + 0x90) = -0xE00;
    *(s32 *) (obj + 0x94) = 0;
    *(s32 *) (obj + 0x98) = 0;
    ((Bf *) obj)->f1 = 1;
    *(s16 *) (obj + 0xDC) = -1;
    *(void **) (obj + 0xC4) = (void *) fn_18_36A0;
    *(s32 *) (obj + 0x100) = *(s32 *) (*(u8 **) (*(u8 **) (obj + 0x10) + 0x10) + 0x10);
    *(void **) (obj + 0x104) = *(void **) (*(u8 **) (obj + 0x10) + 0x10);
    *(void **) (obj + 0x20) = (void *) fn_18_382C;
    *(void **) (obj + 0x24) = (void *) fn_18_37EC;
    *(s32 *) (obj + 0x2C) = 0;
    *(u16 *) (obj + 6) = *(u16 *) (obj + 6) & 0xFFFE;
}
