void z1(char *p, int n) { int k = n >> 3; if (k != 0) { do { *p++ = 0; } while (--k); } n &= 7; if (n != 0) { do { *p++ = 0; } while (--n); } }
void z2(char *p, unsigned n) { unsigned k = n >> 3; if (k != 0) { do { *p++ = 0; } while (--k); } n &= 7; if (n != 0) { do { *p++ = 0; } while (--n); } }
void z3(int *p, unsigned n) { unsigned k = n >> 3; if (k != 0) { do { *p -= 1; p += 2; } while (--k); } n &= 7; if (n != 0) { do { *p -= 1; p += 2; } while (--n); } }
void z4(int *p, unsigned n) { unsigned k = n; unsigned m; k >>= 3; if (k != 0) { do { *p -= 1; p += 2; } while (--k); } m = n & 7; if (m != 0) { do { *p -= 1; p += 2; } while (--m); } }
