void u1(int *p, unsigned short n) { unsigned short m = n & 7; while (m != 0) { *p -= 1; p += 2; m -= 1; } }
void u2(int *p, unsigned short n) { unsigned short m; m = n & 7; if (m != 0) { do { *p -= 1; p += 2; } while (--m); } }
void u3(int *p, unsigned short n) { unsigned m = n & 7; while (m != 0) { *p -= 1; p += 2; m -= 1; } }
void u4(int *p, unsigned n) { unsigned m = (unsigned short)n & 7u; while (m != 0) { *p -= 1; p += 2; m -= 1; } }
void u5(int *p, unsigned n) { int m = n & 7; while (m != 0) { *p -= 1; p += 2; m -= 1; } }
void u6(int *p, unsigned short n) { unsigned short m = n & 7; for (; m != 0; m--) { *p -= 1; p += 2; } }
