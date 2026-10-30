extern unsigned char lbl_8_data_B5C[];
extern unsigned char lbl_8_data_B30[];
extern void fn_801778A0(void* p);

void* fn_8_686C(unsigned char* p, short n) {
    if (p != 0) {
        *(unsigned int*)(p + 0x4) = (unsigned int)lbl_8_data_B5C;
        if (p != 0) {
            *(unsigned int*)(p + 0x4) = (unsigned int)lbl_8_data_B30;
        }
        if (n > 0) {
            fn_801778A0(p);
        }
    }
    return p;
}
