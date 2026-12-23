// Takes the scope markers out of a function. A local whose storage other locals share is marked as changed where its
// scope begins (interf.obj).
#include "accessors.h"

struct tagBV;
class Tuple;

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagSYMBOL {
    unsigned char field_0[0x28];
    unsigned long key;              // 0x28
};

struct tagSYM {
    TupleType type;                 // 0x00
    unsigned char field_4[4];
    unsigned char kind;             // 0x08
};

struct ScopeLocal {
    ScopeLocal *next;               // 0x00
    tagSYMBOL *symbol;              // 0x04
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned long opcode;           // 0x08: 0x598 a scope begins, 0x599 it ends
    unsigned char kind;             // 0x0c: 0x11 a conditional branch, 0x16 a marker
    unsigned char flags;            // 0x0d: 1 an instruction
    unsigned char field_e[2];
    TupleType type;                 // 0x10
    unsigned char field_14[4];
    Tuple *prev;                    // 0x18
    unsigned char field_1c[4];
    unsigned short line;            // 0x20
    unsigned char field_22[6];
    ScopeLocal *locals;             // 0x28: a marker's
    unsigned char field_2c[0x3c - 0x2c];
    unsigned char exceptFlags;      // 0x3c

    static Tuple *MakeExcept(unsigned long opcode, TupleType type);
    static Tuple *MakeSym(unsigned long opcode, TupleType type, tagSYM *sym);
    static Tuple *AppendDst(Tuple *t, Tuple *dst);
    static Tuple *FindPrevInstr(Tuple *t);
    static Tuple *FindNextInstr(Tuple *t);
    static void InsertAfter(Tuple *at, Tuple *t);
    static void InsertBefore(Tuple *at, Tuple *t);
    static void Remove(Tuple *t, int);
};

struct tagBLOCK {
    unsigned char field_0[0x1c];
    Tuple *first;                   // 0x1c
    Tuple *last;                    // 0x20
};
struct FuncCode {
    tagBLOCK *first;                // 0x00
    tagBLOCK *last;                 // 0x04
};
struct tagFUNC {
    unsigned char field_0[8];
    FuncCode *code;                 // 0x08
    unsigned char field_c[0x48 - 0xc];
    unsigned line;                  // 0x48: the function's first line
    unsigned char field_4c[0xe4 - 0x4c];
    unsigned flags_e4;              // 0xe4
};

// The map from the front end's symbols to ours.
struct SymMapEntry {
    SymMapEntry *next;              // 0x00
    tagSYMBOL *symbol;              // 0x04
    tagSYM *sym;                    // 0x08
};

tagSYM *SSGetBESym(tagSYMBOL *symbol);
unsigned SSGetPASIndex(tagSYMBOL *symbol);
int StkIsScopeSensitiveLocal(tagSYM *sym);
unsigned char SbvTestBit(tagBV *bv, unsigned long bit);

extern const unsigned long SymExtractOpcode[];
extern __declspec(thread) SymMapEntry *tls_858[0x400];
extern __declspec(thread) int tls_dcb0;     // the line of the instruction at work
extern __declspec(thread) int tls_dcbc;     // and that line within the function
extern __declspec(thread) tagBV *tls_ebfc;
extern __declspec(thread) int tls_123f4;    // set for a WVM function

static __forceinline tagSYM *Lookup(tagSYMBOL *symbol)
{
    SymMapEntry *entry = tls_858[symbol->key & 0x3ff];
    for (; entry; entry = entry->next)
        if (entry->symbol == symbol)
            break;
    return entry ? entry->sym : 0;
}

// @ 0x100cc6d0 open
void ItfRemoveScopes(tagFUNC *func)
{
    Tuple *end = func->code->last->last;
    for (Tuple *t = func->code->first->first->next, *next; t != end; t = next) {
        next = t->next;
        if (t->kind != 0x16)
            continue;
        tls_dcbc = t->line;
        if (t->line)
            tls_dcb0 = t->line + func->line;
        if (t->opcode == 0x598) {
            if (t->prev->opcode != 0x592 && !tls_123f4) {
                for (ScopeLocal *local = t->locals; local; local = local->next) {
                    tagSYMBOL *symbol = local->symbol;
                    if (Lookup(symbol) && StkIsScopeSensitiveLocal(Lookup(symbol))
                        && SbvTestBit(tls_ebfc, SSGetPASIndex(symbol))) {
                        tagSYM *sym = SSGetBESym(local->symbol);
                        Tuple *except = Tuple::MakeExcept(0x577, sym->type);
                        except->exceptFlags |= 1;
                        Tuple *before = Tuple::FindPrevInstr(t);
                        Tuple *after = Tuple::FindNextInstr(t);
                        if (after && after->kind == 0x11 && before && before->opcode == 0x53d) {
                            // Not between a comparison and the branch on it.
                            Tuple *at = after->next;
                            while (at && !(at->flags & 1))
                                at = at->next;
                            if (at)
                                Tuple::InsertBefore(at, except);
                        } else {
                            Tuple::InsertAfter(t, except);
                        }
                        Tuple::AppendDst(except, Tuple::MakeSym(SymExtractOpcode[sym->kind], sym->type, sym));
                        func->flags_e4 |= 0x80000000;
                    }
                }
            }
            Tuple::Remove(t, 0);
        } else if (t->opcode == 0x599) {
            Tuple::Remove(t, 0);
        }
    }
    tls_dcbc = 0;
}
