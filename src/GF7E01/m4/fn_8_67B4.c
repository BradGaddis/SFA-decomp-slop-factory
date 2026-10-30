extern unsigned char lbl_8_data_BDC[];
extern unsigned char lbl_8_data_BB8[];
extern void fn_801778A0(void* p);

void* fn_8_67B4(unsigned char* p, short n) {
    if (p != 0) {
        *(unsigned int*)(p + 0x4) = (unsigned int)lbl_8_data_BDC;
        if (p != 0) {
            *(unsigned int*)(p + 0x4) = (unsigned int)lbl_8_data_BB8;
        }
        if (n > 0) {
            fn_801778A0(p);
        }
    }
    return p;
}
