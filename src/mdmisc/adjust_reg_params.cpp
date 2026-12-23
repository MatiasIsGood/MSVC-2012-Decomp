// Storing register parameters where the frame wants them (mdmisc.obj).
class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};
extern TupleType g_103fa808;        // the type of an address

struct tagSYMBOL;

// A symbol or a register, as a leaf names it.
struct tagSYM {
    TupleType type;                 // 0x00
    tagSYMBOL *symbol;              // 0x04
    unsigned char kind;             // 0x08: 5 a parameter
    unsigned char field_9[3];
    tagSYM *base;                   // 0x0c
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned long opcode;           // 0x08
    unsigned char kind;             // 0x0c: 1 a register, 2 a symbol, 0x17 the entry
    unsigned char flags;            // 0x0d: bit 0: an instruction
    unsigned char field_e[2];
    TupleType type;                 // 0x10
    unsigned char field_14[4];
    Tuple *previous;                // 0x18
    unsigned char field_1c[8];
    tagSYM *sym;                    // 0x24
    tagSYM *reg;                    // 0x28
    Tuple *parameters;              // 0x2c: of the entry
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

    static Tuple *FindRegDefExtendedBB(Tuple *t, tagSYM *reg, Tuple **leaf);
    static Tuple *ReplaceSrcMemOpt(Tuple *t, Tuple *src, Tuple *by);
    static Tuple *ReplaceDst(Tuple *t, Tuple *dst, Tuple *by);
    static Tuple *MakePhysReg(unsigned long reg, TupleType type);
    static Tuple *MakeIndir(unsigned long opcode, TupleType type, tagSYM *sym, long offset, Tuple *base, Tuple *index,
                            unsigned int alias, unsigned char field);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void Unlink(Tuple *t);
    static void Remove(Tuple *t);
};

struct tagBLOCK {
    unsigned char field_0[0x1c];
    Tuple *first;                   // 0x1c
};

struct BlockList {
    tagBLOCK *head;
};

struct FrameInfo {
    unsigned char field_0[0x34];
    tagSYMBOL *field_34;            // 0x34
};

struct tagFUNC {
    unsigned char field_0[8];
    BlockList *blocks;              // 0x08
    unsigned char field_c[0x2c - 0xc];
    FrameInfo *frame;               // 0x2c
    unsigned char field_30[0xe4 - 0x30];
    unsigned long field_e4;         // 0xe4
};

unsigned long LoMoveOpcode(TupleType type);
void SymSetAddrTaken(tagSYM *sym);
unsigned int SSGetPASIndex(tagSYMBOL *symbol);

enum { REG_SP = 5 };

// The moves of the parameters stand in front of the 0x595 that ends the prolog. Those into a parameter's own place on
// the stack get an address from the stack pointer; the others go behind it.
// @ 0x1015d430 open 94% layout: with the padding, speed off and the profile counts entry=1000 bi@1.0=0:0:0 bi@73.0=0:0:0 fill forced the frame matches and both loops keep their test at the top; left: the first sym is read again there, and the search for the parameter stores found only when it ends
void MdmAdjustRegParams(tagFUNC *func)
{
    Tuple *last = 0;
    Tuple *entry = 0;
    Tuple *end;
    for (end = func->blocks->head->first; end->opcode != 0x595; end = end->next) {
        // Read once and tested from the register, as the original does.
        unsigned char kind = *(volatile unsigned char *)&end->kind;
        __assume(kind <= 0x1f);
        if (kind == 0x17)
            entry = end;
        if ((func->field_e4 & 0xa00000) && (end->flags & 1)) {
            Tuple *dst = end->dst;
            if (dst && (dst->kind == 1 || dst->kind == 2) && dst->sym->base->symbol &&
                dst->sym->symbol == func->frame->field_34)
                last = end;
        }
    }
    Tuple *previous;
    for (Tuple *t = end->previous; t; t = previous) {
        previous = t->previous;
        if (!(t->flags & 1) || t == last)
            continue;
        if (t->opcode == 0x577) {
            Tuple::Remove(t);
            break;
        }
        Tuple *dst = t->dst;
        if (dst && dst->kind == 2 && dst->sym->kind == 5) {
            // Look through the moves that brought the value into its register.
            Tuple *src = t->src;
            Tuple *from = t;
            Tuple *def;
            Tuple *found;               // first the leaf a move writes, then the parameter
            for (;;) {
                tagSYM *reg = from->src->reg;
                def = Tuple::FindRegDefExtendedBB(from, reg, &found);
                if (!def)
                    break;
                unsigned long opcode = def->opcode;
                if (opcode != LoMoveOpcode(reg->type) || def->dst != found)
                    break;
                Tuple::ReplaceSrcMemOpt(t, src, def->src);
                from = def;
            }
            tagSYM *sym = dst->sym->base;
            SymSetAddrTaken(sym);
            long offset = 8;
            for (found = entry->parameters; found; found = found->next) {
                if (found->sym->base == sym)
                    break;
                offset += 8;
            }
            Tuple *address = Tuple::MakeIndir(0x4fe, dst->type, 0, offset, Tuple::MakePhysReg(REG_SP, g_103fa808), 0,
                                              SSGetPASIndex(sym->symbol) ? SSGetPASIndex(sym->symbol) : 1, 0xff);
            Tuple::ReplaceDst(t, dst, address);
        } else {
            Tuple::Unlink(t);
            Tuple::InsertAfter(end, t);
        }
    }
}
