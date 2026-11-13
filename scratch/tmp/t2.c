typedef struct { float f; unsigned v; } E;
float p1(E *lo, int n) { return (lo + (n/2))[1].f; }
float p2(E *lo, int n) { E *m = lo + (n/2); return m[1].f; }
float p3(E *lo, int n) { return *(float *)((char *)lo + (n/2)*8 + 8); }
float p4(E *lo, int n) { E *m = &lo[n/2]; return m[1].f; }
float p5(E *lo, int n) { return lo[n/2].v ? lo[n/2+1].f : 0.0f; }
