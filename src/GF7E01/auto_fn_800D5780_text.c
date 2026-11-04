extern void fn_800D8FBC(unsigned char*, int, unsigned int);

void fn_800D5780(unsigned char* a, int n, unsigned int b, int mask)
{
    int i;

    if (*(unsigned short*)(*(unsigned char**)(*(unsigned char**)(a + 0x38))) != 0x2A5) {
        return;
    }
    if (n < 4) {
        return;
    }
    for (i = 0; i < *(unsigned char*)(a + 0x1D6); i++) {
        if (mask & 1) {
            fn_800D8FBC(*(unsigned char**)(a + 0x1D8)
                        + *(unsigned short*)(a + 0x1D4) * i, n, b);
        }
        mask >>= 1;
    }
}
