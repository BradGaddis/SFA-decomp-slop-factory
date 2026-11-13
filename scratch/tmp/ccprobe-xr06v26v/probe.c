void t1(int *p, unsigned n) { unsigned m = n & 7; while (m != 0) { *p -= 1; p += 2; m -= 1; } }
void t2(int *p, unsigned n) { unsigned m = n & 7; for (; m != 0; m--) { *p -= 1; p += 2; } }
void t3(int *p, unsigned n) { unsigned short m = n & 7; while (m != 0) { *p -= 1; p += 2; m -= 1; } }
void t4(int *p, unsigned n) { unsigned m; m = (unsigned short)(n & 7); while (m != 0) { *p -= 1; p += 2; m -= 1; } }
void t5(int *p, unsigned n) { unsigned m = n & 7; unsigned k; for (k = 0; k < m; k++) { *p -= 1; p += 2; } }
void t6(int *p, unsigned n) { unsigned m = n % 8; while (m != 0) { *p -= 1; p += 2; m -= 1; } }
