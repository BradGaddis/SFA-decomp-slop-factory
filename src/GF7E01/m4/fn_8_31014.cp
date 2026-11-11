#include "types.h"

class CUnit {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual u32 * v40();
};

struct SOp {
    u8 * p;
    s32 idx;
    u8 * q;
    s32 r;
};

struct SOut {
    s32 d;
    u8 b;
};

struct SBuf {
    struct SOut a;
    struct SOut out;
    struct SOut c;
    u8 buf[12];
};

struct SAll {
    struct SBuf sb;
    struct SOp op;
};

extern "C" s32 fn_8_2BB0(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8_39BB0(void *, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" void *fn_8_3AFC0(void *, void **);
extern "C" M2C_UNK fn_8_3B644(void *, M2C_UNK, void *);
extern "C" M2C_UNK fn_8_420C0(void *, void *, void *);
extern "C" M2C_UNK fn_8_42660(void *);

extern "C" void fn_8_31014(u8 *arg0, u8 *arg1) {
    u32 w08;
    struct SAll all;
    u32 *p;
    u32 t;
    u8 *q;
    s32 d;
    u8 b;

    *(void **)(arg0 + 0x28) = arg1;
    fn_8_42660(arg0 + 0x18);
    p = ((CUnit *)arg0)->v40();
    for (; p != 0 && (t = *p) != 0; p += 4) {
        all.op.p = arg1;
        all.op.q = 0;
        all.op.r = 0;
        all.op.idx = fn_8_2BB0(*(s32 *)(arg1 + 4), 7, t);
        if (all.op.idx == -1) {
            fn_8_3B644(all.sb.buf, t, &w08);
            q = all.op.p + 8;
            fn_8_420C0(&all.sb.out, q, all.sb.buf);
            d = all.sb.out.d;
            b = all.sb.out.b;
            all.sb.a.d = d;
            all.sb.a.b = b;
            all.sb.c.d = d;
            all.sb.c.b = b;
            all.op.q = q;
            all.op.r = d + 0xc;
            fn_8_39BB0(all.sb.buf, -1, d, d + 0xc);
        }
        *(u32 *)((u8 *)fn_8_3AFC0(arg0 + 0x18, (void **)&all.op) + 0x10) = (u32)p;
            }
}
