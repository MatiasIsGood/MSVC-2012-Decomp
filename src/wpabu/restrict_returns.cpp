#include "flowblocks.h"
class BottomUpInformation {
public:
    bool get_ipIsRestrict();
    void set_ipIsRestrict(bool);
};
struct tagCALLGRAPHNODE {
    char field_0[0x50];
    BottomUpInformation info;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
    char field_24[0x10];
    unsigned char kind;
    char field_35[6];
    unsigned field_3b; // bits 0 to 4: the type; bit 15: the symbol has a call graph entry
    char field_3f[0x19];
    tagCALLGRAPHNODE *entry;
};
#pragma pack(pop)
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[0xf];
    Tuple *def;
    char field_1c[0x20];
    Tuple *use;
    int field_40;
    unsigned char manyDefs : 1;
};
bool WpaReturnIsRestrict(Tuple *);

// @ 0x101035a0 forced shrinkwrap off
void WpaBUTryMakeFuncRestrict(tagFUNC *func)
{
    tagSYMBOL *sym = func->symbol;
    if (sym->flags & 0x4000000)
        return;
    if (sym->kind == 4) {
        // The entry bit is read as a value: the assume keeps `and eax, 1` before the branch, and the frame the
        // original has (as in OptLiftSrc).
        unsigned hasEntry = (sym->field_3b >> 15) & 1;
        __assume(hasEntry <= 1);
        if (hasEntry) {
            // Holding the node in a local before this call keeps `lea ecx, [ecx + 0x50]` instead of `add ecx, 0x50`.
            tagCALLGRAPHNODE *entry = sym->entry;
            if (entry->info.get_ipIsRestrict())
                return;
        }
    }
    unsigned type = sym->field_3b & 0x1f;
    if (type != 3 && type != 4 && type != 12)
        return;
    bool found = false;
    for (Tuple *t = func->graph->first->marker; t; t = t->next) {
        if ((t->flags & TUPLE_IS_INSTR) && t->kind == 15 && t->src) {
            found = true;
            if (!WpaReturnIsRestrict(t))
                return;
        }
    }
    if (found)
        sym->entry->info.set_ipIsRestrict(true);
}

inline int hasSymbol(Tuple *t)
{
    return (1u << t->kind) & 6;
}

// @ 0x1010e740 open 87% regalloc: c2 keeps the shifted mask in EDI across both tests instead of spilling the kind and shifting again.
Tuple *WpaBUFindUse(Tuple *t, Tuple **operand)
{
    Tuple *use = 0;
    *operand = 0;
    if (hasSymbol(t) && t->sym->def) {
        Tuple *def = t->sym->def;
        use = Tuple::FindUseSym(def, def->dst->sym, operand);
    } else if (hasSymbol(t)) {
        tagSYM *sym = t->sym;
        if (sym->kind == 3 && !sym->manyDefs) {
            use = sym->use;
            if (use) {
                for (Tuple *src = use->src; src; src = src->next) {
                    if (src->kind == 2 && src->sym == sym) {
                        *operand = src;
                        break;
                    }
                }
            }
        }
    }
    if (use && use->opcode == 0x510) {
        Tuple *nextOperand;
        Tuple *next = WpaBUFindUse(use->dst, &nextOperand);
        if (next) {
            use = next;
            *operand = nextOperand;
        }
    }
    return use;
}
