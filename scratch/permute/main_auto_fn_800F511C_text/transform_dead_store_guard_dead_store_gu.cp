#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_801EF254(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" u32 fn_800DC5B8();
extern "C" u32 fn_800F5410();

M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK);        /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8021573C;
__declspec(section ".data") extern M2C_UNK lbl_8025ACE0;
__declspec(section ".data") extern M2C_UNK lbl_8025AD24;
__declspec(section ".data") extern M2C_UNK lbl_8025B104;
__declspec(section ".data") extern M2C_UNK lbl_8025B1A4;
__declspec(section ".data") extern M2C_UNK lbl_8025B244;
__declspec(section ".data") extern M2C_UNK lbl_8025B3A0;
__declspec(section ".data") extern M2C_UNK lbl_8025B3D8;
__declspec(section ".data") extern M2C_UNK lbl_8025B464;
__declspec(section ".data") extern M2C_UNK lbl_8025B504;
__declspec(section ".data") extern M2C_UNK lbl_8025B544;
__declspec(section ".data") extern u8 lbl_802D3FE0[];
__declspec(section ".data") extern M2C_UNK lbl_802D452C;
extern "C" u8 lbl_803862B4[];

extern "C" void *memcpy(...);
extern "C" u32 fn_800F511C(u32 arg0, u32 arg1) {
    M2C_UNK spA5C;
    M2C_UNK *spA28;
    M2C_UNK sp8C8;
    M2C_UNK *sp844;
    M2C_UNK *sp690;
    s32 sp65C;
    s32 sp658;
    s32 sp654;
    s32 sp650;
    M2C_UNK *sp49C;
    M2C_UNK sp398;
    M2C_UNK *sp2D8;
    M2C_UNK sp230;
    s32 sp220;
    s32 sp21C;
    s32 sp214;
    s32 sp210;
    M2C_UNK *sp1F8;
    M2C_UNK *sp1F4;
    M2C_UNK *sp1E8;
    M2C_UNK *sp1DC;
    M2C_UNK *sp1D0;
    M2C_UNK *sp1C4;
    M2C_UNK *sp1B8;
    M2C_UNK *sp1AC;
    M2C_UNK *sp1A0;
    M2C_UNK *sp194;
    M2C_UNK sp18C;
    M2C_UNK sp188;
    M2C_UNK sp144;
    u8 sp143;
    u8 sp142;
    s16 sp140;
    M2C_UNK *spDC;
    M2C_UNK *sp60;
    M2C_UNK *sp8;
    M2C_UNK *var_r30;
    s16 temp_r6;
    s16 var_r3;
    u32 var_r28;
    u8 *temp_r4;
    u8 *temp_r27;
    u32 b0;

    temp_r4 = (unsigned char *)(&lbl_8021573C - 4);
    M2C_STRUCT_COPY((s32) &sp188 + 4, (s32) temp_r4 + 4, 0x68);
    M2C_FIELD((&sp188 + 0x68), s32 *, 4) = (s32) M2C_FIELD((temp_r4 + 0x68), s32 *, 4);
    spDC = &lbl_8025ACE0;
    sp60 = &lbl_8025ACE0;
    spA28 = &lbl_8025ACE0;
    spDC = &lbl_8025B104;
    sp194 = &lbl_8025B104;
    sp60 = &lbl_8025B1A4;
    sp1A0 = &lbl_8025B1A4;
    spA28 = &lbl_8025B464;
    fn_801EF254((u32) &spA5C, (u32) fn_800F5410, 0U, 0x10U, 0x1CU);
    sp844 = &lbl_8025ACE0;
    sp1AC = spA28;
    sp844 = &lbl_8025B244;
    fn_801EF254((u32) &sp8C8, (u32) fn_800DC5B8, 0U, 0xCU, 0x14U);
    sp49C = &lbl_8025ACE0;
    sp690 = &lbl_8025ACE0;
    sp49C = &lbl_8025B3D8;
    sp1B8 = sp844;
    sp690 = &lbl_8025B3D8;
    sp1C4 = &lbl_8025B3D8;
    sp49C = &lbl_8025B3A0;
    sp650 = 0;
    sp654 = -1;
    sp658 = 0;
    sp1F8 = &lbl_8025ACE0;
    sp65C = -1;
    sp1D0 = sp49C;
    sp1F8 = &lbl_8025B544;
    sp210 = 0;
    sp214 = -1;
    sp21C = 0;
    sp220 = -1;
    fn_801EF254((u32) &sp230, (u32) fn_800DC5B8, 0U, 0xCU, 7U);
    sp2D8 = &lbl_8025ACE0;
    sp1DC = sp1F8;
    sp2D8 = &lbl_8025B504;
    fn_801EF254((u32) &sp398, (u32) fn_800DC5B8, 0U, 0xCU, 0x15U);
    sp8 = &lbl_8025ACE0;
    var_r30 = &sp18C;
    sp1E8 = sp2D8;
    var_r28 = 0U;
    sp8 = &lbl_8025AD24;
    sp1F4 = &lbl_8025AD24;
    do {
        temp_r6 = M2C_FIELD(var_r30, s16 *, 0);
        var_r3 = M2C_FIELD(var_r30, s16 *, 2);
        temp_r27 = (u8 *)&lbl_802D452C + ((temp_r6 - 0x29D) * 0x54);
        M2C_FIELD(temp_r27, s32 *, 0) = (s32) var_r3;
        M2C_FIELD(temp_r27, s32 *, 4) = (s32) M2C_FIELD(var_r30, s32 *, 8);
        if (temp_r6 != 0x2A5) {
            sp142 = 0;
            *((s32 *) &sp140) = temp_r6;
            sp143 = 1;
            memset(&sp144, 0, 0x48);
            M2C_FIELD(temp_r27, u16 *, 8) = (u16) sp140;
            M2C_FIELD(temp_r27, u8 *, 0xA) = sp142;
            if (M2C_FIELD(temp_r27, u8 *, 0xA)) M2C_FIELD(temp_r27, u8 *, 0xB) = sp143;
            M2C_STRUCT_COPY((s32) (temp_r27 + 8) + 4, (s32) (&sp144 - 4) + 4, 0x48);
            var_r3 = (s16) &lbl_802D3FE0;
            M2C_FIELD(lbl_803862B4 + (M2C_FIELD((s16) (u8 *)&lbl_802D3FE0 + (M2C_FIELD(var_r30, s16 *, 0) * 2), M2C_UNK *, 0) * 4), M2C_UNK *, 0) = (int) (temp_r27 + 8);
        }
        var_r28 += 1;
        var_r30 += 0xC;
    } while (var_r28 < 9U);
    return (u32) var_r3;
}
