// Small helpers in the x64 code generator.
class Tuple { public: char pad[8]; int opcode; };

extern const long long Opcode_dope[];
extern const long long g_10009fdc[];
extern const char *g_1003ee88;
extern const char *g_103f9880;
extern void __fastcall assert(unsigned, const char *);

// Whether `value` already is a sign-extended 8-bit value.
// @ 0x10250fb0 exact
int __fastcall sign_extend(long value)
{
    return (char)value == value;
}

// Whether an instruction needs a REX.W bit.
// @ 0x10250920 open other: the opcode-range decision tree and the Opcode_dope/g_10009fdc flag tests have not been reconstructed byte-exactly
int __fastcall RequiresWbit(Tuple *t)
{
    unsigned opcode = t->opcode;
    if (opcode > 0x308) {
        if (opcode < 0x415)
            return 0;
        if (opcode <= 0x416)
            return 1;
        if (opcode - 0x46b > 3)
            return 0;
        return 1;
    }
    if (opcode >= 0x307 || opcode == 0x2fd || (opcode > 0x2fe && opcode <= 0x300) || opcode == 0x302)
        return 1;
    if (opcode <= 0x2fe)
        return 0;
    long long flags = g_10009fdc[opcode];
    if (flags & 0x20)
        return 0;
    if (flags & 0x40)
        return 1;
    return (flags & 8) == 0;
}

// Whether a three-byte VEX prefix is needed for this instruction.
// @ 0x102509d0 open other: the assert block's cold placement and the direct global-array access differ
int __fastcall ThreeByteVexNeeded(Tuple *t, unsigned char x)
{
    if (x >= 0x10)
        assert(0xb7, g_1003ee88);
    int opcode = t->opcode;
    long long dope = Opcode_dope[opcode];
    long long flags = g_10009fdc[opcode];
    if ((dope & 0x20000000) || (dope & 0x40000000) || (flags & 1) || (x & 0xfb))
        return 1;
    return RequiresWbit(t) != 0;
}

struct tagSYMBOL;
struct DATABUF { void __thiscall FixX8664Offset(unsigned long, tagSYMBOL *); };
struct FixupState {
    unsigned long offset;
    short type;
    unsigned short kind;
    DATABUF *buf;
};
extern __declspec(thread) FixupState tls_115d4;
extern __declspec(thread) unsigned long tls_58f8;
extern __declspec(thread) unsigned long tls_115d0;

// Set up the relocation fixup state for the current instruction.
// @ 0x10250a40 exact
void __fastcall sub_10250a40(unsigned long off, tagSYMBOL *sym, unsigned short x, unsigned short)
{
    tls_115d4.offset = off;
    tls_115d4.type = x;
    tls_115d4.kind = 4;
    tls_115d4.buf->FixX8664Offset(off, sym);
    tls_115d0 = tls_58f8;
    tls_58f8 = 0;
}

// Emit the VEX/EVEX prefix bytes for an AVX instruction into `out`.
// @ 0x10250aa0 open other: the prefix-bit packing decision tree has not been reconstructed byte-exactly
int __fastcall sub_10250aa0(Tuple *t, char *out, unsigned char *p, int len)
{
    (void)t; (void)out; (void)p; (void)len;
    return 0;
}

struct DATABUF_SELF;
extern __declspec(thread) long tls_115c4;
extern __declspec(thread) DATABUF *tls_115dc;
void __fastcall Fixup(DATABUF *, unsigned long, tagSYMBOL *, unsigned long);
void __fastcall value(unsigned long, unsigned long);

// Emit the relocation span between two symbols.
// @ 0x10250fc0 open other: the Fixup call sequence and the value() difference computation have not been reconstructed byte-exactly
void __fastcall sub_10250fc0(tagSYMBOL *a, tagSYMBOL *b, int x)
{
    (void)x;
    if (tls_115c4) {
        Fixup(tls_115dc, 0, a, 0xe);
        if (*(long *)((char *)a + 0xc) != *(long *)((char *)b + 0xc)) {
            Fixup(tls_115dc, 0, a, 0x10);
            Fixup(tls_115dc, 0, b, 0xf);
        }
    }
    if (*(long *)((char *)a + 0xc) == *(long *)((char *)b + 0xc)) {
        unsigned long diff = *(unsigned long *)((char *)a + 0x18) - *(unsigned long *)((char *)b + 0x18);
        value(diff, 0);
    }
}
