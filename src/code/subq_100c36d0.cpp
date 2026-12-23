// The x86 instruction encoder's immediate/displacement emitter (code.obj).
// Follows the 2005 source (MSVC-2005-Decomp/c2/code.c: immed) with the 2012
// opcode numbers (2005 opcode + 0x282) and the 2012 thread-state fields.

struct tagSYM;
struct tagFUNC;
struct tagMOD;

#pragma pack(push, 1)
struct tagSYM {
    char field_0[0x18];
    long offset;                 // 0x18
    char field_1c[4];
    unsigned long flags;         // 0x20
    char field_24[0x10];
    unsigned char kind;          // 0x34
    char field_35[0xa];
    unsigned char field_3f;      // 0x3f
    char field_40[0x10];
    int field_50;                // 0x50
    char field_54[8];
    unsigned field_5c;           // 0x5c
};
#pragma pack(pop)

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    unsigned char field_e;                          // 0x0e
    unsigned char condition;                        // 0x0f
    unsigned type;                                  // 0x10
    int field_14;                                   // 0x14
    union { Tuple *prev; Tuple *ud_link; };          // 0x18
    union { void *block; unsigned operandFlags; };   // 0x1c
    unsigned short line;                            // 0x20
    unsigned short field_22;                        // 0x22
    union { int field_24; tagSYM *sym; };            // 0x24
    union { int field_28; tagSYM *reg; };            // 0x28
    union { int field_2c; tagSYM *indirectSym; Tuple *parameters; }; // 0x2c
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    int field_38;                                   // 0x38
    union { int field_3c; Tuple *inlineList; };      // 0x3c
    int field_40;                                   // 0x40
    int field_44;                                   // 0x44
};

struct tagMODBody { char field_0[0x850]; };
struct ThreadState {
    char field_0[0x850];
    tagMOD *mod;                 // 0x850
    char field_854[0xdccc - 0x854];
    tagFUNC *func;               // 0xdccc
    char field_dcd0[0xdd24 - 0xdcd0];
    void *field_dd24;            // 0xdd24
    char field_dd28[0x113f4 - 0xdd28];
    void *field_113f4;           // 0x113f4
    char field_113f8[0x115bc - 0x113f8];
    char *Cp;                    // 0x115bc
    char *Ihead;                 // 0x115c0
    int Fixups;                  // 0x115c4
    int Pc;                      // 0x115c8
};
extern __declspec(thread) ThreadState tls_0;
extern int Entry;

void __fastcall code_fixrelative(unsigned long, tagSYM *);
void __fastcall code_fixoffset(unsigned long, tagSYM *, unsigned short, unsigned short);
void __fastcall code_fixaddr32nb(unsigned long, tagSYM *, unsigned short, unsigned short);
__declspec(noreturn) void fatal(int, ...);

void value(__int64 number, int size)
{
    switch (size) {
    case 0: return;
    case 1: *tls_0.Cp = (char)number; break;
    case 2: *(short *)tls_0.Cp = (short)number; break;
    case 4: *(long *)tls_0.Cp = (long)number; break;
    default: *(__int64 *)tls_0.Cp = number; break;
    }
    tls_0.Cp += size;
}

// @ 0x100c36d0 open 46% other: ported from the 2005 immed (code.c) with the 2012 opcode numbers (+0x282) and thread-state fields; the 2012-specific case bodies, the second opcode switch and the fixup dispatch are only partly recovered. The original frame is 8-aligned (and esp,-8) which changes every local access; force frame align on.
int __fastcall immed(unsigned char flag, Tuple *t, Tuple *u, int size, int sext, int unused, char d)
{
    int code = u->opcode;
    int delta = (int)(tls_0.Cp - tls_0.Ihead);
    int rv = 0;
    __int64 val = 0;
    tagSYM *sym = 0;

    switch (code) {
    case 0x508:                                  // 0x286: relative branch
        sym = 0;
        val = (u->field_28 - delta) - size;
        break;
    case 0x4f7:                                  // 0x275: integer constant
        val = u->field_38;
        break;
    case 0x505:                                  // 0x283
    case 0x506: {                                // 0x284
        sym = (tagSYM *)u->field_24;
        if (code == 0x505 || sym->kind == 4) {
            val = 0;
            break;
        }
        val = ((sym->offset - tls_0.Pc) - delta) - size;
        sym = 0;
        break;
    }
    case 0x507:                                  // 0x285
        sym = (tagSYM *)u->field_24;
        if (sym->kind == 4)
            val = u->field_28;
        else {
            val = (((sym->offset + u->field_28) - tls_0.Pc) - delta) - size;
            sym = 0;
        }
        break;
    case 0x500:                                  // 0x27e
        value(u->field_24 - u->field_14 + u->field_28, size);
        return 0;
    case 0x4fc:                                  // 0x27a
        value(u->field_28 - u->field_14, size);
        return 0;
    case 0x4fd: {                                // 0x27b
        int *ent = *(int **)((char *)u->field_24 + 8);
        val = u->field_28 - ent[9];
        sym = (tagSYM *)*ent;
        break;
    }
    case 0x502:                                  // 0x280
        if (size != 4) {
            fatal(1, L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\x86\\code.c", 0x721);
        }
        if (u->field_24 == 0)
            val = tls_0.Pc - Entry;
        else
            size = 4;
        /* fallthrough */
    default:
        val += u->field_28;
        if (u->field_24 == 0)
            sym = 0;
        else {
            int *ent = *(int **)((char *)u->field_24 + 8);
            sym = (tagSYM *)*ent;
            val += u->field_28 - ent[9];
            unsigned kind3 = (sym->field_3f >> 1) & 7;
            if (sym->kind == 1 && kind3 != 0 && (kind3 == 1 || kind3 == 3))
                val += sym->offset;
        }
        break;
    }

    if (tls_0.Fixups != 0) {
        unsigned kind3 = sym ? ((sym->field_3f >> 1) & 7) : 0;
        if (sym == 0 || (sym->kind == 1 && (kind3 == 1 || kind3 == 3)) || size < 2) {
            if (code == 0x502 && u->field_24 == 0)
                code_fixoffset(0, 0, 0, 0);
            else if (sym != 0 && (sym->flags & 0x1000) && size == 1)
                code_fixoffset(0, 0, 0, 0);
        } else if (size == 6) {
            code_fixaddr32nb(0, 0, 0, 0);
            code_fixoffset(0, 0, 0, 0);
        } else if (code == 0x503)
            code_fixaddr32nb(0, 0, 0, 0);
        else if (code == 0x506 || code == 0x507)
            code_fixrelative(0, 0);
        else
            code_fixoffset(0, 0, 0, 0);
    }

    if (sext != 0 && size > 1 && code == 0x4f7 && (char)val == val) {
        size = 1;
        rv = 2;
    }
    if (tls_0.Fixups == 0 || sext != -1 || size != 1) {
        if (size == 6) {
            *tls_0.Cp = 0;
            *(int *)(tls_0.Cp + 1) = val;
            tls_0.Cp += 3;
            return rv;
        }
        value(val, size);
        return rv;
    }
    if (val < -0x80) {
        if (val < 0x80)
            fatal(0x25b, -0x80 - val);
    } else if (val < 0x80) {
        value(val, size);
        return rv;
    }
    fatal(0x25b, val - 0x7f);
    return rv;
}
