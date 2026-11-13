extern unsigned char g;
extern int h;
void d1(void) { if (g) { } h = 1; }
void d2(void) { if (g == 0) { } h = 1; }
void d3(void) { (void)g; h = 1; }
void d4(void) { int v; v = g == 0; h = 1; (void)v; }
void d5(void) { if (g) { (void)0; } else { } h = 1; }
