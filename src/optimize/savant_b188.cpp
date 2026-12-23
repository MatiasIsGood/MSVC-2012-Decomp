// Functions of misc.obj, optimize.obj and p2symtab.obj.
#include <string.h>
#include "tuple.h"

extern const unsigned short g_10018870[];
extern char g_10017754[];
extern char g_10017758[];
__declspec(noreturn) void assert(const unsigned short *expr, int line);
char *getmem(unsigned pool, unsigned size);
#pragma intrinsic(strlen)
Tuple *__fastcall SduRemoveNoEffect(Tuple *t, int how);
Tuple *__fastcall OptTreeToTuples(Tuple *t);

extern __declspec(thread) char tls_0[];   // the thread block
extern __declspec(thread) char tls_8[];   // its first struct

// A symbol, only as far as these functions read it.
#pragma pack(push, 1)
struct tagSYM {
    char field_0[0x18];
    Tuple *definition;      // 0x18
};
struct tagSYMBOL {
    tagSYMBOL *next;        // 0x00
    char *name;             // 0x04
    char field_8[0x18];     // 0x08
    unsigned flags;         // 0x20
    char field_24[0x10];    // 0x24
    unsigned char field_34; // 0x34
    unsigned char field_35; // 0x35
    char field_36[5];       // 0x36
    unsigned long flags_3b; // 0x3b
    char field_3f[5];       // 0x3f
};
#pragma pack(pop)

// The compiler state at thread offset 0x850, as far as this reads it.
struct tagGLOBALSTATE {
    char field_0[0x398];
    unsigned char flags_398; // 0x398
};

// ---- misc.obj ----

// Only the fields this function reads: a block's last tuple and the bit set MdmAddToGenSet fills
// (gen is at 0x24 in the block, as sw_liveness.cpp has it).
struct tagBLOCK {
    char field_0[0x20];
    Tuple *last;            // 0x20
    unsigned long gen;      // 0x24
    char field_28[0xbc];    // the rest of the block is not read here
};

void __fastcall MdmAddToGenSet(Tuple *t, tagBLOCK *set);

static __forceinline bool IsBranchOpcode(unsigned op)
{
    return op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}

// @ 0x100b57d0 open 91% regalloc: the original keeps block->last in edx across the FindPrevLabelOrInstrBB call (its unit had a second copy of that helper) and holds 1 in edi; ours spills both
Tuple *__fastcall MscSWRestoreAtEndOfBlock(unsigned long reg, tagBLOCK *block)
{
    Tuple *last = block->last;
    Tuple *t = Tuple::FindPrevLabelOrInstrBB(last);
    if (!t)
        return last->prev;
    unsigned long one = 1;
    for (;;) {
        int skip = 1;
        if (t->kind == 0x11 && !t->field_3c) {
            unsigned op = t->opcode;
            if (op == 0x54d)
                skip = 0;
            else if (op > 0x5bb)
                skip = IsBranchOpcode(op);
        }
        if (!skip) {
            Tuple *next = t->src->next;
            unsigned isReg = (one << next->kind) & 6;
            if (!isReg || !next->sym->definition)
                return 0;
            tagBLOCK set;
            Tuple *p = next->sym->definition;
            set.gen = 0;
            Tuple *saved = p->prev;
            while (p->kind != KIND_BLOCK) {
                if (p->flags & TUPLE_IS_INSTR)
                    MdmAddToGenSet(p, &set);
                p = p->next;
                saved = p->prev;
            }
            unsigned bit = *(int *)(tls_8 + 0x113ec + reg * 0x64 + 0x2c) + (reg > 16 ? 16 : 0);
            if (set.gen & (one << bit))
                return t->prev;
            t = saved;
            continue;
        }
        unsigned keep = (one << t->kind) & 0xa0000;
        if (t->kind == 0xf || keep)
            t = t->prev;
        return t;
    }
}

// ---- optimize.obj ----

// @ 0x10126580 open 74% other: the tls_8+0x2871 name buffer, the $ and __imp_ prefixes and the pool copy are reconstructed; the symbol-kind adjustment chain is simplified
char *__fastcall symnames(tagSYMBOL *sym, char *name, int pool)
{
    char *base = tls_8;
    char *p = base + 0x2871;
    unsigned len = strlen(name);
    if ((unsigned)(len - (unsigned)base + (unsigned)p - 0x2869) > 0x1020)
        assert(g_10018870, 0xd21);
    strcpy_s(p, 0x101f, name);
    if (*name != '?') {
        unsigned flags = sym->flags;
        unsigned kind = sym->field_34;
        unsigned cls = flags & 0x1c;
        if (flags & 0x200000) {
            if (kind == 4) {
                if ((flags & 0xc) != 0xc) {
                    switch (cls) {
                    case 4: case 0x14: case 0x18:
                        *--p = '@';
                        break;
                    }
                }
            }
        } else if (kind == 3) {
            tagGLOBALSTATE *state = *(tagGLOBALSTATE **)(base + 0x848);
            if (!(state->flags_398 & 2)) {
                if (!sym->field_35)
                    *--p = '$';
                else
                    return 0;
            }
        } else if (kind == 4 && cls) {
            switch (cls) {
            case 4: case 0x14: case 0x18:
                *--p = '@';
                break;
            }
        }
        unsigned isImport = (sym->flags_3b >> 10) & 1;
        if (kind == 1 && isImport) {
            unsigned n = strlen(p);
            if ((unsigned)(n + (unsigned)(p - base) - 0x2869) > 0x1020)
                assert(g_10018870, 0xd79);
            memmove(p + 6, p, n + 1);
            *(unsigned *)p = *(unsigned *)g_10017754;
            *(unsigned short *)(p + 4) = *(unsigned short *)g_10017758;
        }
    }
    char *q = p;
    while (*q)
        q++;
    unsigned n = q - p;
    char *out = getmem(pool, n + 1);
    memcpy(out, p, n + 1);
    return out;
}
