#include "types.h"

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" M2C_UNK fn_801F75F0(void *, ...);
extern "C" void fn_8_39790(void *, void *, void *);
extern "C" void fn_8_39BB0(void *, s32);
extern "C" void fn_8_3B644(void *, void *, void *);
extern "C" void fn_8_3B768(void *, void *, s32, void *, s32);
extern "C" void fn_8_4131C(void *, void *, void *, void *);
extern "C" u8 *fn_8_4AB4(M2C_UNK);
extern "C" void fn_8_7634(void *, void *);

class CUnit {
public:
    virtual M2C_UNK v0(M2C_UNK);
};
class CUnitA {
public:
    virtual M2C_UNK v0();
    virtual M2C_UNK v1();
    virtual M2C_UNK v2();
    virtual M2C_UNK v3();
    virtual M2C_UNK v4();
    virtual M2C_UNK v5();
    virtual M2C_UNK v6();
    virtual M2C_UNK v7();
    virtual M2C_UNK v8();
    virtual M2C_UNK v9();
    virtual M2C_UNK v10();
    virtual M2C_UNK v11();
    virtual M2C_UNK v12();
    virtual M2C_UNK v13();
    virtual M2C_UNK v14();
    virtual M2C_UNK v15();
    virtual M2C_UNK v16();
    virtual M2C_UNK v17();
    virtual M2C_UNK v18();
    virtual M2C_UNK v19();
    virtual M2C_UNK v20();
    virtual M2C_UNK v21();
    virtual M2C_UNK v22();
    virtual M2C_UNK v23();
    virtual M2C_UNK v24();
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
__declspec(section ".data") extern M2C_UNK lbl_8_data_1D68;

extern "C" void fn_8_D93C(u8 *arg0) {
    u32 sp30[3];
    SP spA;
    SP spB;
    SP *pa;
    u8 *p138;
    u8 *sp1C;
    u8 *sp18;
    u8 *sp14;
    u8 *sp10;
    u8 spC[2];
    u8 *sp8;
    u8 *temp_r3;
    void **temp_r3_2;
    u8 *temp_r3_4;
    s32 *temp_r4;
    s32 *temp_r5;
    s32 *temp_r5_2;
    void **temp_r4_2;
    void *temp_r4_3;
    void **temp_r3_3;
    void *temp_r29;
    u32 temp_r7;
    s32 var_r6;
    u32 limit;
    u32 base;
    u32 end;
    s32 temp_r0;
    s8 var_s;

    temp_r3 = M2C_FIELD(arg0, u8 **, 0x138);
    temp_r4 = M2C_FIELD(temp_r3, s32 **, 0xC);
    temp_r29 = M2C_FIELD(temp_r3, void **, 8);
    pa = &spA;
    pa->ref = temp_r4;
    pa->obj = temp_r29;
    if (temp_r4 != NULL) {
        M2C_FIELD(temp_r4, s32 *, 0) += 1;
    }
    p138 = arg0 + 0x138;
    sp1C = M2C_FIELD(p138, u8 **, 0);
    fn_8_39790(&sp18, arg0 + 0x134, &sp1C);
    temp_r3_3 = (void **) spA.obj;
    spC[0] = (u8) ((CUnitA *)(temp_r3_3))->v24();
    spC[1] = 0;
    var_s = 0;
    temp_r3 = fn_8_4AB4(0x28);
    if (temp_r3 != NULL) {
        fn_8_3B644(&sp30, spC, &sp8);
        M2C_FIELD(temp_r3, void **, 0) = (void *) &lbl_8_data_1334;
        M2C_FIELD(temp_r3, void **, 0) = (void *) &lbl_8_data_128C;
        M2C_FIELD(temp_r3, s32 *, 4) = 0;
        var_s = 1;
        M2C_FIELD(temp_r3, void **, 0) = (void *) &lbl_8_data_1D68;
        M2C_FIELD(temp_r3, u8 *, 8) = 1;
        M2C_FIELD(temp_r3, s32 *, 0xC) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x10) = -1;
        M2C_FIELD(temp_r3, s32 *, 0x14) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x18) = 0;
        fn_8_3B768(temp_r3 + 0x1C, &sp30, 1, (void *) &lbl_8_data_1D68, 0);
    }
    fn_8_7634(&spB, temp_r3);
    sp14 = p138;
    fn_8_4131C(&sp10, arg0 + 0x134, &sp14, &spB);
    temp_r4 = (s32 *) spB.ref;
    if (temp_r4 != NULL) {
        temp_r0 = *temp_r4 - 1;
        *temp_r4 = temp_r0;
        if (temp_r0 == 0) {
            temp_r5 = (s32 *) spB.ref;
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
            temp_r3_3 = (void **) spB.obj;
            if (temp_r3_3 != NULL) {
                ((CUnit *)(temp_r3_3))->v0(1);
            }
        }
        spB.ref = 0;
        spB.obj = 0;
    }
    if (var_s != 0) {
        fn_8_39BB0(&sp30, -1);
    }
    temp_r5_2 = (s32 *) spA.ref;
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
            temp_r3_2 = (void **) spA.obj;
            if (temp_r3_2 != NULL) {
                ((CUnit *)(temp_r3_2))->v0(1);
            }
        }
        spA.ref = 0;
        spA.obj = 0;
    }
}