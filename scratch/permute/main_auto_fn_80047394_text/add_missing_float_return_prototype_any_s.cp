#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80227490;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_803851E8;
extern u8 *lbl_80385B10;
extern f32 lbl_80385B18;
extern const f32 lbl_803876E0;
extern const f32 lbl_803876FC;
extern const f32 lbl_80387700;
extern const f32 lbl_80387704;

extern "C" f32 fn_80020650(void *, u8 *);
extern "C" void fn_8015D1C4(void);
extern "C" void fn_8015EB54(void *, void *);
extern "C" void fn_8001295C(void *, void *, u32);
extern "C" void fn_800131C4(void *, M2C_UNK *, void *);
extern "C" void fn_8015E874(void *, void *, void *);

extern "C" void fn_80047394(u32 arg0) {
    f32 sp28[12];
    f32 sp1C[3];
    f32 sp10[3];
    s16 sp8[3];
    s32 i;
    f32 dist;
    f32 dy;
    f32 v;

    if (*(u8 *) ((u8 *) &lbl_802A2B60 + 0x13F) == 1) {
        /* add `extern f32 fn_80020650(s32);` at file scope if retail shows a bare `bl` with no conversion */
        v = fn_80020650((void *) (arg0 + 0x80), lbl_80385B10 + 0x100);
        if (v < lbl_803876E0) {
            M2C_FIELD(arg0, s8 *, 0x15B) = 0;
            return;
        }
        if (v < lbl_803876FC) {
            M2C_FIELD(arg0, s8 *, 0x15B) = 1;
            return;
        }
        M2C_FIELD(arg0, s8 *, 0x15B) = 2;
        return;
    }
    fn_8015D1C4();
    fn_8015EB54(sp28, (void *) (arg0 + 0x80));
    for (i = 0; i < 3; i++) {
        sp8[i] = (s16) M2C_FIELD(lbl_80385B10, s32 *, 0x50 + i * 4);
    }
    fn_8001295C(&sp28[3], sp8, *((u8 *) &lbl_803851E8 + M2C_FIELD(arg0, u8 *, 0xAC)));
    fn_800131C4(sp1C, &lbl_80227490, (void *) ((u8 *) sp28 + 12));
    fn_8015E874(sp1C, (void *) (arg0 + 0x80), sp1C);
    fn_8015EB54(sp10, sp1C);
    dy = lbl_80385B18 * (sp10[1] - sp28[1]);
    dist = dy * dy + (sp10[0] - sp28[0]) * (sp10[0] - sp28[0]);
    if (dist > lbl_80387700) {
        M2C_FIELD(arg0, s8 *, 0x15B) = 0;
        return;
    }
    if (dist > lbl_80387704) {
        M2C_FIELD(arg0, s8 *, 0x15B) = 1;
        return;
    }
    M2C_FIELD(arg0, s8 *, 0x15B) = 2;
}
