#include "types.h"



extern "C" M2C_UNK M2C_BITS_F32(M2C_UNK);

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8015E8A8(void *, void *, M2C_UNK);
extern "C" M2C_UNK fn_8015ECBC(void *, void *);
extern "C" M2C_UNK fn_8015ECE4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015EFD0(M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_802A65A0;
extern "C" const f32 lbl_8038709C;

extern "C" u32 fn_80024FD4(u32 arg0, u32 arg1, f32 farg0) {
    u8 sp_frame[48] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x0))

    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f31;
    s16 temp_r29;
    u8 *temp_r4;
    s32 phi_r30;
    u8 *phi_r31;
    f32 phi_f28;
    u32 phi_r28;

    fn_8015E8A8(&arg_sp20, (void *)(M2C_UNK)(arg0 + 0x10) , arg0 + 4);
    temp_f1 = M2C_BITS_F32(fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
    ((s32)0);
    phi_r28 = 0U;
    if (temp_f1 == lbl_8038709C) {
        return 0U;
    }
    /* add `extern f32 fn_8015EFD0(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_f31 = fn_8015EFD0((s32) arg1);
    temp_r29 = M2C_FIELD(&lbl_802A65A0, s16 *, 8);
    phi_r30 = 0;
    phi_r31 = (unsigned char *) (M2C_FIELD(&lbl_802A65A0, void **, 0));
    phi_f28 = temp_f1;
loop_11:
    if (phi_r30 < temp_r29) {
        temp_r4 = (unsigned char *) (M2C_FIELD(phi_r31, void **, 0));
        if (((u32) temp_r4 != 0) && ((u32) M2C_FIELD((u32) temp_r4, u32 *, 0) == (u32) M2C_FIELD((u32) phi_r31, u32 *, 4)) && ((u32) M2C_FIELD(arg0, u32 *, 0) != (u32) temp_r4) && (M2C_FIELD(arg0, s32 *, 0x24) & M2C_FIELD((u32) temp_r4, u16 *, 0xC8))) {
            arg_sp10 = M2C_FIELD(phi_r31, f32 *, 0x40);
            arg_sp14 = M2C_FIELD(phi_r31, f32 *, 0x44);
            arg_sp18 = M2C_FIELD(phi_r31, f32 *, 0x48);
            fn_8015E8A8(&arg_sp10, &arg_sp10, arg0 + 4);
            temp_f1_2 = M2C_BITS_F32(fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
            if (temp_f1_2 < phi_f28) {
                ((s32)0);
                if ((fn_8015ECBC(&arg_sp20, &arg_sp10) / (temp_f1 * temp_f1_2)) == temp_f31) {
                    phi_f28 = temp_f1_2;
                    phi_r28 = (u32) M2C_FIELD(phi_r31, void **, 0);
                }
            }
        }
        phi_r30 += 1;
        phi_r31 += 0xA0;
        goto loop_11;
    }
    if (phi_f28 < temp_f1) {
        return phi_r28;
    }
    return 0U;
}
