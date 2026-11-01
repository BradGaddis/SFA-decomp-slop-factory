typedef struct S_ { struct S_ *a; struct S_ *b; char pad[228]; float f; } S;

int fn_8003A23C(S *t) {
    S *n;
    n = t->a;
    if (n && n->a == t->b) {
        n->f = n->f;
    } else {
        n = 0;
    }
    if (!n) return 0;
    n->f = 0.0f;
    if (t->a = 0) t->b = 0;
    return -1;
}
