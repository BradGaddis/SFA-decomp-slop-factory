#include "types.h"
extern "C" void fn_8_9114(void *);

struct Base8 { u8 pad[8]; };
class Obj : public Base8 { public: virtual void c(int); };
struct Node { u8 pad0[4]; Node *next; Obj *obj; };
class Self { public: virtual void s0(); virtual void s1(); virtual void s2(Obj *); };

extern "C" void fn_8_9078(Self *self) {
    Obj *o;
    Node *n;
    Node *end;
    Self *volatile spC;
    Self *volatile sp8;
    sp8 = self;
    end = (Node *)((u8 *)self + 0x28);
    n = *(Node **)((u8 *)self + 0x2C);
    spC = self;
    while (n != end) {
        o = n->obj;
        o->c(-1);
        ((Self *)spC)->s2(o);
        n = n->next;
    }
    fn_8_9114((u8 *)self + 0x24);
}
