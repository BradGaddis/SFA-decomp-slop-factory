struct S { unsigned short n; };
extern struct S g;
void y1(int *p) { unsigned short m; m = g.n & 7; if (m) { do { *p -= 1; p += 2; } while (--m); } }
void y2(int *p) { unsigned m; m = g.n & 7; if (m) { do { *p -= 1; p += 2; } while (--m); } }
void y3(int *p) { int m; if ((g.n & 7) != 0) { m = g.n & 7; do { *p -= 1; p += 2; } while (--m); } }
void y4(int *p) { unsigned short m = g.n; m &= 7; if (m) { do { *p -= 1; p += 2; } while (--m); } }
void y5(int *p) { unsigned m = g.n % 8; if (m) { do { *p -= 1; p += 2; } while (--m); } }
