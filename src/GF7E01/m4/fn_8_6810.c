extern unsigned char lbl_8_data_BA0[];
extern unsigned char lbl_8_data_B88[];
extern void fn_801778A0(void* p);

void* fn_8_6810(unsigned char* p, short n) {
    if (p != 0) {
        *(unsigned int*)(p + 0x4) = (unsigned int)lbl_8_data_BA0;
        if (p != 0) {
            *(unsigned int*)(p + 0x4) = (unsigned int)lbl_8_data_B88;
        }
        if (n > 0) {
            fn_801778A0(p);
        }
    }
    return p;
}
