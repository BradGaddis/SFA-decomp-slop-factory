#include "types.h"

class Node {
public:
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void v40(s32);
    virtual void v44();
    virtual void v48();
    virtual void v4c(s32);
    virtual void v50(u32);
    virtual void v54(f32);
    virtual void v58(s32);
};

class DNode {
public:
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void v40(s32);
    virtual void v44();
    virtual void v48();
    virtual void v4c(s32);
    virtual void v50(u32);
    virtual void v54(f64);
    virtual void v58(s32);
};

extern "C" void fn_8_DC4(u8 *a0) {
    u8 *end;
    u8 *p;
    Node *obj;
    u32 fbuf;
    u64 dbuf;
    s32 v;
    s16 len;
    u8 raw;
    s32 op;

    len = (*(u8 **)(a0 + 0x14))[0] | ((*(u8 **)(a0 + 0x14))[1] << 8);
    *(u8 **)(a0 + 0x14) = *(u8 **)(a0 + 0x14) + 2;
    end = *(u8 **)(a0 + 0x14) + len;
    while (*(u8 **)(a0 + 0x14) < end) {
        raw = *(u8 *)(*(u8 **)(a0 + 0x14));
        op = (s8)raw;
        (*(u8 **)(a0 + 0x14))++;
        switch (op) {
        case 0:
            p = *(u8 **)(a0 + 0x14);
            v = p[0] | (p[1] << 8) | (p[2] << 16) | (p[3] << 24);
            *(u8 **)(a0 + 0x14) = p + 4;
            obj = (Node *)*(u8 **)(a0 + 0xC);
            obj->v40(v);
            break;
        case 1:
            p = *(u8 **)(a0 + 0x14);
            v = p[0] | (p[1] << 8) | (p[2] << 16) | (p[3] << 24);
            *(u8 **)(a0 + 0x14) = p + 4;
            fbuf = v;
            obj = (Node *)*(u8 **)(a0 + 0xC);
            obj->v54(*(f32 *)&fbuf);
            break;
        case 2:
            obj = (Node *)*(u8 **)(a0 + 0xC);
            obj->v44();
            break;
        case 3:
            obj = (Node *)*(u8 **)(a0 + 0xC);
            obj->v48();
            break;
        case 4:
            p = *(u8 **)(a0 + 0x14);
            v = (s8)p[0];
            *(u8 **)(a0 + 0x14) = p + 1;
            obj = (Node *)*(u8 **)(a0 + 0xC);
            obj->v4c(v);
            break;
        case 5:
            p = *(u8 **)(a0 + 0x14);
            v = (s8)p[0];
            *(u8 **)(a0 + 0x14) = p + 1;
            obj = (Node *)*(u8 **)(a0 + 0xC);
            obj->v50(v != 0);
            break;
        case 6:
            p = *(u8 **)(a0 + 0x14);
            ((u32 *)&dbuf)[1] = p[4] | (p[5] << 8) | (p[6] << 16) | (p[7] << 24);
            ((u32 *)&dbuf)[0] = p[0] | (p[1] << 8) | (p[2] << 16) | (p[3] << 24);
            *(u8 **)(a0 + 0x14) = p + 8;
            ((DNode *)*(u8 **)(a0 + 0xC))->v54(*(f64 *)&dbuf);
            break;
        case 7:
            p = *(u8 **)(a0 + 0x14);
            v = p[0] | (p[1] << 8) | (p[2] << 16) | (p[3] << 24);
            *(u8 **)(a0 + 0x14) = p + 4;
            obj = (Node *)*(u8 **)(a0 + 0xC);
            obj->v58(v);
            break;
        }
    }
}
