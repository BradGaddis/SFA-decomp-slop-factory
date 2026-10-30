#include "types.h"

struct Inner {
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
    virtual u8 fn(void *);
};

struct RefCounted {
    u32 count;  // 0x0
};

struct Res {
    Inner *ptr;       // 0x0
    RefCounted *ref;  // 0x4
};

struct Pair {
    Res first;   // 0x0
    Res second;  // 0x8
};

struct Self {
    u8 pad0[0x34];
    Pair *pair34;  // 0x34
};

extern "C" void fn_8_36270(Res *out, Self *self) {
    Pair *p = self->pair34;
    Inner *in = p->first.ptr;
    Res *src;
    if (in->fn(p->second.ptr) != 0) {
        src = &((Pair *)self->pair34)->first;
    } else {
        src = &((Pair *)self->pair34)->second;
    }
    *out = *src;
    if (out->ref != 0) {
        out->ref->count += 1;
    }
}
