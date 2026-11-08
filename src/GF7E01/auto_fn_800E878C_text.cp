
extern "C" {
extern void fn_800D4BA4(void*);

void fn_800E878C(unsigned char* p)
{
    unsigned char flag = 0;

    if (*(unsigned char**)(p + 0x1AC) != 0
        && *(unsigned int*)*(unsigned char**)(p + 0x1AC)
               == *(unsigned int*)(p + 0x1B0)) {
        flag = 1;
    }
    if (flag != 0) {
        volatile unsigned char* base = p + 0x6C;
        volatile float* d = *(float**)(p + 0x3EC);
        volatile unsigned char* q = *(unsigned char**)(p + 0x6C);
        float v = *d;

        if (*(float*)(base + q[8] + 4) < v) {
            *(float*)(base + q[0xA] + 4) = v;
        }
    }
    fn_800D4BA4(p);
}
}
