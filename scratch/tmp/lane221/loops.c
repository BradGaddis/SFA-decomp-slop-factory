void f1(int *p, int n) { int i; for (i = 0; i < n; i++) p[i] = 0; }
void f2(int *p, int n) { int i; for (i = 0; i != n; i++) p[i] = 0; }
void f3(int *p, int n) { do { *p++ = 0; } while (--n); }
void f4(int *p, int n) { while (n--) *p++ = 0; }
void f5(int *p, int n) { int i; for (i = n; i != 0; i--) *p++ = 0; }
void f6(int *p, int n) { int i; for (i = 0; i < n; i++) { if (p[i] == 1) break; } }
