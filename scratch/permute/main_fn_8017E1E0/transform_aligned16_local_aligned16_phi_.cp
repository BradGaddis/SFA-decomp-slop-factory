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
extern "C" M2C_UNK fn_8017C434(void *);
extern "C" M2C_UNK fn_8017CA10(M2C_UNK, void *);
extern "C" M2C_UNK fn_8017E4A4(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8017EEEC(M2C_UNK, M2C_UNK);

class CUnit {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual M2C_UNK v6();
    virtual u32 v7();
};

extern "C" u32 fn_8017E1E0(u32 arg0, u32 arg1) {
    M2C_UNK *sp14;
    M2C_UNK *sp10;
    M2C_UNK *spC;
    M2C_UNK *sp8;
    M2C_UNK *temp_r5;
    M2C_UNK *temp_r5_2;
    u32 temp_r3;
    u32 temp_r3_2;
    void *phi_r29_2;
    u32 temp_r3_4;
    void *temp_r28;
    u8 *temp_r29;
    u8 *temp_r29_2;
    u32 __attribute__((aligned(16))) phi_r29;
    u32 temp_r3_3;

    if (arg1 >= -0x10U) {
        temp_r3 = fn_8017C434((void *)((void *)((void *)((void *)((void *)((void *)(M2C_FIELD(arg0, u8 **, 0x10) + 0x90)))))));
        phi_r29 = temp_r3;
        phi_r29_2 = (void *) temp_r3;
    } else {
        temp_r3_2 = fn_8017C434((void *)((void *)((void *)((void *)((void *)((void *)(M2C_FIELD(arg0, u8 **, 8) + 0x90)))))));
        phi_r29 = temp_r3_2;
        phi_r29_2 = (void *) temp_r3_2;
    }
    if (phi_r29 == 0) {
        phi_r29_2 = (void *) (arg0 + 0x14);
    }
    if (((CUnit *)(phi_r29_2))->v7() != 0U) {
        return 0U;
    }
    M2C_FIELD(phi_r29_2, s16 *, 0x20) = (s16) (M2C_FIELD(phi_r29_2, s16 *, 0x20) - 1);
    if (M2C_FIELD(phi_r29_2, s16 *, 0x20) < 0) {
        M2C_FIELD(phi_r29_2, s16 *, 0x20) = 0;
    }
    if (M2C_FIELD(phi_r29_2, s16 *, 0x20) != 0) {
        return 1U;
    }
    if ((u32) M2C_FIELD(phi_r29_2, u32 *, 0x1C) != 0U) {
        fn_8017CA10(M2C_FIELD(arg0, s32 *, 4),(void *)((void *)((void *)((void *)((void *)((void *)((void *)(M2C_UNK)(phi_r29_2))))))));
    }
    temp_r28 = M2C_FIELD(phi_r29_2, void **, 0x24);
    if (((CUnit *)(temp_r28))->v7() == 0U) {
        ((CUnit *)(phi_r29_2))->v6();
        if ((M2C_FIELD(temp_r28, s16 *, 0x24) == 0) && (M2C_FIELD(temp_r28, s16 *, 0x20) == 0)) {
            fn_8017E4A4(arg0, M2C_FIELD(temp_r28, u32 *, 0x18));
        }
    }
    if (arg1 >= -0x10U) {
        temp_r29 = (unsigned char *) (M2C_FIELD(arg0, void **, 0x10));
        temp_r3_3 = fn_8017C434((void *)((void *)((void *)((void *)((void *)((void *)((void *)(M2C_UNK)(temp_r29 + 0x90))))))));
        if (temp_r3_3 != 0) {
            sp10 = M2C_FIELD(temp_r29, M2C_UNK **, 0x44);
loop_25:
            if (sp10 == (void *) (temp_r29 + 0x44)) {

            } else if ((u32) (sp10 + 8) == temp_r3_3) {
                sp14 = sp10;
                if ((u32) M2C_FIELD(temp_r29, u32 *, 0x88) != 0U) {
                    *M2C_FIELD(sp10, M2C_UNK **, 4) = (int) (M2C_FIELD(sp10, M2C_UNK **, 0));
                    M2C_FIELD(M2C_FIELD(sp10, M2C_UNK **, 0), M2C_UNK **, 4) = (M2C_UNK *) M2C_FIELD(sp10, M2C_UNK **, 4);
                    temp_r5 = M2C_FIELD(temp_r29, M2C_UNK **, 4);
                    M2C_FIELD(sp10, M2C_UNK **, 0) = temp_r5;
                    M2C_FIELD(sp10, M2C_UNK **, 4) = (M2C_UNK *) M2C_FIELD(temp_r5, M2C_UNK **, 4);
                    *M2C_FIELD(temp_r5, M2C_UNK **, 4) = (int) (sp10);
                    M2C_FIELD(temp_r5, M2C_UNK **, 4) = sp10;
                    M2C_FIELD(temp_r29, u32 *, 0x88) = (u32) (M2C_FIELD(temp_r29, u32 *, 0x88) - 1);
                }
                fn_8017EEEC((u32) (temp_r29 + 0x90), arg1);
            } else {
                sp10 = M2C_FIELD(sp10, M2C_UNK **, 0);
                goto loop_25;
            }
        }
    } else {
        temp_r29_2 = (unsigned char *) (M2C_FIELD(arg0, void **, 8));
        temp_r3_4 = fn_8017C434((void *)((void *)((void *)((void *)((void *)((void *)((void *)(M2C_UNK)(temp_r29_2 + 0x90))))))));
        if (temp_r3_4 != 0) {
            sp8 = M2C_FIELD(temp_r29_2, M2C_UNK **, 0x44);
loop_34:
            if (sp8 != (void *) (temp_r29_2 + 0x44)) {
                if ((u32) (sp8 + 8) == temp_r3_4) {
                    spC = sp8;
                    if ((u32) M2C_FIELD(temp_r29_2, u32 *, 0x88) != 0U) {
                        *M2C_FIELD(sp8, M2C_UNK **, 4) = (int) (M2C_FIELD(sp8, M2C_UNK **, 0));
                        M2C_FIELD(M2C_FIELD(sp8, M2C_UNK **, 0), M2C_UNK **, 4) = (M2C_UNK *) M2C_FIELD(sp8, M2C_UNK **, 4);
                        temp_r5_2 = M2C_FIELD(temp_r29_2, M2C_UNK **, 4);
                        M2C_FIELD(sp8, M2C_UNK **, 0) = temp_r5_2;
                        M2C_FIELD(sp8, M2C_UNK **, 4) = (M2C_UNK *) M2C_FIELD(temp_r5_2, M2C_UNK **, 4);
                        *M2C_FIELD(temp_r5_2, M2C_UNK **, 4) = (int) (sp8);
                        M2C_FIELD(temp_r5_2, M2C_UNK **, 4) = sp8;
                        M2C_FIELD(temp_r29_2, u32 *, 0x88) = (u32) (M2C_FIELD(temp_r29_2, u32 *, 0x88) - 1);
                    }
                    fn_8017EEEC((u32) (temp_r29_2 + 0x90), arg1);
                } else {
                    sp8 = M2C_FIELD(sp8, M2C_UNK **, 0);
                    goto loop_34;
                }
            }
        }
    }
    return 1U;
}
