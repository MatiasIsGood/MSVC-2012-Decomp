// mdmisc.obj and switch.obj reconstructions: the entry/exit lowering of a function,
// restoring the callee-saved registers, and choosing how a switch is emitted.
#include "tuple.h"

struct tagSYMBOL {
    char pad_0[0x18];
    int offset;              // 0x18
    char pad_1c[4];
    unsigned flags;          // 0x20
};

// A register or stack symbol of the current function, 0x64 bytes each.
struct tagSYM {
    tagSYM *field_0;         // 0x00
    tagSYMBOL *symbol;       // 0x04
    unsigned char kind;      // 0x08
    unsigned char flags;     // 0x09
    unsigned char flags2;    // 0x0a
    char pad_b;
    tagSYM *base;            // 0x0c
    char pad_10[0x10];
    unsigned long field_20;  // 0x20: register number
    char pad_24[8];
    int stackOffset;         // 0x2c
    char pad_30[0x34];
};

struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYM *sym;
};

// An entry of the physical-register table.
struct RegEntry {
    char pad_0[9];
    unsigned char flags;     // 0x09
    unsigned char flags2;    // 0x0a
    char pad_b[0x2c - 0xb];
    int field_2c;            // 0x2c: register encoding
    char pad_30[0x64 - 0x30];
};

// A block of tagSYM slots.
struct SymChunk {
    SymChunk *next;          // 0x00
    tagSYM *end;             // 0x04
    int field_8;             // 0x08
    tagSYM elems[1];         // 0x0c
};

struct SymTable {
    char pad_0[0x10];
    SymChunk *first;         // 0x10
};

struct MdmTlsState {
    char pad_0[0xdcd0];
    char *field_dcd0;        // 0xdcd0: the function being lowered
    char pad_dcd4[0xebdc - 0xdcd4];
    int stacked;             // 0xebdc
    char pad_ebe0[0x1073c - 0xebe0];
    int field_1073c;         // 0x1073c: the switch mode
    char pad_10740[0x108b0 - 0x10740];
    int field_108b0;         // 0x108b0
    char pad_108b4[0x113ec - 0x108b4];
    char state[8];           // 0x113ec..0x113f4: state viewed from the +8 base elsewhere
    RegEntry *regTable;      // 0x113f4
    char pad_113f8[0x11504 - 0x113f8];
    int field_11504;         // 0x11504
    char pad_11508[0x11534 - 0x11508];
    SymTable *symTable;      // 0x11534
    char pad_11538[0x115b4 - 0x11538];
    char *field_115b4;       // 0x115b4
    char *field_115b8;       // 0x115b8
    char pad_115bc[0x11964 - 0x115bc];
    int regCount;            // 0x11964
};
extern __declspec(thread) MdmTlsState tls_0;

// The register-table entry of a physical register.
static __inline tagSYM *RegSym(int reg)
{
    return (tagSYM *)((char *)tls_0.regTable + reg * 0x64);
}

struct tagFUNC {
    tagSYMBOL *symbol;       // 0x00
    void *field_4;           // 0x04
    void *field_8;           // 0x08
    char pad_c[0x2c - 0xc];
    void *field_2c;          // 0x2c
    char pad_30[0x4c - 0x30];
    int field_4c;            // 0x4c
    char pad_50[0x58 - 0x50];
    int field_58;            // 0x58
    unsigned char field_5c;  // 0x5c
    char pad_5d[0x70 - 0x5d];
    int field_70;            // 0x70
    tagSYM *field_74;        // 0x74
    tagSYM *field_78;        // 0x78
    tagSYM *field_7c;        // 0x7c
    tagSYM *field_80;        // 0x80
    char pad_84[0x98 - 0x84];
    int field_98;            // 0x98
    char pad_9c[1];
    unsigned char field_9d;  // 0x9d
    unsigned char field_9e[6]; // 0x9e
    int field_a4;            // 0xa4
    char pad_a8[0xac - 0xa8];
    unsigned field_ac;       // 0xac
    char pad_b0[0xb8 - 0xb0];
    int field_b8;            // 0xb8
    char pad_bc[0xe4 - 0xbc];
    unsigned field_e4;       // 0xe4
    unsigned field_e8;       // 0xe8
};

extern int tls_index;

void __fastcall MdmRegArgInfoClear();
void __fastcall MdmSetFramePointerRegs(tagFUNC *func);
void __fastcall MdmGenProlog(tagFUNC *func);
void __fastcall MdmGenEpilog(tagFUNC *func);
tagSYMLIST *__fastcall StkGetOverlayedSyms(tagSYM *sym);
void __fastcall StkUpdateOverlayOffsets();
int __fastcall MdmGetRBPLocalOffset();

// @ 0x100922a0 open 86% layout: the profile moved the rare prolog/epilog blocks to a cold area; the frame-offset computation and the symbol-table walks are ordered differently
void __fastcall MdmInsertEntryExit(tagFUNC *func)
{
    tagSYMBOL *symbol = func->symbol;
    int delta;               // ebp-4
    int delta2;              // ebp-8

    unsigned *regs = *(unsigned **)((char *)func->field_2c + 0x1c);
    if (regs) {
        MdmRegArgInfoClear();
        for (unsigned i = 0; regs[i]; ++i)
            ((RegEntry *)((char *)tls_0.regTable + regs[i] * 0x64))->flags |= 0x10;
    }

    if (symbol->flags & 0x400)
        return;

    MdmSetFramePointerRegs(func);

    int bit;
    if ((func->field_e4 & 0x1000) || (func->field_e8 & 0x100) || (func->field_5c & 1) ||
        (func->field_e4 & 0x800))
        bit = 0;
    else if ((func->field_e8 & 0x4000000) && func->field_7c == RegSym(6))
        bit = 0;
    else
        bit = 1;
    func->field_e4 ^= (((bit << 13) ^ func->field_e4) & 0x2000);

    MdmGenProlog(func);
    MdmGenEpilog(func);

    if (func->field_e4 & 0x80000)
        return;

    int v = func->field_70 + tls_0.regCount * 8;
    if ((func->field_e8 & 0x4000000) && func->field_78 == RegSym(6)) {
        delta = 8;
        delta2 = 8;
        if (func->field_74 == RegSym(5))
            delta2 = func->field_70 + 8 + tls_0.regCount * 8;
    } else {
        if (func->field_78 != RegSym(5))
            v -= func->field_b8;
        delta = v;
        delta2 = v;
    }

    for (SymChunk *chunk = tls_0.symTable->first; chunk; chunk = chunk->next)
        for (tagSYM *sym = chunk->elems; sym < chunk->end; ++sym)
            if (sym->kind != 0x10)
                sym->flags2 &= ~2;

    Tuple *t = *(Tuple **)((char *)func->field_8);
    t = *(Tuple **)((char *)t + 0x1c);
    t = t->next;
    while (t && t->kind != 0x17)
        t = t->next;

    for (Tuple *param = *(Tuple **)((char *)t + 0x2c); param; param = param->next) {
        if (tls_0.stacked) {
            tagSYMLIST *list = StkGetOverlayedSyms(*(tagSYM **)((char *)param + 0x24));
            for (tagSYMLIST *p = list; p; p = p->next) {
                tagSYM *sym = p->sym;
                if (sym->kind != 5) {
                    sym->flags2 |= 2;
                    if (sym->kind == 3)
                        sym->stackOffset += delta2;
                    else
                        sym->symbol->offset += delta2;
                }
            }
        }
        tagSYM *sym = *(tagSYM **)((char *)param + 0x24);
        sym->base->symbol->offset += delta;
    }

    if (func->field_5c & 1) {
        int adjust = 0;
        if ((func->field_e8 & 0x4000000) && func->field_7c == RegSym(6)) {
            adjust = (tls_0.regCount - 1) * -8 - func->field_70 + func->field_b8;
        } else if (!(func->field_e4 & 0x1000) && !(func->field_e8 & 0x100) &&
                   func->field_7c == RegSym(5)) {
            adjust = func->field_b8;
        }
        for (SymChunk *chunk = tls_0.symTable->first; chunk; chunk = chunk->next)
            for (tagSYM *sym = chunk->elems; sym < chunk->end; ++sym) {
                if (sym->kind == 0x10)
                    continue;
                if (sym->base != sym)
                    continue;
                tagSYMBOL *s = sym->symbol;
                if (!s || *(unsigned char *)((char *)s + 0x34) != 1)
                    continue;
                if (((*(unsigned char *)((char *)s + 0x42)) >> 7) == 0)
                    continue;
                s->offset += func->field_4c + adjust;
            }
    }

    if (func->field_e8 & 0x40)
        *(int *)(tls_0.field_115b4 + 0x18) = delta;

    int e8 = func->field_e8;
    if (e8 < 0) {
        int v2 = delta - 8;
        if (e8 & 0xc000000)
            v2 -= 8;
        *(int *)(tls_0.field_115b8 + 0x18) = v2;
    }

    if ((func->field_e8 & 0x4000000) && func->field_74 == RegSym(6)) {
        int local = MdmGetRBPLocalOffset();
        for (SymChunk *chunk = tls_0.symTable->first; chunk; chunk = chunk->next)
            for (tagSYM *sym = chunk->elems; sym < chunk->end; ++sym) {
                if (sym->kind == 0x10)
                    continue;
                if (sym->base != sym)
                    continue;
                int flags2 = (sym->flags2 >> 1) & 1;
                if (sym->kind == 3) {
                    if (!flags2 && (sym->flags & 0x20))
                        sym->stackOffset += local;
                } else if (sym->kind == 4) {
                    if (!flags2)
                        sym->symbol->offset += local;
                }
            }
    }

    int count;
    if (func->field_74 == RegSym(5)) {
        count = func->field_b8;
        if (count != func->field_a4)
            count = func->field_a4 - count;
    } else if (func->field_b8 != func->field_a4) {
        count = func->field_a4 - func->field_b8;
    } else {
        count = 0;
    }

    if (func->field_74 == RegSym(5) || func->field_b8 != func->field_a4) {
        for (SymChunk *chunk = tls_0.symTable->first; chunk; chunk = chunk->next)
            for (tagSYM *sym = chunk->elems; sym < chunk->end; ++sym) {
                unsigned char kind = sym->kind;
                if (kind == 0x10)
                    continue;
                int flags2 = (sym->flags2 >> 1) & 1;
                if (kind == 3) {
                    if (!flags2 && (sym->flags & 0x20))
                        sym->stackOffset += count;
                } else if (kind == 4) {
                    if (!flags2 && sym->base == sym)
                        sym->symbol->offset += count;
                }
            }
    }

    if (tls_0.stacked)
        StkUpdateOverlayOffsets();
}



// Restoring the callee-saved registers before a return.

extern const unsigned long RegAttrib[];
extern TupleType g_103fa808, g_103fa804;

Tuple *__fastcall MdmMakePopReg(int reg, Tuple *where);
Tuple *__fastcall LoMakePopReg(int reg, Tuple *where);
unsigned long __fastcall MapOpcode(unsigned long opcode);
int __fastcall MdmIsOneOfFrameRegs(tagFUNC *func, unsigned long reg);
tagSYM *__fastcall MscGetCorrespondingXMMRegister(tagSYM *sym, int which);
Tuple *__fastcall MdmRestoreIntReg(tagFUNC *func, unsigned long reg, Tuple *where, int off);
Tuple *__fastcall MdmRestoreFloatReg(tagFUNC *func, unsigned long reg, Tuple *where, int off);
Tuple *__fastcall MakePhysReg(unsigned long reg, TupleType type,
                             void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
void __fastcall InsertAfter(Tuple *where, Tuple *t);

// @ 0x1006bdc0 open 77% regalloc: the register-table scans share their blocks differently and the TLS base is hoisted instead of reloaded
Tuple *__fastcall RestoreCallees(tagFUNC *func, Tuple *where, int a3)
{
    Tuple *result = where;
    Tuple *tail = where;           // the tuple new pops are inserted after
    int count = 0;                // registers whose bit is set in field_ac
    int regs = 0;                 // registers that still have to be restored
    int index = 0x640;            // byte offset of the register-table slot
    int remaining = a3;       // how many pops are still wanted

    if (func->field_e4 & 0x80000) {
        tagSYM *r = *(tagSYM **)((char *)func->field_80 + 0x20);
        if (!(((RegEntry *)((char *)tls_0.regTable + r->field_20 * 0x64))->flags & 0x10))
            result = MdmMakePopReg(r->field_20, result);
    }

    // Count the integer registers in use, from the highest down.
    for (int reg = 0x10; reg >= 1; --reg, index -= 0x64) {
        if ((RegAttrib[reg] & 3) != 1)
            continue;
        RegEntry *e = (RegEntry *)((char *)tls_0.regTable + index);
        if (!(e->flags & 0x10))
            continue;
        if (MdmIsOneOfFrameRegs(func, reg))
            continue;
        unsigned bit = 1u << (e->field_2c + (reg > 0x10 ? 0x10 : 0));
        if (func->field_ac & bit)
            ++count;
        else
            ++regs;
    }
    if (a3 > count && a3 - count < regs)
        regs -= a3 - count;

    // Pop every free register that is still wanted.
    if (regs) {
        index = 0x640;
        for (int reg = 0x10; reg >= 1; --reg, index -= 0x64) {
            if ((RegAttrib[reg] & 3) != 1)
                continue;
            RegEntry *e = (RegEntry *)((char *)tls_0.regTable + index);
            if (!(e->flags & 0x10))
                continue;
            unsigned bit = 1u << (e->field_2c + (reg > 0x10 ? 0x10 : 0));
            if (func->field_ac & bit)
                continue;
            if (MdmIsOneOfFrameRegs(func, reg))
                continue;
            if (regs <= 0)
                continue;
            Tuple *t = LoMakePopReg(reg, result);
            --regs;
            t->opcode = MapOpcode(0x80);
            result = t;
        }
    }

    if (*(unsigned long *)((char *)func->field_74 + 0x20) != 5) {
        if (func->field_74 != func->field_78)
            result = MdmMakePopReg(*(unsigned long *)((char *)func->field_74 + 0x20), result);
    }
    if (func->field_e8 & 0x10000000) {
        Tuple *p = MakePhysReg(5, g_103fa808, InsertAfter, where);
        Tuple *q = MakePhysReg(2, g_103fa808, InsertAfter, where);
        Tuple *u = Tuple::MakeUnary(0x1d4, g_103fa804, q, p, InsertAfter, where);
        result = u;
        Tuple::AppendDst(u, MakePhysReg(5, g_103fa808, InsertAfter, where));
    }
    if (*(unsigned long *)((char *)func->field_78 + 0x20) != 5)
        result = MdmMakePopReg(*(unsigned long *)((char *)func->field_78 + 0x20), result);
    if (func->field_58)
        result = MdmMakePopReg(func->field_58, result);
    if (func->field_e8 & 0x4000000) {
        tagSYM *r6 = RegSym(6);
        if (func->field_7c != r6 && func->field_74 != r6 && func->field_78 != r6)
            result = MdmMakePopReg(6, result);
    }

    int frame = func->field_70;
    tail = *(Tuple **)((char *)where + 0x18);
    index = frame;

    if (count != 0) {
        // Low-to-high scan of the integer registers: restore the saved ones.
        int reg = 1;
        int off = 0x64;
        for (;;) {
            if ((RegAttrib[reg] & 3) == 1) {
                RegEntry *e = (RegEntry *)((char *)tls_0.regTable + off);
                if (e->flags & 0x10) {
                    unsigned bit = 1u << (e->field_2c + (reg > 0x10 ? 0x10 : 0));
                    if (!(func->field_ac & bit) && !MdmIsOneOfFrameRegs(func, reg)) {
                        if (remaining) {
                            int slot = func->field_98 + 1 + func->field_9e[func->field_9d - remaining];
                            tail = MdmRestoreIntReg(func, reg, tail, frame + slot * 8);
                            --remaining;
                        } else {
                            frame -= 8;
                            index = frame;
                            tail = MdmRestoreIntReg(func, reg, tail, frame);
                        }
                    }
                }
            }
            ++reg;
            off += 0x64;
            if (reg > 0x10)
                break;
        }
    }

    if (remaining != 0) {
        // The same scan once more, but now the wanted count goes down one at a time.
        int reg = 1;
        int off = 0x64;
        for (;;) {
            if ((RegAttrib[reg] & 3) == 1) {
                RegEntry *e = (RegEntry *)((char *)tls_0.regTable + off);
                if (e->flags & 0x10) {
                    unsigned bit = 1u << (e->field_2c + (reg > 0x10 ? 0x10 : 0));
                    if (!(func->field_ac & bit) && !MdmIsOneOfFrameRegs(func, reg) && remaining) {
                        int slot = func->field_98 + 1 + func->field_9e[func->field_9d - remaining];
                        tail = MdmRestoreIntReg(func, reg, tail, frame + slot * 8);
                        --remaining;
                    }
                }
            }
            ++reg;
            off += 0x64;
            if (reg > 0x10)
                break;
        }
    }

    // The XMM registers 0x140..0x14f.
    if (frame % 0x10) {
        frame -= frame % 0x10;
        index = frame;
    }
    int foff = index;
    for (int reg = 0x140; reg <= 0x14f; ++reg) {
        if ((RegAttrib[reg] & 3) == 1) {
            tagSYM *r = (tagSYM *)((char *)tls_0.regTable + reg * 0x64);
            tagSYM *x = MscGetCorrespondingXMMRegister(r, 1);
            if (((RegEntry *)((char *)tls_0.regTable + x->field_20 * 0x64))->flags & 0x10) {
                foff -= 0x10;
                tail = MdmRestoreFloatReg(func, reg, tail, foff);
            }
        }
    }
    return result;
}




// Choosing how a switch is emitted: a jump table, a linear search or a binary split.

struct casenode_st {
    casenode_st *next;       // 0x00
    casenode_st *prev;       // 0x04
    int lo;                  // 0x08
    int hi;                  // 0x0c
    int loIdx;               // 0x10
    int hiIdx;               // 0x14
    Tuple *t;                // 0x18
    int field_1c;            // 0x1c
    int field_20;            // 0x20
    int field_24;            // 0x24
    int field_28;            // 0x28
    int field_2c;            // 0x2c
    int field_30;            // 0x30
    int field_34;            // 0x34
    int field_38;            // 0x38
    int field_3c;            // 0x3c
};

void __fastcall SwNumCases(casenode_st *node, long count, unsigned long *total,
                           unsigned __int64 *range, unsigned long *piece, unsigned int *singles);
int __fastcall SwSelectType(casenode_st *node, unsigned __int64 a2, unsigned long a3,
                            long a4, unsigned int a5, Tuple *t);
int __fastcall SwNoDefPossibleCollapseCount(casenode_st *node, Tuple *t);
casenode_st *__fastcall SwCopyNodeList(casenode_st *list, Tuple *t);
void __fastcall Unlink(Tuple *t);
long __fastcall SwTidyCases(casenode_st *node, int flag);
void __fastcall Free(void *p);
void __fastcall PogoSwDeadSwitch(Tuple *t);
Tuple *__fastcall SwLinearSearch(casenode_st *node, Tuple *t, long a3, Tuple *a4, Tuple *a5,
                                 __int64 a6, __int64 a7);
Tuple *__fastcall SwJumpTable(casenode_st *node, Tuple *t, long a3, unsigned long a4,
                              unsigned long a5, Tuple *a6, Tuple *a7, int a8,
                              tagPROBEINFO *probe, __int64 a10, __int64 a11);
void __fastcall SwSplitList(casenode_st *node, long a2, long a3, unsigned __int64 a4,
                            casenode_st **out, long *indexOut);
Tuple *__fastcall SwBinarySearch(casenode_st *node, Tuple **out, Tuple *a3, Tuple *a4);
void __fastcall InsertListAfter(Tuple *where, Tuple *list, int);
void __fastcall PogoSwAdjustBinarySplit(casenode_st *node);
void __fastcall InsertAfter(Tuple *where, Tuple *t);
Tuple *__fastcall MakeBranch(unsigned opcode, unsigned char cond, Tuple *a, Tuple *b,
                             void *fn, Tuple *extra);

// @ 0x10165880 open 62% layout: the case-count and split out-parameters, the probe arguments and the pogo blocks are not reconstructed exactly
Tuple *__fastcall SwChooseMethod(casenode_st *node, Tuple *t, long n, Tuple *a4, Tuple *a5,
                                 tagPROBEINFO *probe, __int64 a7, __int64 a8, int a9)
{
    if (n == 0)
        return MakeBranch(0x547, 0, t, 0, (void *)InsertListAfter, a5);

    unsigned long total;
    unsigned __int64 range;
    unsigned long piece;
    unsigned singles;
    SwNumCases(node, n, &total, &range, &piece, &singles);
    int mode = SwSelectType(node, range, n, total, singles, a4);

    if (tls_0.field_11504 != 0) {
        if (SwNoDefPossibleCollapseCount(node, t) != 0) {
            casenode_st *list = SwCopyNodeList(node, t);
            casenode_st *p = node->next;
            if (tls_0.field_1073c == 1)
                p = p->next;
            casenode_st *q = p->next;
            Unlink((Tuple *)p);
            Unlink((Tuple *)q);
            casenode_st *tidied = (casenode_st *)SwTidyCases(list, 1);
            if (tidied != 0) {
                // The tidied list replaces the two nodes and the decision is redone.
                tls_0.field_11504 = 0;
                if (tls_0.field_1073c != 0 && tls_0.field_108b0 == 0)
                    tls_0.field_108b0 = 3;
            } else {
                Free(p);
                Free(q);
                if (tls_0.field_1073c == 2)
                    PogoSwDeadSwitch(a5);
                return MakeBranch(0x547, 0, node->t, 0, (void *)InsertListAfter, a5);
            }
        }
    }

    __int64 lo = a7;
    __int64 hi = a8;

    if (mode == 0) {
        if (tls_0.field_1073c != 0 && tls_0.field_108b0 == 0)
            tls_0.field_108b0 = 1;
        return SwLinearSearch(node, t, n, a4, a5, lo, hi);
    }
    if (mode == 1) {
        tagFUNC *fn = (tagFUNC *)tls_0.field_dcd0;
        fn->field_e4 |= 0x8000;
        if (tls_0.field_1073c != 0 && tls_0.field_108b0 == 0)
            tls_0.field_108b0 = 2;
        return SwJumpTable(node, t, n, total, singles, a4, a5, 0, probe, lo, hi);
    }

    casenode_st *out;
    long index;
    SwSplitList(node, n, (long)piece, range, &out, &index);
    Tuple *split = SwBinarySearch(node, (Tuple **)&out, a4, a5);
    if (tls_0.field_1073c != 0 && tls_0.field_108b0 == 0)
        tls_0.field_108b0 = 3;
    if (tls_0.field_1073c == 2) {
        PogoSwAdjustBinarySplit(node);
        __int64 left = lo - *(__int64 *)&node->field_38;
        __int64 right = hi - *(__int64 *)&node->field_3c;
        Tuple *r = SwChooseMethod(node, t, n, a4, a5, probe, left, right, a9);
        InsertListAfter(split, r, 0);
        return SwChooseMethod(node, t, n, a4, a5, probe, left, right, a9);
    }
    Tuple *r1 = SwChooseMethod(node, t, n, a4, a5, probe, lo, hi, a9);
    InsertListAfter(split, r1, 0);
    return SwChooseMethod(node, t, n - 1, a4, a5, probe, lo, hi, a9);
}


