#include "types.h"

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" M2C_UNK fn_801F75F0(void *, ...);
extern "C" void fn_8_39790(void *, void *, void *);
extern "C" void fn_8_39BB0(void *, s32);
extern "C" void fn_8_4131C(void *, void *, void *, void *);
extern "C" u8 *fn_8_4AB4(M2C_UNK);
extern "C" void fn_8_7634(void *, void *);

class CUnit {
public:
    virtual M2C_UNK v0(M2C_UNK);
};
typedef struct {
    void * f00;
    void * f04;
    u32 f08;
    u32 f0C;
} CObj;

typedef struct {
    void * obj;
    s32 * ref;
} SP;

__declspec(section ".data") extern u32 lbl_8_bss_10[];
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern "C" void *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
extern "C" u32 *lbl_8_bss_24;
extern "C" void *lbl_8_bss_28;
extern "C" void *lbl_8_bss_2C;
__declspec(section ".data") extern u32 lbl_8_bss_30[];
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;
__declspec(section ".data") extern M2C_UNK lbl_8_data_128C;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1334;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1E2C;

extern "C" void fn_8_ED44(u8 *arg0) {
    u32 spOut[4];
    SP sp1;
    SP sp2;
    u8 *sp1C;
    u8 *sp10;
    u8 *sp14;
    u8 *sp8;
    SP *pa;
    u8 *p138;
    u8 *temp_r3;
    u8 *temp_r3_4;
    s32 *temp_r4;
    s32 *temp_r5;
    s32 *temp_r5_2;
    void **temp_r4_2;
    void *temp_r4_3;
    void **temp_r3_3;
    void *temp_r28;
    u32 temp_r7;
    s32 var_r6;
    u32 limit;
    u32 base;
    u32 end;
    s32 temp_r0;
    s8 var_s;

    p138 = arg0 + 0x138;
    temp_r3 = M2C_FIELD(p138, u8 **, 0);
    temp_r4 = M2C_FIELD(temp_r3, s32 **, 0xC);
    pa = &sp1;
    pa->ref = temp_r4;
    pa->obj = M2C_FIELD(temp_r3, void **, 8);
    if (temp_r4 != NULL) {
        M2C_FIELD(temp_r4, s32 *, 0) += 1;
    }
    sp1C = M2C_FIELD(p138, u8 **, 0);
    fn_8_39790(&sp10, arg0 + 0x134, &sp1C);
    var_s = 0;
    temp_r28 = fn_8_4AB4(0xC);
    if (temp_r28 != NULL) {
        ((void (*)(void *, void *)) M2C_FIELD(M2C_FIELD(sp1.obj, void ***, 0), void **, 0x58))(&spOut, sp1.obj);
        M2C_FIELD(temp_r28, void **, 0) = (void *) &lbl_8_data_1334;
        M2C_FIELD(temp_r28, void **, 0) = (void *) &lbl_8_data_128C;
        M2C_FIELD(temp_r28, s32 *, 4) = 0;
        var_s = 1;
        M2C_FIELD(temp_r28, void **, 0) = (void *) &lbl_8_data_1E2C;
        M2C_FIELD(temp_r28, u32 *, 8) = spOut[0];
    }
    fn_8_7634(&sp2, temp_r28);
    sp14 = p138;
    fn_8_4131C(&sp8, arg0 + 0x134, &sp14, &sp2);
    temp_r4 = (s32 *) sp2.ref;
    if (temp_r4 != NULL) {
        temp_r0 = *temp_r4 - 1;
        *temp_r4 = temp_r0;
        if (temp_r0 == 0) {
            temp_r5 = (s32 *) sp2.ref;
            if (temp_r5 != NULL) {
                temp_r3_4 = (u8 *) temp_r5 - 0x10;
                if ((s32) temp_r3_4 & 0xF) {
                    fn_801F75F0((void *) &lbl_8_rodata_304, (u32) temp_r5);
                } else if ((s32) ((CObj *)(temp_r3_4))->f0C != 0) {
                    fn_801F75F0((void *) &lbl_8_rodata_330, ((CObj *)(temp_r3_4))->f0C, 0);
                } else if (((base = lbl_8_bss_10[0], end = base + lbl_8_bss_14, (unsigned int) temp_r5 < base) || ((unsigned int) temp_r5 >= end))) {
                    fn_801F75F0((void *) &lbl_8_rodata_364);
                } else {
                    temp_r4_2 = (void **) (((CObj *)(temp_r3_4))->f04);
                    if (temp_r4_2 != NULL) {
                        *temp_r4_2 = ((CObj *)(temp_r3_4))->f00;
                    }
                    temp_r4_3 = ((CObj *)(temp_r3_4))->f00;
                    if (temp_r4_3 != NULL) {
                        M2C_FIELD(temp_r4_3, void ***, 4) = (void **) ((CObj *)(temp_r3_4))->f04;
                    }
                    if ((void *) lbl_8_bss_2C == temp_r3_4) {
                        lbl_8_bss_2C = ((CObj *)(temp_r3_4))->f00;
                    }
                    limit = lbl_8_bss_34;
                    temp_r7 = ((CObj *)(temp_r3_4))->f08;
                    var_r6 = (1 << (lbl_8_bss_30[0] + 1 + temp_r7)) + 0x10;
                    if (temp_r7 >= limit) {
                        var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((void *) lbl_8_bss_18 == (void *) (temp_r3_4 + var_r6)) {
                        lbl_8_bss_18 = temp_r3_4;
                        lbl_8_bss_1C += var_r6;
                    } else if (temp_r7 >= limit) {
                        if ((void *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3_4;
                        }
                        ((CObj *)(temp_r3_4))->f04 = (void *) 0;
                        ((CObj *)(temp_r3_4))->f00 = (void *) lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3_4;
                    } else {
                        ((CObj *)(temp_r3_4))->f00 = (void *) lbl_8_bss_24[temp_r7];
                        lbl_8_bss_24[((CObj *)(temp_r3_4))->f08] = (u32) temp_r3_4;
                    }
                }
            }
            temp_r3_3 = (void **) sp2.obj;
            if (temp_r3_3 != NULL) {
                ((CUnit *)(temp_r3_3))->v0(1);
            }
        }
        sp2.ref = 0;
        sp2.obj = 0;
    }
    if (var_s != 0) {
        fn_8_39BB0(&spOut, -1);
    }
    temp_r5_2 = (s32 *) sp1.ref;
    if (temp_r5_2 != NULL) {
        temp_r0 = *temp_r5_2 - 1;
        *temp_r5_2 = temp_r0;
        if (temp_r0 == 0) {
            if (temp_r5_2 != NULL) {
                temp_r3_4 = (u8 *) temp_r5_2 - 0x10;
                if ((s32) temp_r3_4 & 0xF) {
                    fn_801F75F0((void *) &lbl_8_rodata_304, (u32) temp_r5_2);
                } else if ((s32) ((CObj *)(temp_r3_4))->f0C != 0) {
                    fn_801F75F0((void *) &lbl_8_rodata_330, ((CObj *)(temp_r3_4))->f0C, 0);
                } else if (((base = lbl_8_bss_10[0], end = base + lbl_8_bss_14, (unsigned int) temp_r5_2 < base) || ((unsigned int) temp_r5_2 >= end))) {
                    fn_801F75F0((void *) &lbl_8_rodata_364);
                } else {
                    temp_r4_2 = (void **) (((CObj *)(temp_r3_4))->f04);
                    if (temp_r4_2 != NULL) {
                        *temp_r4_2 = ((CObj *)(temp_r3_4))->f00;
                    }
                    temp_r4_3 = ((CObj *)(temp_r3_4))->f00;
                    if (temp_r4_3 != NULL) {
                        M2C_FIELD(temp_r4_3, void ***, 4) = (void **) ((CObj *)(temp_r3_4))->f04;
                    }
                    if ((void *) lbl_8_bss_2C == temp_r3_4) {
                        lbl_8_bss_2C = ((CObj *)(temp_r3_4))->f00;
                    }
                    limit = lbl_8_bss_34;
                    temp_r7 = ((CObj *)(temp_r3_4))->f08;
                    var_r6 = (1 << (lbl_8_bss_30[0] + 1 + temp_r7)) + 0x10;
                    if (temp_r7 >= limit) {
                        var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((void *) lbl_8_bss_18 == (void *) (temp_r3_4 + var_r6)) {
                        lbl_8_bss_18 = temp_r3_4;
                        lbl_8_bss_1C += var_r6;
                    } else if (temp_r7 >= limit) {
                        if ((void *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3_4;
                        }
                        ((CObj *)(temp_r3_4))->f04 = (void *) 0;
                        ((CObj *)(temp_r3_4))->f00 = (void *) lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3_4;
                    } else {
                        ((CObj *)(temp_r3_4))->f00 = (void *) lbl_8_bss_24[temp_r7];
                        lbl_8_bss_24[((CObj *)(temp_r3_4))->f08] = (u32) temp_r3_4;
                    }
                }
            }
            temp_r3_3 = (void **) sp1.obj;
            if (temp_r3_3 != NULL) {
                ((CUnit *)(temp_r3_3))->v0(1);
            }
        }
        sp1.ref = 0;
        sp1.obj = 0;
    }
}