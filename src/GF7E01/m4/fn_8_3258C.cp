#include "types.h"
typedef struct { u32 a; u32 b; u32 c; u32 d; } T16;
typedef struct { u8 pad[0x28]; void* f28; void* f2c; u32 unk30; void* f34; } Obj;
typedef struct { void* o0; u32 pad; void* o1; } Q;

struct NObj;

struct Vtbl {
    virtual void a00();
    virtual void a01();
    virtual void a02();
    virtual void a03();
    virtual void a04();
    virtual void a05();
    virtual void a06();
    virtual void a07();
    virtual int  a08();                 /* 0x28 */
    virtual void a09();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual T16  a19(void*, void*);     /* 0x54 */
    virtual void a20();
    virtual void a21();
    virtual int  a22();                 /* 0x60 */
};

struct NObj : public Vtbl { };

extern void fn_8_27C08(void*, int, T16*, int);
extern void fn_8_7634(void*, int);

extern "C" void fn_8_3258C(void* self, Obj* b) {
    T16 copy;
    T16 tmp;
    Q* q = (Q*)b->f34;
    void* o1 = q->o1;
    tmp = ((NObj*)q->o0)->a19(b->f28, b->f34);
    copy = tmp;
    fn_8_27C08(b->f28, ((NObj*)b->f2c)->a08(), &copy, ((NObj*)o1)->a22());
    fn_8_7634(self, 0);
}
