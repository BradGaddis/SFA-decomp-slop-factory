extern void fn_8_A390(void* t, unsigned int n);

void fn_8_42074(void* obj) {
    unsigned int* p = obj;

    if (p[1] != 0) {
        fn_8_A390(p, p[1]);
        p[0] = 0;
        p[1] = 0;
        *(unsigned int*)((char*)p + 0x8) = (unsigned int)((char*)p + 4);
    }
}
