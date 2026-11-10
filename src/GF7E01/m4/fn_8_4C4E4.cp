#include "types.h"

struct Node {
    Node *prev;  // 0x0  left
    Node *next;  // 0x4  right
    union {
        Node *up;    // 0x8  parent, low bit = colour
        struct {
            u32 parent : 31;
            u32 colour : 1;
        } bits;
    };
};

extern "C" void fn_8_4DF2C(Node *, Node **);
extern "C" void fn_8_4DFAC(Node *, Node **);

static inline Node *par(Node *n) { return (Node *) ((u32) n->up & ~1u); }

static inline Node *succ(Node *n) {
    if (n->next != 0) {
        n = n->next;
        while (n->prev != 0) {
            n = n->prev;
        }
    }
    else {
        while (n != par(n)->prev) {
            n = par(n);
        }
        n = par(n);
    }
    return n;
}

extern "C" void fn_8_4C4E4(Node *arg0, Node *arg1) {
    Node *y = arg0;
    Node *x;
    Node *x_parent;
    Node *w;
    Node *w_l;
    Node *w_r;
    bool left_child;
    bool black;

    if (y->prev != 0 && y->next != 0) {
        if (y->next != 0) {
            y = y->next;
            while (y->prev != 0) {
                y = y->prev;
            }
        }
        else {
            while (y != par(y)->prev) {
                y = par(y);
            }
            y = par(y);
        }
    }
    x = (y->prev != NULL) ? y->prev : y->next;

    x_parent = par(y);
    if (x != NULL) {
        x->up = (Node *) ((u32) x_parent | ((u32) x->up & 1u));
    }
    if (y == par(y)->prev) {
        par(y)->prev = x;
        left_child = true;
    }
    else {
        par(y)->next = x;
        left_child = false;
    }
    black = !((u32) y->up & 1u);
    if (y != arg0) {
        volatile Node *yv = y;
        yv->bits.parent = arg0->bits.parent;
        if (arg0 == par(y)->prev) {
            par(y)->prev = y;
        }
        else {
            par(y)->next = y;
        }
        y->prev = arg0->prev;
        if (y->prev != NULL) {
            y->prev->up = (Node *) ((u32) y | ((u32) y->prev->up & 1u));
        }
        else {
            x_parent = y;
        }
        y->next = arg0->next;
        if (y->next != NULL) {
            y->next->up = (Node *) ((u32) y | ((u32) y->next->up & 1u));
        }
        else {
            x_parent = y;
        }
        if ((u32) arg0->up & 1u) {
            y->up = (Node *) ((u32) y->up | 1u);
        }
        else {
            y->up = (Node *) ((u32) y->up & ~1u);
        }
        if (arg1 == arg0) {
            arg1 = y;
        }
    }
    else {
        if (x == NULL && arg0 == arg1) {
            black = false;
        }
    }

    if (black) {
    while (x != arg1 && (x == NULL || !((u32) x->up & 1u))) {
        if (left_child) {
            w = x_parent->next;
            if (((u32) w->up & 1u) == 1u) {
                w->up = (Node *) ((u32) w->up & ~1u);
                x_parent->up = (Node *) ((u32) x_parent->up | 1u);
                fn_8_4DF2C(x_parent, &arg1);
                w = x_parent->next;
            }
            w_l = w->prev;
            if ((w_l == NULL || !((u32) w_l->up & 1u))
                && (w->next == NULL || !((u32) w->next->up & 1u))) {
                w->up = (Node *) ((u32) w->up | 1u);
                x = x_parent;
                x_parent = par(x_parent);
                left_child = (x == x_parent->prev);
            }
            else {
                if (w->next == NULL || !((u32) w->next->up & 1u)) {
                    w_l->up = (Node *) ((u32) w_l->up & ~1u);
                    w->up = (Node *) ((u32) w->up | 1u);
                    fn_8_4DFAC(w, &arg1);
                    w = x_parent->next;
                }
                if ((u32) x_parent->up & 1u) {
                    w->up = (Node *) ((u32) w->up | 1u);
                }
                else {
                    w->up = (Node *) ((u32) w->up & ~1u);
                }
                x_parent->up = (Node *) ((u32) x_parent->up & ~1u);
                w_r = w->next;
                w_r->up = (Node *) ((u32) w_r->up & ~1u);
                fn_8_4DF2C(x_parent, &arg1);
                x = arg1;
            }
        }
        else {
            w = x_parent->prev;
            if (((u32) w->up & 1u) == 1u) {
                w->up = (Node *) ((u32) w->up & ~1u);
                x_parent->up = (Node *) ((u32) x_parent->up | 1u);
                fn_8_4DFAC(x_parent, &arg1);
                w = x_parent->prev;
            }
            if ((w->prev == NULL || !((u32) w->prev->up & 1u))
                && (w->next == NULL || !((u32) w->next->up & 1u))) {
                w->up = (Node *) ((u32) w->up | 1u);
                x = x_parent;
                x_parent = par(x_parent);
                left_child = (x == x_parent->prev);
            }
            else {
                if (w->prev == NULL || !((u32) w->prev->up & 1u)) {
                    w->next->up = (Node *) ((u32) w->next->up & ~1u);
                    w->up = (Node *) ((u32) w->up | 1u);
                    fn_8_4DF2C(w, &arg1);
                    w = x_parent->prev;
                }
                if ((u32) x_parent->up & 1u) {
                    w->up = (Node *) ((u32) w->up | 1u);
                }
                else {
                    w->up = (Node *) ((u32) w->up & ~1u);
                }
                x_parent->up = (Node *) ((u32) x_parent->up & ~1u);
                w->prev->up = (Node *) ((u32) w->prev->up & ~1u);
                fn_8_4DFAC(x_parent, &arg1);
                x = arg1;
            }
        }
    }
    if (x != NULL) {
        x->up = (Node *) ((u32) x->up & ~1u);
    }
    }
}
