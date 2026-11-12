#include "types.h"

class Cmd {
public:
    virtual ~Cmd();
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void m10();
    virtual void m11();
    virtual void m12();
    virtual void m13();
    virtual void m14();
    virtual void m15();
    virtual void m16();
    virtual void m17();
    virtual void m18();
    virtual void m19();
    virtual void m20();
    virtual void m21();
    virtual void m22();
    virtual void m23();
    virtual void m24();
    virtual void m25();
    virtual void m26();
    virtual void m27();
    virtual void m28();
    virtual void m29();
    virtual void m30();
    virtual void m31();
    virtual void m32();
    virtual void m33();
    virtual void m34();
    virtual void m35();
    virtual void m36();
    virtual void m37();
    virtual void m38();
    virtual void *m39();
};

struct Key {
    void *owner;   /* 0x00 */
    s32 idx;       /* 0x04 */
    u32 a;         /* 0x08 */
    u32 b;         /* 0x0C */
};

struct Q {
    void *p;       /* 0x00 */
    u8 b;          /* 0x04 */
};

extern "C" {
extern s32 fn_8_2BB0(void *self, s32 a, u32 name);
extern void fn_8_3B644(void *buf, u32 name, void *out);
extern void fn_8_420C0(void *q, void *map, void *buf);
extern void fn_8_39BB0(void *obj, s32 a, void *b);
extern void fn_8_42660(void *obj);
extern void *fn_8_3AFC0(void *self, void *key);

void fn_8_318B4(u8 *p, u8 *self)
{
    Key k;
    u32 buf[3];
    volatile Q d2;
    Q q;
    volatile Q d1;
    u32 out;
    u8 *node;
    u32 name;
    u8 *m;
    u8 *x;

    *(u8 **)(p + 0x28) = self;
    fn_8_42660(p + 0x18);
    for (node = (u8 *)((Cmd *)p)->m39(); node != NULL && (name = *(u32 *)node) != 0;
         node += 0x10) {
        k.owner = self;
        k.a = 0;
        k.b = 0;
        k.idx = fn_8_2BB0(*(void **)(self + 4), 7, name);
        if (k.idx == -1) {
            fn_8_3B644(buf, name, &out);
            m = (u8 *)k.owner + 8;
            fn_8_420C0(&q, m, buf);
            d1.p = q.p;
            d1.b = q.b;
            d2.p = q.p;
            d2.b = q.b;
            k.a = (u32)m;
            x = (u8 *)q.p + 0xC;
            k.b = (u32)x;
            fn_8_39BB0(buf, -1, q.p);
        }
        *(u32 *)((u8 *)fn_8_3AFC0(p + 0x18, &k) + 0x10) = (u32)node;
    }
}
}
