#include "types.h"













#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

typedef struct {
    void * f00;
    u32 f04;
    u8 f08;
    u8 pad_09[0x3];
    void * f0C;
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1C;
    u32 f20;
    u32 f24;
} CObj;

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
    void * f00;
    u32 f04;
    u8 f08;
    u8 pad_09[0x3];
    void * f0C;
    u32 f10;
    void * f14;
    u32 f18;
    u32 f1C;
    u32 f20;
    u32 f24;
} CObj;

 s32 fn_8_2B54(M2C_UNK, M2C_UNK);                            /* extern */
 s32 fn_8_2BB0(M2C_UNK, M2C_UNK, void *);             /* extern */
 M2C_UNK fn_8_39BB0(void *, M2C_UNK, M2C_UNK, M2C_UNK);   /* extern */
 M2C_UNK fn_8_3B644(void *, void *, void *); /* extern */
 M2C_UNK fn_8_420C0(void *, void *, void *);       /* extern */
void *fn_8_4AB4(M2C_UNK);                           /* extern */
 M2C_UNK fn_8_7634(M2C_UNK, void *);                     /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8_data_128C;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1334;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1D68;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_4F8;

 void fn_8_33F30(s32 arg0, void *arg1) {
    s32 sp34;
    void *sp30;
    s32 sp2C;
    u8 *sp28;
    M2C_UNK sp1C;
    s32 sp14;
    u8 sp10;
    s32 spC;
    M2C_UNK sp8;
    s32 temp_r3_4;
    s32 temp_r3_6;
    s32 temp_r6;
    void **temp_r3;
    void *temp_r29;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r3_5;
    void *temp_r4;

    u8 *sp18;
    temp_r3 = M2C_FIELD(arg1, void ***, 0x2C);
    temp_r3_2 = M2C_FIELD(*temp_r3, void *(**)(void **), 0x28)(temp_r3);
    if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0x94) != -1) {
        goto block_6;
    }
    temp_r3_3 = fn_8_4AB4(0x28);
    if (temp_r3_3 == NULL) {
        goto block_5;
    }
    temp_r4 = M2C_FIELD(arg1, void **, 0x28);
    sp30 = (void *) 0;
    sp28 = (unsigned char *) (temp_r4);
    sp34 = 0;
    temp_r3_4 = fn_8_2BB0(M2C_FIELD(temp_r4, s32 *, 4),7,(void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)(&lbl_8_rodata_4F8))))))))));
    *((s32 *) &sp2C) = temp_r3_4;
    if (temp_r3_4 != -1) {
        goto block_4;
    }
    fn_8_3B644((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)(&sp1C))))))))),(void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)(&lbl_8_rodata_4F8))))))))),(void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)(&sp8))))))))));
    temp_r29 = sp28 + 8;
    fn_8_420C0((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)(&sp14))))))))),(void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)(M2C_UNK)(temp_r29)))))))))),(void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)(&sp1C))))))))));
    temp_r6 = sp14 + 0xC;
    *((s32 *) &spC) = sp14;
    sp10 = (unsigned char) (sp18);
    sp30 = temp_r29;
    *((s32 *) &sp34) = temp_r6;
    fn_8_39BB0((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)(&sp1C))))))))),-1,sp14,temp_r6);
block_4:
    ((CObj *)(temp_r3_3))->f00 = &lbl_8_data_1334;
    ((CObj *)(temp_r3_3))->f00 = &lbl_8_data_128C;
    ((CObj *)(temp_r3_3))->f04 = 0;
    ((CObj *)(temp_r3_3))->f00 = &lbl_8_data_1D68;
    ((CObj *)(temp_r3_3))->f08 = 0;
    ((CObj *)(temp_r3_3))->f0C = sp28;
    ((CObj *)(temp_r3_3))->f10 = sp2C;
    ((CObj *)(temp_r3_3))->f14 = sp30;
    ((CObj *)(temp_r3_3))->f18 = sp34;
    ((CObj *)(temp_r3_3))->f1C = 0;
    ((CObj *)(temp_r3_3))->f20 = 0;
    ((CObj *)(temp_r3_3))->f24 = 0;
    ((CObj *)(temp_r3_3))->f20 = 0;
block_5:
    fn_8_7634(arg0,(void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)(M2C_UNK)(temp_r3_3)))))))))));
    return;
block_6:
    temp_r3_5 = fn_8_4AB4(0x28);
    if (temp_r3_5 == NULL) {
        goto block_8;
    }
    temp_r3_6 = fn_8_2B54(M2C_FIELD(arg1, s32 *, 0x38), M2C_FIELD(temp_r3_2, s32 *, 0x94));
    ((CObj *)(temp_r3_5))->f00 = &lbl_8_data_1334;
    ((CObj *)(temp_r3_5))->f00 = &lbl_8_data_128C;
    ((CObj *)(temp_r3_5))->f04 = 0;
    ((CObj *)(temp_r3_5))->f00 = &lbl_8_data_1D68;
    ((CObj *)(temp_r3_5))->f08 = 0;
    ((CObj *)(temp_r3_5))->f0C = (void *) M2C_FIELD(arg1, void **, 0x28);
    ((CObj *)(temp_r3_5))->f10 = temp_r3_6;
    ((CObj *)(temp_r3_5))->f14 = 0;
    ((CObj *)(temp_r3_5))->f18 = 0;
    ((CObj *)(temp_r3_5))->f1C = 0;
    ((CObj *)(temp_r3_5))->f20 = 0;
    ((CObj *)(temp_r3_5))->f24 = 0;
    ((CObj *)(temp_r3_5))->f20 = 0;
block_8:
    fn_8_7634(arg0,(void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)(M2C_UNK)(temp_r3_5)))))))))));
    return;
}
