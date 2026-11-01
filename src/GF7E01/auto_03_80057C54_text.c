typedef struct L_ { char pad[152]; float v; } L;
typedef struct M_ { char pad[16]; L *l; } M;
typedef struct S_ { char pad[16]; M *m; char pad2[32]; int n; char pad3[68]; float f; } S;

extern float lbl_80385B00;

void fn_80057C54(S *s) {
    if (s->n != 1) {
        if (s->n >= 1) {
            return;
        }
        if (s->n < 0) {
            return;
        }
        s->f = 0.04f * lbl_80385B00 + s->f;
        if (s->f >= 1.0f) {
            s->f = 1.0f;
            s->n = s->n + 1;
        }
    } else {
        s->f = s->m->l->v;
    }
}
