void x1(int *p, unsigned n) { unsigned short m; m = n & 7; if (m != 0) { unsigned i; for (i = m; i != 0; i--) { *p -= 1; p += 2; } } }
void x2(int *p, unsigned n) { unsigned short m; m = n & 7; while (m != 0) { unsigned i; for (i = m; i != 0; i--) { *p -= 1; p += 2; } m = 0; } }
void x3(int *p, unsigned n) { unsigned short m = n & 7; unsigned short i; for (i = m; i != 0; i--) { *p -= 1; p += 2; } }
void x4(int *p, unsigned n) { unsigned short m = n; m &= 7; if (m != 0) { unsigned i; for (i = m; i != 0; i--) { *p -= 1; p += 2; } } }
