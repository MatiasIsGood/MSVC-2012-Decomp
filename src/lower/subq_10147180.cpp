// Processing the argument operands of a lowered call tuple.
#include "tuple.h"
#include "sym.h"

struct StackState { char pad[0xa4]; int maxBytes; };

extern __declspec(thread) int tls_116bc;
extern __declspec(thread) int tls_b918;
extern __declspec(thread) StackState *tls_dccc;

extern const TupleType g_103fa6fc;
extern const TupleType g_103fa7b8;

void __fastcall Remove(Tuple *t);
void __fastcall RemoveSrc(Tuple *t, Tuple *src);
void __fastcall SymSetSyDef(tagSYM *sym, Tuple *def);
void __fastcall LoLoadArgIntoReg(Tuple *a, Tuple *b, Tuple *c, int d);
int __fastcall LoTrulySmallMB(Tuple *t);
unsigned long __fastcall LoMoveOpcode(TupleType type);
Tuple *__fastcall MakePhysReg(unsigned long reg, TupleType type);
Tuple *__fastcall MakeIndir(unsigned long op, TupleType type, tagSYM *sym, long off, Tuple *a, Tuple *b,
                            unsigned int n, unsigned char cc);
Tuple *__fastcall MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
void __fastcall InsertAfter(Tuple *where, Tuple *t);
void __fastcall LoRemoveArgIfDead(Tuple *t);
Tuple *__fastcall FindDstSym(Tuple *t);

// @ 0x10147180 open 45% partial: main path only (src walk, def move before call, LoLoadArgIntoReg); the small-MB, indirect-operand and SymSetSyDef blocks are not reconstructed
void __fastcall LoProcessArgs(Tuple *call)
{
    int total = 0x20;
    int n = 0;
    Tuple *a, *def, *s, *next;

    tls_116bc = 0;
    ((unsigned char *)call)[0x41] |= 0x20;

    // Move every argument definition in front of the call and count its bytes.
    for (a = call->src->next; a; a = a->next) {
        if (((1 << a->kind) & 6) && a->sym->sdsu.definition) {
            Tuple::MoveBefore(call, a->sym->sdsu.definition);
            n += 8;
        }
    }
    call->field_48 = n;

    for (a = call->src->next; a; a = next) {
        next = a->next;
        if (!(((1 << a->kind) & 6)) || !a->sym->sdsu.definition)
            continue;
        def = a->sym->sdsu.definition;
        for (s = def->src; s; s = s->next)
            if (((1 << s->kind) & 6) && s->sym->sdsu.definition)
                break;
        if (s) {
            Tuple *first = def->src;
            if (((1 << first->kind) & 6) && *(int *)first->sym->field_c->field_4 == tls_b918) {
                Remove(def);
                RemoveSrc(call, a);
                continue;
            }
        } else {
            if (*(int *)((char *)a->sym->field_c + 0x10) != 0) {
                Tuple *d = FindDstSym(call);
                d->reg = 0;
                a->reg = 0;
                continue;
            }
            a->sym->sdsu.definition = 0;
            if (a->kind == 1) {
                a->reg = 0;
                def->dst->reg = 0;
            }
            if (tls_116bc < 4) {
                int idx = tls_116bc++;
                if (idx != -1 && tls_b918 == 0)
                    LoLoadArgIntoReg(call, def, a, idx);
            }
        }
    }

    total = total < tls_dccc->maxBytes ? tls_dccc->maxBytes : total;
    tls_dccc->maxBytes = total;
}
