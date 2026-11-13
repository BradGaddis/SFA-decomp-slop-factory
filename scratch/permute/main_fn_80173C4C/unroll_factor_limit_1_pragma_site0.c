#pragma ppc_unroll_factor_limit 1
#include "types.h"

typedef struct {
    u32 viTVmode;
    u16 fbWidth;
    u16 efbHeight;
    u16 xfbHeight;
    u16 viXOrigin;
    u16 viYOrigin;
    u16 viWidth;
    u16 viHeight;
    u32 xFBmode;
    u8 field_rendering;
    u8 aa;
    u8 sample_pattern[12][2];
    u8 vfilter[11];
} RenderModeObj;

extern RenderModeObj lbl_8026A360;
extern RenderModeObj lbl_8026A39C;
extern RenderModeObj lbl_8026A3D8;
extern RenderModeObj lbl_8026A414;
extern RenderModeObj lbl_8026A48C;
extern RenderModeObj lbl_8026A4C8;
extern u8 lbl_802FAFA0[0x10];

extern RenderModeObj *lbl_803869E0;
extern u32 lbl_803869DC;
extern u32 lbl_803869D8;
extern u32 lbl_803869A0;
extern u32 lbl_803869C4;
extern u32 lbl_803869C8[2];
extern u32 lbl_80385790;
extern u32 lbl_80386A38;
extern u32 lbl_80386A30;

void fn_80177628(void);
void DVDInit(void);
void fn_801400C0(void);
u32 fn_8012E820(u32 heap, u32 size);
void *GXInit(void *base, u32 size);
void fn_80158678(RenderModeObj *dst, RenderModeObj *src, u32 a, u32 b);
void fn_8017A568(void);
void fn_80174A94(u32 a, u32 b, u32 c, u32 d);
void fn_80174A28(u32 arg0);
void fn_80173EB4(u32 mode);
void fn_80158D98(void *dst, u32 src);
u32 fn_8015902C(u32 a, u32 b);
void fn_80159018(u32 a);
void GXSetNumTevStages(u8 n);
void fn_8015B8F0(u32 a, u32 b, u32 c, u32 d);
void fn_80141704(void *fb);
void fn_801415D4(void);
void fn_80140570(void);
void fn_80141770(u32 a);
void fn_80196888(void);
void fn_80174868(void);
void fn_80176690(void);
void fn_8015F458(void);

void fn_80173C4C(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    u32 mode;
    u32 buf[2];

    asm {
        li r3, 4
        oris r3, r3, 4
        mtspr 914, r3
        li r3, 5
        oris r3, r3, 5
        mtspr 915, r3
        li r3, 6
        oris r3, r3, 6
        mtspr 916, r3
        li r3, 7
        oris r3, r3, 7
        mtspr 917, r3
    }
    fn_80177628();
    DVDInit();
    fn_801400C0();

    switch (arg0 & 3) {
    case 0:
    case 1:
    case 2:
    case 3:
        if ((arg0 & 0xC) == 8) {
            if ((arg0 & 0x1000) == 0x1000) {
                lbl_803869E0 = &lbl_8026A414;
            } else {
                lbl_803869E0 = &lbl_8026A3D8;
            }
        } else if ((arg0 & 0x30) == 0x30) {
            if ((arg0 & 0x1000) == 0x1000) {
                lbl_803869E0 = &lbl_8026A39C;
            } else {
                lbl_803869E0 = &lbl_8026A360;
            }
        } else if ((arg0 & 0x1000) == 0x1000) {
            lbl_803869E0 = &lbl_8026A39C;
        } else {
            lbl_803869E0 = &lbl_8026A360;
        }
        break;
    default:
        if ((arg0 & 0x30) == 0x30) {
            lbl_803869E0 = &lbl_8026A48C;
        } else {
            lbl_803869E0 = &lbl_8026A4C8;
        }
        break;
    }

    lbl_803869DC = fn_8012E820(lbl_80385790, 0x40000);
    lbl_803869D8 = (u32) GXInit((void *) lbl_803869DC, 0x40000);
    fn_80158678(lbl_803869E0, (RenderModeObj *) lbl_802FAFA0, 0, 0x10);
    lbl_803869E0 = (RenderModeObj *) lbl_802FAFA0;
    fn_8017A568();
    fn_80174A94(arg0, arg1, arg2, arg3);
    fn_80174A28((u32) lbl_803869E0);
    lbl_803869A0 = 1;
    fn_80173EB4(arg0);
    buf[0] = lbl_80386A38;
    fn_80158D98(buf, lbl_80386A30);
    fn_8015902C(lbl_803869C4, 1);
    fn_80159018(0);
    GXSetNumTevStages(1);
    fn_8015B8F0(1, 4, 5, 7);
    fn_80141704((void *) lbl_803869C8[0]);
    lbl_803869C4 = lbl_803869C8[1];
    fn_801415D4();
    fn_80140570();
    if ((*(u32 *) lbl_803869E0 & 1) != 0) {
        fn_80140570();
    }
    fn_80141770(0);
    fn_80196888();
    fn_80174868();
    fn_80176690();
    fn_8015F458();
}
