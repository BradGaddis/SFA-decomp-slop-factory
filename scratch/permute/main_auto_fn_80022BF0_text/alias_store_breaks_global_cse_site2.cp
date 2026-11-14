#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8015E8A8(void *, void *, void *);
extern "C" M2C_UNK fn_8015ECE4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_80223B40;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern "C" const f32 lbl_80386FDC;

extern "C" u32 fn_80022BF0(u32 arg0, u32 arg1, f32 farg0) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))

    f32 temp_f1;
    u8 *temp_r30;
    s32 phi_r29;
    u8 *phi_r30;
    f32 phi_f31;
    u8 *phi_r31;

    f32 __m2c_bw1;
    phi_r30 = (unsigned char *) (M2C_FIELD(&lbl_802A2B60, void **, 0x184));
    phi_f31 = lbl_80386FDC + farg0;
    phi_r31 = (u8 *) 0;
    if ((void *) M2C_FIELD(&lbl_802A2B60, void **, 0x184) == NULL) {
        return -1U;
    }
    phi_r29 = (s32) M2C_FIELD(M2C_FIELD(&lbl_802A2B60, void **, 0x184), u16 *, 8);
loop_7:
    phi_r29 -= 1;
    if (phi_r29 > 0) {
  phi_r30 = temp_r30;
   temp_r30 = (unsigned char *) (M2C_FIELD(phi_r30, void **, 0x18));
        if (temp_r30 != NULL) {
            if ((u8) M2C_FIELD(temp_r30, u8 *, 4) == 9) {
                fn_8015E8A8((void *)(&arg_sp10),(void *)((void *) arg0),(void *)((void *)(M2C_UNK)(temp_r30 + 0x80)));
                __m2c_bw1 = (fn_8015ECE4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
                temp_f1 = (*( f32 *)(void *)&__m2c_bw1);
                if (phi_f31 > temp_f1) {
                    phi_f31 = temp_f1;
                    *((s32 *) &phi_r31) = temp_r30;
                }
            }
            goto loop_7;
        }
    }
    if (phi_r31 != NULL) {
        if ((u16) M2C_FIELD(phi_r31, u16 *, 0x168) >= 0x1EU) {
            return -1U;
        }
        M2C_FIELD(phi_r31, u32 *, 0x178) = arg1;
        M2C_FIELD(phi_r31, s8 *, 0x172) = 2;
        return (u32) *((u8 *)&lbl_80223B40 + (M2C_FIELD(phi_r31, u16 *, 0x168) * 0xE));
    }
    return -1U;
}
