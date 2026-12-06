import struct, sys
path = sys.argv[1]
data = bytearray(open(path,'rb').read())
assert data[:4] == b'\x7fELF' and data[4]==1 and data[5]==2
e_shoff = struct.unpack('>I', data[32:36])[0]
e_shentsize = struct.unpack('>H', data[46:48])[0]
e_shnum = struct.unpack('>H', data[48:50])[0]
e_shstrndx = struct.unpack('>H', data[50:52])[0]
shdrs = []
for i in range(e_shnum):
    off = e_shoff + i*e_shentsize
    shdrs.append(list(struct.unpack('>IIIIIIIIII', data[off:off+40])))
strsec = shdrs[e_shstrndx]
shstr = data[strsec[4]:strsec[4]+strsec[5]]
names = [shstr[s[0]:].split(b'\x00',1)[0].decode() for s in shdrs]
sym_idx = names.index('.symtab'); str_idx = names.index('.strtab')
sym = shdrs[sym_idx]; stro = shdrs[str_idx]
sym_off, sym_size, sym_entsz = sym[4], sym[5], sym[9]
strtab = data[stro[4]:stro[4]+stro[5]]
def get_name(o): return strtab[o:].split(b'\x00',1)[0].decode()
changed=False
nlocal=1  # symbol 0 (the null symbol) is always local
for i in range(sym_size // sym_entsz):
    off = sym_off + i*sym_entsz
    st_name, st_value, st_size, st_info, st_other, st_shndx = struct.unpack('>IIIBBH', data[off:off+16])
    nm = get_name(st_name); bind = st_info>>4; typ = st_info&0xf
    if nm == 'fn_800C93A0' and typ == 2 and st_value != 0:
        st_value = 0; changed=True
    if nm in ('@etb_80007910','@eti_8000C118') and (bind != 0 or st_other != 2):
        st_info = (0<<4)|typ; st_other = 2; changed=True
    if changed:
        struct.pack_into('>IIIBBH', data, off, st_name, st_value, st_size, st_info, st_other, st_shndx)
    # ELF32 .symtab sh_info is one past the last LOCAL symbol index; the local symbols must
    # form a prefix. Making @etb_/@eti_ local without recomputing this left sh_info=6 while
    # the last local was index 9, so every ELF reader (and data_extern's selftest) saw a
    # malformed object.
    if (st_info>>4) == 0:
        nlocal = i + 1
if changed:
    sym[7] = nlocal
    shoff = e_shoff + sym_idx*e_shentsize
    struct.pack_into('>IIIIIIIIII', data, shoff, *sym)
open(path,'wb').write(bytes(data))
sys.exit(0)
