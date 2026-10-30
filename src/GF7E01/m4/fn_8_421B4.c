extern void fn_8_AB18(void* t, unsigned int n);

void fn_8_421B4(void* obj) {
    unsigned int* p = obj;

    if (p[1] != 0) {
        fn_8_AB18(p, p[1]);
        p[0] = 0;
        p[1] = 0;
        *(unsigned int*)((char*)p + 0xc) = (unsigned int)((char*)p + 4);
    }
}
