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

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8017C340(void *);
extern "C" M2C_UNK fn_8017CA10(M2C_UNK, void *);
extern "C" M2C_UNK fn_8017EC40(M2C_UNK, M2C_UNK);

class CUnit {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual u32 v7();
};

extern "C" u32 fn_8017E4A4(u32 arg0, u32 arg1) {
    u8 *sp8;
    u8 *spC;
    u8 *temp_r5;
    u32 temp_r3_2;
    u8 *temp_r30;
    void *temp_r3;
    void *phi_r30;

    temp_r3 = (void *) (fn_8017C340((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)(M2C_FIELD(arg0, u8 **, 0xC) + 0x70))))))))))))));
    phi_r30 = temp_r3;
    if (temp_r3 == NULL) {
        phi_r30 = (void *) (arg0 + 0x4C);
    }
    if (((CUnit *)(phi_r30))->v7() != 0U) {
        return 0U;
    }
    M2C_FIELD(phi_r30, s16 *, 0x20) = (s16) (M2C_FIELD(phi_r30, s16 *, 0x20) - 1);
    if (M2C_FIELD(phi_r30, s16 *, 0x20) < 0) {
        M2C_FIELD(phi_r30, s16 *, 0x20) = 0;
    }
    if (M2C_FIELD(phi_r30, s16 *, 0x20) != 0) {
        return 1U;
    }
    if ((u32) M2C_FIELD(phi_r30, u32 *, 0x1C) != 0U) {
        fn_8017CA10(M2C_FIELD(arg0, s32 *, 4),(void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)(M2C_UNK)(phi_r30))))))))))))));
    }
    if (M2C_FIELD(phi_r30, s16 *, 0x24) == 0) {
        temp_r30 = (unsigned char *) (M2C_FIELD(arg0, void **, 0xC));
        /* add `extern f32 fn_8017C340(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_r3_2 = fn_8017C340((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)(M2C_UNK)(temp_r30 + 0x70))))))))))))));
        if (temp_r3_2 != 0U) {
            sp8 = (u8 *)(M2C_FIELD(temp_r30, M2C_UNK **, 0x34));
loop_18:
            if (sp8 != (void *) (temp_r30 + 0x34)) {
                if ((u32) (sp8 + 8) == temp_r3_2) {
                    spC = (u8 *)(sp8);
                    if ((u32) M2C_FIELD(temp_r30, u32 *, 0x68) != 0U) {
                        *M2C_FIELD(sp8, M2C_UNK **, 4) = (int) (M2C_FIELD(sp8, M2C_UNK **, 0));
                        M2C_FIELD(M2C_FIELD(sp8, M2C_UNK **, 0), M2C_UNK **, 4) = (M2C_UNK *) M2C_FIELD(sp8, M2C_UNK **, 4);
                        temp_r5 = (u8 *)(M2C_FIELD(temp_r30, M2C_UNK **, 4));
                        M2C_FIELD(sp8, M2C_UNK **, 0) = (M2C_UNK *)temp_r5;
                        M2C_FIELD(sp8, M2C_UNK **, 4) = (M2C_UNK *) M2C_FIELD(temp_r5, M2C_UNK **, 4);
                        *M2C_FIELD(temp_r5, M2C_UNK **, 4) = (int) (sp8);
                        M2C_FIELD(temp_r5, M2C_UNK **, 4) = (M2C_UNK *)sp8;
                        M2C_FIELD(temp_r30, u32 *, 0x68) = (u32) (M2C_FIELD(temp_r30, u32 *, 0x68) - 1);
                    }
                    fn_8017EC40((u32) (temp_r30 + 0x70), arg1);
                } else {
                    sp8 = (u8 *)(M2C_FIELD(sp8, M2C_UNK **, 0));
                    goto loop_18;
                }
            }
        }
    }
    return 1U;
}
