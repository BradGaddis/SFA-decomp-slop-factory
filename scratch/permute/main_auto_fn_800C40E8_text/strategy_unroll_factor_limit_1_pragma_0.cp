#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern const f32 lbl_80389198;
extern const f32 lbl_8038919C;
__declspec(section ".data") extern u8 lbl_8025A570;
extern void *lbl_80386140;

typedef struct {
    u8 pad0[4];
    u16 w4;
    u16 w6;
    u16 w8;
} Viewport;

void GXSetViewport(f32, f32, f32, f32, f32, f32);
void GXSetNumTevStages(s32);
void OSResetSystem(s32, s32, s32);
s32 DVDCheckDisk(void);
s32 fn_80134B8C(void);
void fn_80142674(s32);
void fn_80156D74(s32, s32);
void fn_801571C0(void);
void fn_801571F8(s32, s32, s32, s32, s32);
void fn_801577B0(s32, s32, s32, s32, s32, s32);
void fn_80157A30(s32);
void fn_801583D8(s32, s32, s32);
void fn_8015983C(s32);
void fn_80159B4C(void *, void *, s32, s32, s32, s32, s32, s32);
void fn_80159D98(void *, s32, s32, s32, s32, s32, f32, f32, f32);
void fn_8015A098(void *, s32);
void fn_8015A288(s32, s32, s32, s32);
void fn_8015ACEC(s32);
void fn_8015AD10(s32);
void fn_8015ADB0(s32, s32);
void fn_8015B174(s32, s32, s32, s32, s32);
void fn_8015B244(s32, s32, s32, s32);

extern "C" void fn_800C40E8(u8 *arg0) {
    Viewport *vp;
    u16 sp8[16];
    u16 *fifo;
    s32 *cnt;

    if (M2C_FIELD(arg0, s32 *, 0x34) != 0) {
        cnt = (s32 *) (arg0 + 0x7C);
        if (--*cnt < 0) {
            *cnt = 0;
        }
        vp = (Viewport *) &lbl_8025A570;
        GXSetViewport(lbl_80389198, lbl_80389198, (f32) vp->w4, (f32) vp->w8,
            lbl_80389198, lbl_8038919C);
        (*(void (**)(void *, s32)) ((u8 *) lbl_80386140 + 0x18))(M2C_FIELD(arg0, void **, 0x3C), M2C_FIELD(arg0, s32 *, 0x40));
        (*(void (**)(void *, void *)) ((u8 *) lbl_80386140 + 0x1C))(M2C_FIELD(arg0, void **, 0x3C), lbl_80386140);
        fn_8015983C(0);
        fn_80157A30(1);
        GXSetNumTevStages(1);
        fn_8015ACEC(0);
        fn_801571C0();
        fn_80156D74(9, 1);
        fn_80156D74(0xD, 1);
        fn_801571F8(0, 9, 0, 3, 0);
        fn_801571F8(0, 0xD, 1, 2, 0);
        fn_80159B4C(sp8, M2C_FIELD(M2C_FIELD(arg0, void **, 0x3C), void **, 0x10), 0x100, 0xE4, 4, 0, 0, 0);
        fn_80159D98(sp8, 0, 0, 0, 0, 0, lbl_80389198, lbl_80389198, lbl_80389198);
        fn_8015A098(sp8, 0);
        fn_801577B0(0, 1, 4, 0x3C, 0, 0x7D);
        fn_8015A288(0, 1, 1, 1);
        fn_8015AD10(0);
        fn_8015B244(0, 0, 0, 0xFF);
        fn_8015ADB0(0, 3);
        fn_8015B174(7, 0, 0, 7, 0);
        if (M2C_FIELD(arg0, s32 *, 0x84) != 0) {
            fn_801583D8(0x80, 0, 4);
            fifo = (u16 *) 0xCC008000;
            fifo[0] = (u16) M2C_FIELD(arg0, s32 *, 0x48);
            fifo[0] = (u16) M2C_FIELD(arg0, s32 *, 0x4C);
            fifo[0] = (u16) M2C_FIELD(arg0, s32 *, 0x58);
            fifo[0] = (u16) M2C_FIELD(arg0, s32 *, 0x5C);
            fifo[0] = (u16) ((s16) M2C_FIELD(arg0, s32 *, 0x48) + M2C_FIELD(arg0, s32 *, 0x50));
            fifo[0] = (u16) M2C_FIELD(arg0, s32 *, 0x4C);
            fifo[0] = (u16) (M2C_FIELD(arg0, s32 *, 0x58) + M2C_FIELD(arg0, s32 *, 0x60));
            fifo[0] = (u16) M2C_FIELD(arg0, s32 *, 0x5C);
            fifo[0] = (u16) ((s16) M2C_FIELD(arg0, s32 *, 0x48) + M2C_FIELD(arg0, s32 *, 0x50));
            fifo[0] = (u16) (M2C_FIELD(arg0, s32 *, 0x4C) - M2C_FIELD(arg0, s32 *, 0x54));
            fifo[0] = (u16) (M2C_FIELD(arg0, s32 *, 0x58) + M2C_FIELD(arg0, s32 *, 0x60));
            fifo[0] = (u16) (M2C_FIELD(arg0, s32 *, 0x5C) + M2C_FIELD(arg0, s32 *, 0x64));
            fifo[0] = (u16) M2C_FIELD(arg0, s32 *, 0x48);
            fifo[0] = (u16) (M2C_FIELD(arg0, s32 *, 0x4C) - M2C_FIELD(arg0, s32 *, 0x54));
            fifo[0] = (u16) M2C_FIELD(arg0, s32 *, 0x58);
            fifo[0] = (u16) (M2C_FIELD(arg0, s32 *, 0x5C) + M2C_FIELD(arg0, s32 *, 0x64));
        } else {
            M2C_FIELD(arg0, s32 *, 0x84) = 1;
            fn_801583D8(0x80, 0, 4);
            fifo = (u16 *) 0xCC008000;
            fifo[0] = vp->w4;
            fifo[0] = 0;
            fifo[0] = 0x200;
            fifo[0] = 0;
            fifo[0] = vp->w4;
            fifo[0] = (u16) -vp->w6;
            fifo[0] = 0x100;
            fifo[0] = 0x200;
            fifo[0] = 0;
            fifo[0] = (u16) -vp->w6;
            fifo[0] = 0;
            fifo[0] = 0x200;
            fifo[0] = 0;
            fifo[0] = 0;
            fifo[0] = 0;
            fifo[0] = 0;
        }
        if (fn_80134B8C() != 0) {
            M2C_FIELD(arg0, s32 *, 0x88) = 1;
        } else if (M2C_FIELD(arg0, s32 *, 0x88) != 0) {
            M2C_FIELD(arg0, s32 *, 0x88) = 0;
            if (DVDCheckDisk() == 0) {
                OSResetSystem(1, 1, 0);
            }
            fn_80142674(0xF0000000);
            (*(void (**)(s32, void *)) ((u8 *) lbl_80386140 + 0x14))(M2C_FIELD(arg0, s32 *, 0x40), lbl_80386140);
        }
    }
}
