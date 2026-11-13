void v1(int *p, unsigned short n) { int m; if ((n & 7) != 0) { for (m = n & 7; m != 0; m--) { *p -= 1; p += 2; } } }
void v2(int *p, unsigned n) { int m; if ((n & 7u) != 0) { for (m = n & 7; m != 0; m--) { *p -= 1; p += 2; } } }
void v3(int *p, unsigned short n) { unsigned short m = n; if ((m & 7) != 0) { m = m & 7; do { *p -= 1; p += 2; } while (--m); } }
struct S { unsigned b:3; unsigned c:29; };
void v4(int *p, struct S *s) { int m; if ((s->b & 7) != 0) { for (m = s->b; m != 0; m--) { *p -= 1; p += 2; } } }
void v5(int *p, unsigned n) { int m; m = n & 7; if (m != 0) { do { *p -= 1; p += 2; } while (--m); } }
