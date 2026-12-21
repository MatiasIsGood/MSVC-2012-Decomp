// Factoring (factor.obj): a factor that the operands of a sum share, a variable (FactVar) or a constant (FactConst),
// is pulled out. `opcode` is the operation whose factor is looked for (OPMUL in a sum, OPAND in an OR), `wrapper` the
// unary operation an operand may stand under (OPNEG in a sum, else OPNOP).
#include "tuple.h"
#include "sym.h"

enum {
    OPSHL = 0x530,                  // the factor of a shift is its second operand (FactGetFactor)
    OPAND = 0x531,
    OPOR = 0x532,
    OPSHR = 0x537,
};
enum { KIND_INT_CONST = 7 };
enum tagMEMPOOL { MEMPOOL_8 = 8 };                  // the pool FactHashAdd takes its records from
extern __declspec(thread) unsigned long tls_dc40;   // the opcode whose factor is pulled out
extern __declspec(thread) unsigned long tls_dc44;   // the unary wrapper an operand may stand under
extern __declspec(thread) int tls_f6ec;             // a rewrite changed the tree
extern __declspec(thread) int tls_f6f4;             // the OptFuncExpr pass (1 or 2) while it runs, else 0

Tuple *FactGetFactor(Tuple *expr);
void FactCanonSort(Tuple *expr);
void FactHashInit();
void FactUseCounts(Tuple *expr, unsigned long opcode, unsigned long wrapper);
void FactVarSort(Tuple *expr, unsigned long opcode, unsigned long wrapper);
void FactConstSort(Tuple *expr, unsigned long opcode, unsigned long wrapper);
void FactMergeFact(Tuple *expr, Tuple *a, Tuple *b, unsigned long opcode, unsigned long wrapper);
int FactIsConstFactor(Tuple *expr, Tuple *a, Tuple *b, unsigned long opcode);
int OptAreEqualTrees(Tuple *a, Tuple *b);
void freemem(tagMEMPOOL pool);

// Kinds 1 and 2 are symbol leaves, 7 and 8 constants. A symbol leaf whose symbol has one defining tuple is a
// temporary of a tree. The temporary test calls Tuple's accessors: the original calls them at its first use (the
// profile inlined them at the second).
#define IS_CONST(t) ((1 << (t)->kind) & 0x180)
#define IS_TREE_TEMP(t) (((1 << (t)->get_kind()) & 6) && (t)->get_sym()->sdsu.definition)

int FactConst(Tuple *expr, unsigned long opcode, unsigned long wrapper);

// Sorts the operands by how often their factors occur when there is anything to sort (more than two operands, or one
// that is itself a product), then merges each following operand whose factor is the first one's, until one is not:
// x*a + x*b becomes x*(a + b). A constant factor is left to FactConst, except in pass 2; a factor that is a temporary
// of a tree, or has a side effect, stops the merging. Returns 1 when something was merged, else what FactConst returns.
// @ 0x100aec40 open 51% inline: the profile inlined FactGetFactor at three of its five calls, freemem, OptAreEqualTrees
// and the accessors of the second temporary test, about half of the original's instructions; regalloc: with them the
// thread's block stays in esi and wrapper is read from the stack at each call; other: `and` where this build has
// `test` for the kind masks; block order
int FactVar(Tuple *expr, unsigned long opcode, unsigned long wrapper)
{
    int changed = 0;
    tls_dc44 = wrapper;
    tls_dc40 = opcode;
    Tuple *a = expr->src;
    Tuple *b = a->next;
    if (b->next || a->opcode == opcode || b->opcode == opcode
        || (a->opcode == wrapper && a->src->opcode == opcode)
        || (b->opcode == wrapper && b->src->opcode == opcode)) {
        FactCanonSort(expr);
        FactHashInit();
        FactUseCounts(expr, opcode, wrapper);
        FactVarSort(expr, opcode, wrapper);
    }
    Tuple *first = expr->src;
    Tuple *factor = FactGetFactor(first);
    if (tls_f6f4 == 2 || !IS_CONST(factor)) {
        Tuple *next;
        for (Tuple *cur = first->next; cur; cur = next) {
            next = cur->next;
            if ((opcode == OPSHL || opcode == OPSHR) && (expr->src->opcode != opcode || cur->opcode != opcode))
                break;
            Tuple *head = expr->src;
            factor = FactGetFactor(head);
            if (IS_TREE_TEMP(factor))
                break;
            factor = FactGetFactor(cur);
            if (IS_TREE_TEMP(factor))
                break;
            if (!OptAreEqualTrees(FactGetFactor(head), FactGetFactor(cur)))
                break;
            tls_f6ec = changed = 1;
            FactMergeFact(expr, expr->src, cur, opcode, wrapper);
        }
    }
    freemem(MEMPOOL_8);
    if (changed)
        return 1;
    return FactConst(expr, opcode, wrapper);
}

// When at least two operands have an integer constant factor (an operand under `opcode` counts when one of its
// operands is a constant; for a shift, its count), sorts the operands and merges the first pair of operands with
// constant factors that FactIsConstFactor accepts. In an OR, an operand that is itself the constant ends the search
// for the constant of OPAND products.
// @ 0x100af4d0 forced 0,16,17,1,3,4,14,15,35,36,13,5,6,7,10,11,8,9,2,18,19,20,23,30,24,25,28,33,34,31,32,29,12~,21,22,26,27~; order 0 14 < 16 < 5 < 15; reg a edi
int FactConst(Tuple *expr, unsigned long opcode, unsigned long wrapper)
{
    int changed = 0;
    int count = 0;
    tls_dc44 = wrapper;
    tls_dc40 = opcode;
    for (Tuple *src = expr->src; src; src = src->next) {
        Tuple *e = src;
        if (e->opcode == wrapper)
            e = e->src;
        if (e->kind == KIND_INT_CONST) {
            count++;
        } else if (e->opcode == opcode) {
            if (opcode == OPSHR || opcode == OPSHL) {
                if (e->src->next->kind == KIND_INT_CONST)
                    count++;
            } else {
                for (Tuple *x = e->src; x; x = x->next) {
                    if (x->kind == KIND_INT_CONST) {
                        count++;
                        break;
                    }
                }
            }
        }
        if (count >= 2)
            break;
    }
    if (count < 2)
        return 0;
    FactCanonSort(expr);
    FactConstSort(expr, opcode, wrapper);
    for (Tuple *a = expr->src; a; a = a->next) {
        Tuple *fa = FactGetFactor(a);
        if (fa->kind != KIND_INT_CONST)
            break;
        if (expr->opcode == OPOR && fa == a && opcode == OPAND)
            break;
        for (Tuple *b = a->next; b; b = b->next) {
            Tuple *fb = FactGetFactor(b);
            if (fb->kind != KIND_INT_CONST)
                break;
            if (expr->opcode == OPOR && fb == b && opcode == OPAND)
                break;
            if (FactIsConstFactor(expr, a, b, opcode)) {
                tls_f6ec = changed = 1;
                FactMergeFact(expr, a, b, opcode, wrapper);
                break;
            }
        }
        if (changed)
            break;
    }
    return changed;
}
