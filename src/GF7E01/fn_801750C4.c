#include "types.h"
extern void OSReport(const char *fmt, ...);
typedef struct { u8 pad[0x20]; u32 f20; u32 f24; } FB;
__declspec(section ".data") extern FB lbl_802FB050;
extern const char lbl_80215D38[];
extern const char lbl_80215D70[];
extern u32 lbl_80386A20;
extern u32 lbl_80386A08;
extern u32 lbl_80386920;
extern u32 fn_8018188C(u32, u32, u32);
extern void fn_801752CC(void);
extern void fn_8017530C(void);

s32 fn_801750C4(u32 arg0, u32 arg1) {
    u32 temp_r30;
    u32 temp_r29;
    FB *p = &lbl_802FB050;
    u32 temp;

    lbl_80386A20 = arg0;
    if (arg0 & 0x1F) {
        OSReport(lbl_80215D38);
        return -1;
    }
    if (arg1 & 0x7F) {
        OSReport(lbl_80215D70);
        return -1;
    }
    lbl_80386A08 = arg1;
    p->f20 = arg0;
    p->f24 = 4;
    temp = ((p->f24 * 8) + 0x3F) & ~0x3F;
    temp_r29 = arg0 + temp;
    temp_r30 = (arg1 - temp) >> 1;
    fn_8018188C((u32)p, temp_r29, temp_r30);
    fn_8018188C((u32)p + 0x10, temp_r29 + temp_r30, temp_r30);
    lbl_80386920 = 0;
    fn_801752CC();
    lbl_80386920 = 1;
    fn_801752CC();
    fn_8017530C();
    return 0;
}
