typedef unsigned long u32;

typedef struct { void *rom; void *addr; u32 size; } __rom_copy_info;
typedef struct { void *addr; u32 size; } __bss_init_info;

extern __rom_copy_info _rom_copy_info[];
extern __bss_init_info _bss_init_info[];
extern void *memcpy(void *, const void *, u32);
extern void __flush_cache(void *, u32);
extern void *memset(void *, int, u32);

__declspec(section ".init") static inline void __copy_rom_section(void* dst, const void* src, unsigned long size) {
    if (size && (dst != src)) {
        memcpy(dst, src, size);
        __flush_cache(dst, size);
    }
}

__declspec(section ".init") static inline void __init_bss_section(void* dst, unsigned long size) {
    if (size) {
        memset(dst, 0, size);
    }
}

#pragma scheduling off
__declspec(section ".init") void __init_data_80003340(void) {
    __rom_copy_info* dci;
    __bss_init_info* bii;

    dci = _rom_copy_info;
    while (1) {
        if (dci->size == 0)
            break;
        __copy_rom_section(dci->addr, dci->rom, dci->size);
        dci++;
    }

    bii = _bss_init_info;
    while (1) {
        if (bii->size == 0)
            break;
        __init_bss_section(bii->addr, bii->size);
        bii++;
    }
}
