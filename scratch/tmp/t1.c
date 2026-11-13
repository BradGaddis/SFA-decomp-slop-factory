typedef unsigned int u32;
void f(u32 *p, u32 n) {
    do { *p++ = 0; } while (--n);
}
void g(u32 *p, u32 n) {
    for (; n != 0; n--) { *p++ = 0; }
}
void h(u32 *p, u32 n) {
    while (n-- != 0) { *p++ = 0; }
}
