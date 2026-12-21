// build: /Ot
// Gather the stack symbols referenced by an instruction's source and
// destination lists, including call aliases and profile operands.
#include "tuple.h"

struct tagPAS {
    tagPAS *next;
    tagSYM *sym;
};
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    tagSYM *equiv;
    char field_10[0x28];
    tagPAS *members;
};
struct ProfileOperands {
    char field_0[0x20];
    Tuple *field_20, *field_24, *field_28, *field_2c;
};
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
struct StackState {
    char field_0[0xdcf4 - 8];
    int field_dcf4;
    char field_dcf8[0x1073c - 0xdcf8];
    int profileMode;
};
extern __declspec(thread) char tls_0[];
tagPAS *ItfGetPas(unsigned);

class StackPack {
    int field_0;
protected:
    void AddStackElement(tagSYM *, int);
    void FindStackElementInTuple(Tuple *, int);
};

// @ 0x10091610 open 87% frame: twelve local bytes instead of sixteen, with both the alias walk and profile operands still in line
void StackPack::FindStackElementInTuple(Tuple *t, int)
{
    // The final argument of AddStackElement is unused in the linked build.
    if (t->opcode == 0x577)
        return;
    int pass = 0;
    Tuple *op = t->src;
    for (;;) {
        if (!op) {
            if (pass++)
                break;
            op = t->dst;
            if (!op)
                break;
        }
        StackState *state = (StackState *)(tls_0 + 8);
        if (!state->field_dcf4 || FWvmSafe.value) {
            int opcode = op->opcode;
            if (opcode == 0x4fc || opcode == 0x500)
                op->ud_link = 0;
        }

        int kind = op->kind;
        if (kind < 2) {
            op = op->next;
            continue;
        }
        switch (kind) {
        case 2:
        case 3: {
            tagSYM *sym = op->sym->equiv;
            if (sym->kind == 4 || sym->kind == 3 || sym->kind == 5)
                AddStackElement(sym, 0);
            break;
        }
        case 5:
        case 6: {
            tagSYM *ref = op->indirectSym;
            if (ref) {
                tagSYM *sym = ref->equiv;
                // Separate the temporary case to retain the indirect operand's own test.
                if (sym) {
                    if (sym->kind == 4 || sym->kind == 3)
                        AddStackElement(sym, 0);
                    else if (sym->kind == 5)
                        AddStackElement(sym, 0);
                }
            }
            break;
        }
        case KIND_PAS:
            if (t->get_kind() == 0x15 && t->get_opcode() == 0x555) {
                tagPAS *p = ItfGetPas(op->field_24);
                tagPAS *outer = 0;
                while (p) {
                    tagSYM *sym = p->sym;
                    if (sym->kind == 12) {
                        outer = p;
                        p = sym->members;
                        if (!p) {
                            p = outer->next;
                            continue;
                        }
                        sym = p->sym;
                    }
                    sym = sym->equiv;
                    if (sym->kind == 3 || sym->kind == 4 || sym->kind == 5)
                        AddStackElement(sym, 0);
                    p = p->next;
                    if (!p && outer) {
                        p = outer->next;
                        outer = 0;
                    }
                }
            }
            break;
        }
        op = op->next;
    }

    // The profile subsystem uses a thread-state base eight bytes into TLS.
    StackState *state = (StackState *)(tls_0 + 8);
    __assume(state != 0);
    if (state->profileMode != 1)
        return;

    tagSYM *a, *b;
    if (t->kind == 0x11 && (t->field_3c || (unsigned)t->opcode == 0x54d ||
            ((unsigned)t->opcode > 0x5bb && (unsigned)t->opcode < 0x71d && (unsigned)t->opcode != 0x627 && (unsigned)t->opcode != 0x63f &&
             (unsigned)t->opcode != 0x6ae && (unsigned)t->opcode != 0x6af))) {
        ProfileOperands *profile = (ProfileOperands *)t->reg;
        if (!profile || !profile->field_28)
            return;
        a = profile->field_20->sym;
        b = profile->field_24->sym;
    } else if (t->kind == 0xe) {
        ProfileOperands *profile = (ProfileOperands *)t->reg;
        if (!profile || !profile->field_20)
            return;
        a = profile->field_28->sym;
        b = profile->field_2c->sym;
    } else {
        return;
    }
    if (a) {
        AddStackElement(a, 0);
        AddStackElement(b, 0);
    }
}
