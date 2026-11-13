extern unsigned char g;
struct S { char pad[0x100]; short a; short b; };
void e5(struct S *s) { if (g) { s->a = 1; } else { s->a = 1; } s->b = 2; }
void e6(struct S *s) { s->a = g ? 1 : 1; s->b = 2; }
void e7(struct S *s) { if (g) { goto d; } { s->a = 1; } d: s->b = 2; }
void e8(struct S *s) { unsigned v; v = g; if (v) { s->a = 1; } else { } s->b = 2; }
void e9(struct S *s) { if (g) { s->a = 1; s->b = 2; } s->a = 1; s->b = 2; }
