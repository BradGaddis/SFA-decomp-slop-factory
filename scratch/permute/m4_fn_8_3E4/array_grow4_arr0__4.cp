#include "types.h"

struct Iface {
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
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void fn(u32, u32);
};

struct Self {
    u8 pad0[0xC];
    Iface *fC;    // 0xC
    u8 *base10;   // 0x10
    u8 *pos14;    // 0x14
};

extern "C" void fn_8_3E4(Self *self) {
    u8 *p = self->pos14;
    u32 v = p[4] | (p[1] << 8) | (p[2] << 16) | (p[3] << 24);
    self->pos14 = p + 4;
    u8 *q = self->pos14;
    s16 n = q[0] | (q[1] << 8);
    self->pos14 = q + 2;
    self->pos14 = (u8 *)((s32)self->pos14 + n * 4);
    self->fC->fn((u32)self->pos14 + 2 - (u32)self->base10, v);
    u8 *r = self->pos14;
    s16 m = r[0] | (r[1] << 8);
    self->pos14 = r + 2;
    self->pos14 = (u8 *)((s32)self->pos14 + m);
}
