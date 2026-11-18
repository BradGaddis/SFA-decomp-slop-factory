#include "types.h"












#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

typedef struct {
    u32 __attribute__((aligned(16))) f00;
    u8 f04;
    u8 pad_05[0x3];
    void * f08;
    u32 f0C;
    u32 f10;
    u32 f14;
} CObj;

extern "C" M2C_UNK __ptmf_scall(void *);                       /* extern */
void *fn_8_5039C(void *, M2C_UNK);                  /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8_data_9B0;
__declspec(section ".data") extern M2C_UNK lbl_8_data_9E4;
__declspec(section ".data") extern M2C_UNK lbl_8_data_9F4;

extern "C" s32 fn_8_2954(void *arg0, s32 arg1, u8 arg2) {
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    void **temp_r3;
    void *temp_r28;
    void *temp_r3_2;
    void *phi_r28;
    s32 phi_r31;

  sp18 = M2C_FIELD(&lbl_8_data_9B0, s32 *, 4);
     sp14 = M2C_FIELD(&lbl_8_data_9B0, s32 *, 0);
  temp_r28 = M2C_FIELD(arg0, void **, 0xE4);
     sp1C = M2C_FIELD(&lbl_8_data_9B0, s32 *, 8);
    phi_r28 = temp_r28;
    phi_r31 = 0;
    if (arg1 != (s32) M2C_FIELD(temp_r28, s32 *, 0x94)) {
        goto block_2;
    }
    goto block_3;
block_2:
    phi_r28 = fn_8_5039C((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)(temp_r28)))))))))),1);
block_3:
    if (phi_r28 == NULL) {
        goto block_5;
    }
    __ptmf_scall((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)(M2C_UNK)(phi_r28)))))))))));
    phi_r31 = 1;
block_5:
    if (phi_r28 == NULL) {
        goto block_7;
    }
    if (arg2 == 0) {
        goto block_10;
    }
block_7:
    temp_r3 = M2C_FIELD(arg0, void ***, 0xD0);
    temp_r3_2 = M2C_FIELD(*temp_r3, void *(**)(void **, M2C_UNK), 0xC)(temp_r3, 0x18);
    if (temp_r3_2 == NULL) {
        goto block_9;
    }
    sp8 = sp14;
    ((CObj *)(temp_r3_2))->f08 = &lbl_8_data_9F4;
    ((CObj *)(temp_r3_2))->f00 = arg1;
    ((CObj *)(temp_r3_2))->f04 = arg2;
    ((CObj *)(temp_r3_2))->f08 = &lbl_8_data_9E4;
    ((CObj *)(temp_r3_2))->f0C = sp14;
    ((CObj *)(temp_r3_2))->f10 = sp18;
    spC = sp18;
    sp10 = sp1C;
    ((CObj *)(temp_r3_2))->f14 = sp1C;
block_9:
    M2C_FIELD(*temp_r3, M2C_UNK (**)(void **, void *), 0x28)(temp_r3, temp_r3_2);
block_10:
    return phi_r31;
}
