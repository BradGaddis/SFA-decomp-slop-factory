extern unsigned char g;
struct S { char pad[0x100]; short a; short b; };
void e1(struct S *s) { if (g) { s->a = 1; } s->b = 1; s->a = 1; }
void e2(struct S *s) { int v; v = g; if (v) { s->a = 1; } s->a = 1; }
void e3(struct S *s) { if (g) s->a = 1; s->a = 1; s->b = 1; }
void e4(struct S *s) { if (g) { s->a = 1; s->b = 1; } s->a = 1; s->b = 1; }
