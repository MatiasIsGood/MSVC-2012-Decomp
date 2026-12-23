// coff_fix2faroffsets48: fixes the two adjacent 48-bit far offsets (SECREL a, SECREL b,
// SECTION a, SECTION b) of a symbol pair, through the metadata fixups when the thread
// state has them, else directly on the COFF buffer.
struct tagMOD;
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[8];
    tagMOD *mod;                // 0x08
    tagSYMBOL *segment;         // 0x0c
    char field_10[8];
    long offset;                // 0x18
    int field_1c;
    unsigned flags;             // 0x20
    long index;                 // 0x24
    char field_28[0xc];
    unsigned char storage;      // 0x34
    unsigned char field_35;
    unsigned char field_36;
    char field_37[8];
    unsigned char field_3f;
    char field_40[0xb];
    unsigned char field_4b;
    signed char field_4c;
    char field_4d[7];
    struct tagSYMEXTRA *extra;  // 0x54
    char field_58[0x46];
    long Field51() const { return *(const long *)((const char *)this + 0x51); }
    int field_9e;
    unsigned long field_a2;
};
#pragma pack(pop)
struct tagSYMEXTRA {
    int field_0[3];
    long field_c;
    unsigned long field_10;
};
#pragma pack(push, 2)
struct _IMAGE_RELOCATION {
    unsigned long address;
    long index;
    unsigned short type;
};
#pragma pack(pop)
struct tagCOFF_RELOC {
    int count, capacity;
    tagCOFF_RELOC *next;
    _IMAGE_RELOCATION records[1];
};
struct DATABUF {
    DATABUF *next;
    unsigned long start;
    char field_8[8];
    tagCOFF_RELOC *relocs;
    void Fixup(unsigned long, tagSYMBOL *, unsigned short);
};

// The thread block at offset 8 (the compiler's global state).
struct tagTLS8 {
    char field_0[0x6e4];
    int field_6e4;
};
extern __declspec(thread) char tls_0[];

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
class SymbolEmission {
public:
    static AccessControlled<bool, ValidateNoWorkerWrite> DeferSymbolEmission;
};

void __fastcall coff_fixup(unsigned long, tagSYMBOL *, unsigned short);
long __fastcall coff_sectid(tagSYMBOL *);

// @ 0x101b63a0 open 90% regalloc: off lands in edi and tls_index in esi, the original has the opposite (c2force prio _off\ first fixes it, then only one instruction order differs)
void __fastcall coff_fix2faroffsets48(unsigned long off, tagSYMBOL *a, tagSYMBOL *b, DATABUF *buf)
{
    if (a->segment) {
        tagTLS8 *tls = (tagTLS8 *)(tls_0 + 8);
        if (tls && tls->field_6e4 && !SymbolEmission::DeferSymbolEmission.value)
            coff_sectid(a->segment);
    }
    if (b->segment) {
        tagTLS8 *tls = (tagTLS8 *)(tls_0 + 8);
        if (tls && tls->field_6e4 && !SymbolEmission::DeferSymbolEmission.value)
            coff_sectid(b->segment);
    }
    tagTLS8 *tls = (tagTLS8 *)(tls_0 + 8);
    if (tls && tls->field_6e4)
        buf->Fixup(off, a, 0xb);
    else
        coff_fixup(off, a, 0xb);
    if (tls && tls->field_6e4)
        buf->Fixup(off + 4, b, 0xb);
    else
        coff_fixup(off + 4, b, 0xb);
    if (tls && tls->field_6e4)
        buf->Fixup(off + 8, a, 0xa);
    else
        coff_fixup(off + 8, a, 0xa);
    if (tls && tls->field_6e4)
        buf->Fixup(off + 0xa, b, 0xa);
    else
        coff_fixup(off + 0xa, b, 0xa);
}
