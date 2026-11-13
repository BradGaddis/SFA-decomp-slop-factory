#pragma ppc_unroll_factor_limit 1
#include "types.h"






extern "C" M2C_UNK OSResetSystem(M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" M2C_UNK DVDCheckDisk();

extern "C" M2C_UNK GXSetNumTevStages(M2C_UNK);

extern "C" M2C_UNK GXSetViewport(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80134B8C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80142674(M2C_UNK);
extern "C" M2C_UNK fn_80156D74(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801571C0();
extern "C" M2C_UNK fn_801571F8(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801577B0(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80157A30(M2C_UNK);
extern "C" M2C_UNK fn_801583D8(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015983C(M2C_UNK);
extern "C" M2C_UNK fn_80159B4C(void *, void *, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80159D98(void *, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015A098(void *, M2C_UNK);
extern "C" M2C_UNK fn_8015A288(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015ACEC(M2C_UNK);
extern "C" M2C_UNK fn_8015ADB0(M2C_UNK);
extern "C" M2C_UNK fn_8015B174(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015B244(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" M2C_UNK fn_8015AD10(M2C_UNK);                       /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8025A570;
extern "C" void *lbl_80386140;

extern "C" void fn_800C40E8(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    M2C_UNK sp8;
    s32 temp_r0;
    u16 *var_r3;
    u16 var_r4;
    u32 var_r5;
    u32 var_r6;

    if ((s32) M2C_FIELD(arg0, s32 *, 0x34) != 0) {
        temp_r0 = M2C_FIELD(arg0, s32 *, 0x7C) - 1;
        M2C_FIELD(arg0, s32 *, 0x7C) = temp_r0;
        if (temp_r0 < 0) {
            M2C_FIELD(arg0, s32 *, 0x7C) = 0;
        }
        GXSetViewport(0x43300000, (s32) M2C_FIELD(&lbl_8025A570, u16 *, 4), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        M2C_FIELD(lbl_80386140, M2C_UNK (**)(void *, s32), 0x18)(M2C_FIELD(arg0, void **, 0x3C), M2C_FIELD(arg0, s32 *, 0x40));
        M2C_FIELD(lbl_80386140, M2C_UNK (**)(void *, void *), 0x1C)(M2C_FIELD(arg0, void **, 0x3C), lbl_80386140);
        fn_8015983C(0);
        fn_80157A30(1);
        GXSetNumTevStages(1);
        fn_8015ACEC(0U);
        fn_801571C0();
        fn_80156D74(9, 1);
        fn_80156D74(0xD, 1);
        fn_801571F8(0, 9, 0, 3, 0);
        fn_801571F8(0, 0xD, 1, 2, 0);
        fn_80159B4C(&sp8, M2C_FIELD(M2C_FIELD(arg0, void **, 0x3C), void **, 0x10), 0x100, 0xE4, 4, 0, 0, 0);
        fn_80159D98(&sp8, 0, 0, 0, 0, 0, ((s32)0), ((s32)0), ((s32)0));
        fn_8015A098(&sp8, 0);
        fn_801577B0(0, 1, 4, 0x3C, 0, 0x7D);
        fn_8015A288(0, 1, 1, 1);
        fn_8015AD10(0);
        fn_8015B244(0, 0, 0, 0xFF);
        fn_8015ADB0(0U);
        fn_8015B174(7, 0, 0, 7, 0);
        if ((s32) M2C_FIELD(arg0, s32 *, 0x84) != 0) {
            fn_801583D8(0x80, 0, 4);
            var_r3 = (u16 *)0xCC010000;
            *(u16 *)0xCC008000 = (u16) M2C_FIELD(arg0, s32 *, 0x48);
            *(u16 *)0xCC008000 = (u16) M2C_FIELD(arg0, s32 *, 0x4C);
            *(u16 *)0xCC008000 = (u16) M2C_FIELD(arg0, s32 *, 0x58);
            *(u16 *)0xCC008000 = (u16) M2C_FIELD(arg0, u32 *, 0x5C);
            *(u16 *)0xCC008000 = (s16) M2C_FIELD(arg0, s32 *, 0x48) + M2C_FIELD(arg0, s32 *, 0x50);
            *(u16 *)0xCC008000 = (u16) M2C_FIELD(arg0, s32 *, 0x4C);
            *(u16 *)0xCC008000 = M2C_FIELD(arg0, s32 *, 0x58) + M2C_FIELD(arg0, s32 *, 0x60);
            *(u16 *)0xCC008000 = (u16) M2C_FIELD(arg0, u32 *, 0x5C);
            *(u16 *)0xCC008000 = (s16) M2C_FIELD(arg0, s32 *, 0x48) + M2C_FIELD(arg0, s32 *, 0x50);
            *(u16 *)0xCC008000 = M2C_FIELD(arg0, s32 *, 0x4C) - M2C_FIELD(arg0, s32 *, 0x54);
            var_r6 = M2C_FIELD(arg0, u32 *, 0x5C);
            *(u16 *)0xCC008000 = M2C_FIELD(arg0, s32 *, 0x58) + M2C_FIELD(arg0, s32 *, 0x60);
            *(u16 *)0xCC008000 = var_r6 + M2C_FIELD(arg0, s32 *, 0x64);
            *(u16 *)0xCC008000 = (u16) M2C_FIELD(arg0, s32 *, 0x48);
            *(u16 *)0xCC008000 = M2C_FIELD(arg0, s32 *, 0x4C) - M2C_FIELD(arg0, s32 *, 0x54);
            var_r5 = M2C_FIELD(arg0, u32 *, 0x5C);
            *(u16 *)0xCC008000 = (u16) M2C_FIELD(arg0, s32 *, 0x58);
            var_r4 = var_r5 + M2C_FIELD(arg0, s32 *, 0x64);
            *(u16 *)0xCC008000 = var_r4;
        } else {
            M2C_FIELD(arg0, s32 *, 0x84) = 1;
            fn_801583D8(0x80, 0, 4);
            var_r6 = 0;
            var_r5 = 0x200;
            *(void **)0xCC008000 = (void *) ((u16) M2C_FIELD(&lbl_8025A570, u16 *, 4));
            *(void **)0xCC008000 = 0U;
            *(void **)0xCC008000 = (void *) (0x200U);
            *(void **)0xCC008000 = 0U;
            var_r3 = (u16 *) M2C_FIELD(&lbl_8025A570, u16 *, 4);
            var_r4 = (u16) -(s32) M2C_FIELD(&lbl_8025A570, u16 *, 6);
            *(void **)0xCC008000 = (void *) ((u16) var_r3);
            *(void **)0xCC008000 = (void *) (var_r4);
            *(void **)0xCC008000 = (void *) (0x100U);
            *(void **)0xCC008000 = (void *) (0x200U);
            *(void **)0xCC008000 = 0U;
            *(void **)0xCC008000 = (void *) ((u16) -(s32) M2C_FIELD(&lbl_8025A570, u16 *, 6));
            *(void **)0xCC008000 = 0U;
            *(void **)0xCC008000 = (void *) (0x200U);
            *(void **)0xCC008000 = 0U;
            *(void **)0xCC008000 = 0U;
            *(void **)0xCC008000 = 0U;
            *(void **)0xCC008000 = 0U;
        }
        if (fn_80134B8C((u32) var_r3, (u32) var_r4, var_r5, var_r6, ((s32)0), ((s32)0)) != 0) {
            M2C_FIELD(arg0, s32 *, 0x88) = 1;
            return;
        }
        if ((s32) M2C_FIELD(arg0, s32 *, 0x88) != 0) {
            M2C_FIELD(arg0, s32 *, 0x88) = 0;
            if (DVDCheckDisk() == 0) {
                OSResetSystem(1, 1, 0);
            }
            fn_80142674(-0x10000000);
            M2C_FIELD(lbl_80386140, M2C_UNK (**)(s32, void *), 0x14)(M2C_FIELD(arg0, s32 *, 0x40), lbl_80386140);
        }
    }
}
