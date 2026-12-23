// @ 0x1006b900 open 32% partial: only the outline is drafted (register scans over RegAttrib/ tls_113f4, the frame-size alignment against tls_11698, the module flag test and the four out-parameter stores). The original's inner register-bit logic, MdmIsOneOfFrameRegs branches and saved-register arithmetic are not reproduced yet, and the frame is 0x1c vs 0x1c... it starts with push ecx vs sub esp,0x1c.
struct tagFUNC;
extern const unsigned long RegAttrib[];
extern unsigned long BIT_masks[];
extern unsigned long g_100013b4[];
int __fastcall MdmIsOneOfFrameRegs(tagFUNC *, unsigned long);

struct tagREG {
    char field_0[9];
    unsigned char used;        // 0x09
    char field_a[0x22];
    unsigned long number;      // 0x2c
};
struct tagFUNC {
    char field_0[0x5c];
    unsigned char field_5c;    // 0x5c
    char field_5d[0xa4 - 0x5d];
    int field_a4;              // 0xa4
    char field_a8[4];
    unsigned long savedRegs;   // 0xac
    char field_b0[0xe4 - 0xb0];
    unsigned long field_e4;    // 0xe4
    unsigned char field_e8;    // 0xe8
    char field_e9[0x114c8 - 0xe9];
    volatile int field_114c8;  // 0x114c8
};
struct tagMOD {
    char field_0[0x394];
    unsigned long flags;       // 0x394
};
struct tagTLS {
    char field_0[0x850];
    tagMOD *module;            // 0x850
    char field_854[0x11698 - 0x854];
    unsigned long field_11698; // 0x11698
};
extern __declspec(thread) tagTLS tls_8;

unsigned long __fastcall MdmEstimateFrameInfo(tagFUNC *f, int a, unsigned long b,
                                              int *out1, int *out2, long *out3, long *out4)
{
    unsigned long saved = f->savedRegs;
    int reg = 0;
    int offset = 0;
    int extra = 0;
    int frame = 0;
    unsigned long total = 0;

    do {
        reg++;
        if ((RegAttrib[reg] & 3) == 1) {
            tagREG *r = (tagREG *)((char *)tls_8.field_0 + offset);
            if (r->used & 0x10) {
                unsigned long bit = 1ul << (r->number + (reg <= 16 ? 16 : 0));
                if (!(saved & bit) && MdmIsOneOfFrameRegs(f, reg))
                    extra += 8;
            }
        }
        offset += 0x64;
    } while (reg <= 16);

    frame = (int)f->field_e4 >> 0x13 & 1;
    if (!(f->field_e8 & 0x80)) {
        if (!(tls_8.module->flags & 0x4000000)) {
            unsigned long align = tls_8.field_11698;
            int size = (f->field_a4 - 1 + align) & ~(align - 1);
            if (!(f->field_e4 & 0x1000) && !(b & 0x100))
                frame = size;
        }
    }
    if (out1)
        *out1 = extra;
    if (out2)
        *out2 = 0;
    if (out3)
        *out3 = frame;
    if (out4)
        *out4 = (long)total;
    return total;
}

