// Give the scheduler room at both ends of the function. SchmdRestoreProEpi
// uses the saved neighbours, or the list of up to ten displaced tuples.
#include "tuple.h"

struct tagSYM {
    unsigned field_0;
    // The symbol is tested for null and then read again on both scans.
    tagSYMBOL *volatile symbol;
    char pad_8[0x64 - 8];
};
struct FuncNode {
    char pad_0[0x1c];
    Tuple *first, *last;
};
struct FuncLists { FuncNode *head, *tail; };
struct tagFUNC {
    char pad_0[8];
    FuncLists *lists;
    char pad_c[0x50];
    unsigned char flags_5c;
    char pad_5d[0xb];
    tagSYMBOL *field_68;
    char pad_6c[8];
    tagSYM *field_74;
    unsigned field_78;
    tagSYM *field_7c;
    char pad_80[0x68];
    unsigned flags;
};
struct Scheduler {
    char pad_0[0xdccc];
    tagFUNC *current;
    char pad_dcd0[0x1073c - 0xdcd0];
    int skip;
    char pad_10740[0x113f4 - 0x10740];
    // Both halves reload the register table for each operand and frame test.
    tagSYM *volatile regs;
    char pad_113f8[0x11c54 - 0x113f8];
    Tuple *proAnchor, *epiAnchor;
    Tuple *saved[20];
    int count;
};
extern __declspec(thread) Scheduler tls_0;

static __forceinline bool isReg(Tuple *op, unsigned id)
{
    return op->kind == KIND_REG && op->reg == &tls_0.regs[id];
}

static __forceinline bool frameSymbol(Tuple *operand, tagFUNC *func)
{
    if (operand->kind != 2)
        return false;
    tagSYM *sym = operand->sym;
    return sym->symbol && sym->symbol == func->field_68;
}

// @ 0x10192790 open 92% regalloc: the original keeps func in ebx and pro in ecx across Unlink, which needs Unlink's body in a whole-program file; there, with epi forced to esi, p to edx and k600 spilled, the original still repeats loads of count and operand->next and keeps epi's destination in ecx, not edx. The repeated loads of the register table and of the symbol come from volatile members here
void SchmdAdjustProEpi(tagFUNC *func)
{
    if (tls_0.skip == 1 || (tls_0.current->flags_5c & 1))
        return;
    Tuple *anchor = func->lists->head->first;
    while (anchor->kind != 0x17)
        anchor = anchor->next;
    int adjusted = 0;
    Tuple *pro;
    for (pro = anchor->next; pro->opcode != 0x595; pro = pro->next) {
        switch ((unsigned)pro->opcode) {
        case 0xa:
        case 0x114:
        case 0x13b: {
            Tuple *operand = pro->dst;
            if ((isReg(operand, 6) && ((func->flags & 0x4000000) ||
                    func->field_74 == &tls_0.regs[6] || func->field_7c == &tls_0.regs[6])) ||
                (isReg(operand, 14) && func->field_74 == &tls_0.regs[14]) ||
                frameSymbol(operand, func))
                anchor = pro;
            break;
        }
        case 0x7e:
            if (adjusted)
                break;
            // fall through
        case 0x7f:
        case 0x81:
        case 0x1fd:
        case 0x1fe:
            anchor = pro;
            break;
        case 0x29e:
            if (isReg(pro->dst, 5)) {
                adjusted = 1;
                anchor = pro;
            }
            break;
        }
    }
    Tuple *p = pro->prev;
    tls_0.proAnchor = p;
    tls_0.count = 0;
    while (p != anchor && tls_0.count < 10) {
        tls_0.saved[tls_0.count] = p;
        p = p->prev;
        ++tls_0.count;
    }
    if (tls_0.count == 10)
        anchor = p;
    Tuple::Unlink(pro);
    Tuple::InsertAfter(anchor, pro);

    anchor = func->lists->tail->last;
    while (anchor->kind != 0x18)
        anchor = anchor->prev;
    Tuple *epi;
    for (epi = anchor->prev; epi && epi->opcode != 0x597; epi = epi->prev) {
        switch ((unsigned)epi->opcode) {
        case 3:
        case 0x114:
            if (isReg(epi->dst, 5))
                anchor = epi;
            break;
        case 0x80:
        case 0x115:
        case 0x1d4:
            anchor = epi;
            break;
        case 0x13b: {
            Tuple *operand = epi->src;
            if ((isReg(epi->dst, 5) && isReg(operand, 12) &&
                    operand->next && isReg(operand->next, 5)) ||
                (isReg(operand, 6) && func->field_7c == &tls_0.regs[6]) ||
                (isReg(operand, 14) && func->field_7c == &tls_0.regs[14]) ||
                frameSymbol(operand, func))
                anchor = epi;
            break;
        }
        }
    }
    if (epi) {
        tls_0.epiAnchor = epi->next;
        Tuple::Unlink(epi);
        Tuple::InsertBefore(anchor, epi);
    } else {
        tls_0.epiAnchor = 0;
    }
}
