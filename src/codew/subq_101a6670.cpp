// @ 0x101a6670 open 87% other: the WvmOpFlags/WvmOpClass operands are unnamed data (address vs number never matches), and c2 folds the opcode-flag test to `test byte [mem],1` where the original loads with movzx first
// WvmOptimizeOpcodes(tagFUNC *f) from codew.obj: replaces an opcode with its short form when its
// immediate operand fits in a signed byte. Follows the 2005 reference
// (MSVC-2005-Decomp/c2/codew.c:348) with this build's field offsets.
struct tagSYM {
    char field_0[0xc];
    tagSYM *base;                   // 0x0c
    char field_10[0x18];
    int offset;                     // 0x28
};

struct tagTuple;
struct tagInstr {
    tagTuple *src;                  // 0x00
    tagTuple *dst;                  // 0x04
};

struct tagTuple {
    tagTuple *next;                 // 0x00
    char field_4[4];
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char iflags;           // 0x0d
    char field_e[0x16];
    tagSYM *sym;                    // 0x24
    int value;                      // 0x28
    char field_2c[4];
    tagInstr instr;                 // 0x30
};

struct tagBLOCK {
    char field_0[0x1c];
    tagTuple *first;                // 0x1c
};
struct tagFG {
    tagBLOCK *first;                // 0x00
};
struct tagFUNC {
    char field_0[8];
    tagFG *fg;                      // 0x08
};

struct tagSHOPPAIR { int opcode; int value; };
struct tagSHOPMAP { int opcode; int shortOpcode; tagSHOPPAIR *pairs; };
extern const tagSHOPMAP WvmShortOpcodeMap[];
// WvmOpFlags and WvmOpClass have no public name, so their addresses are written as numbers.
extern "C" const unsigned short g_1003ac28[];
__declspec(noreturn) void assert(const unsigned short *, int);
extern "C" unsigned long MapOpcode(unsigned long);

void __fastcall WvmOptimizeOpcodes(tagFUNC *f)
{
    for (tagTuple *t = f->fg->first->first; t != 0; t = t->next) {
        if (!(t->iflags & 1) || t->kind == 0x11)
            continue;
        int op = t->opcode;
        if ((((unsigned char *)0x10004e1d)[op] & 1) == 0)
            continue;
        tagTuple *src = t->instr.src;
        int value = -2;
        switch (((int *)0x10003e7c)[op]) {
        case 3:
            value = (short)src->value;
            break;
        case 4:
            if (src->kind != 7)
                value = src->sym->offset - src->sym->base->offset;
            else
                value = src->value;
            break;
        case 7:
            value = src->sym->offset;
            break;
        case 9:
            if (src->sym->offset > 0xffff)
                assert(g_1003ac28, 0x43b);
            value = src->sym->offset;
            break;
        }
        if ((value & 0xffffff80) == 0 || (value & 0xffffff80) == 0xffffff80) {
            const tagSHOPMAP *m = WvmShortOpcodeMap;
            while (m->opcode != 0x5bb && m->opcode != op)
                m++;
            t->opcode = MapOpcode(m->shortOpcode);
            tagSHOPPAIR *p = m->pairs;
            if (p != 0) {
                while (p->opcode != 0x5bb) {
                    if (p->value == value) {
                        t->opcode = MapOpcode(p->opcode);
                        break;
                    }
                    p++;
                }
            }
        }
    }
}

