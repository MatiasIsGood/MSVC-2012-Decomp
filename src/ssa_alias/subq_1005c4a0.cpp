// ssa_alias.obj: push the definitions among instr's destinations into the rename stack.
// Logic from the 2005 reference (MSVC-2005-Decomp/c2/ssa_alias.c:1429); names and layouts are
// the 2012 ones read off this object and src/ssa_alias/ssa.h.
#include "ssa.h"

enum { SSA_DEF = 2 };

extern __declspec(thread) tagSYM **tls_11488;           // rval defno -> symbol
extern __declspec(thread) int tls_114b8;
extern __declspec(thread) int tls_114a8;
extern __declspec(thread) unsigned tls_114dc;
extern __declspec(thread) void *tls_1146c;

int __fastcall SsaOptIsAliasedRenameCandidate(Tuple *);
tagOPTRENAME *__fastcall SsaOptPushDefRename(Tuple *, SSA_CONTEXT, Tuple *, int, tagBLOCK *);
int __fastcall SsaOptMaintainAssociateSet(Tuple *, int, Tuple *, int, tagBLOCK *);
tagBV *__fastcall SsaObtainStackAndBv(tagBLOCK *, Tuple *, tagBV **);
tagBV *__fastcall SbvAlloc(tagBV *);
void __fastcall set_ssa_DefNo(Tuple *, int);
void __fastcall SsaRealloc(int, int);
void *__fastcall GetPool();

static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
static __forceinline int IsPhysReg(Tuple *t)
{
    return t->kind == 1 && t->field_28 && ((tagSYM *)t->field_28)->kind == 1;
}
static __forceinline int SsaLeafIsUnaliased(Tuple *l)
{
    if (NoCodeGenPass.value)
        return l->kind == 1 || (l->kind == 6 && (((tagSYM *)l->field_24)->field_a & 4));
    if (l->kind == 1)
        return !(((tagSYM *)l->field_28)->kind == 1);
    if (l->kind == 6) {
        tagSYM *s = (tagSYM *)l->field_24;
        return s->field_c == 0 &&
            (s->kind == 3 || s->kind == 4 || s->kind == 5 || s->kind == 6) &&
            (!(s->field_9 & 2) || !(s->field_a & 0x80));
    }
    return 0;
}

// @ 0x1005c4a0 open 26% inline: the 2012 build inlines the SSA rename helpers (pool allocation, associate-set maintenance, bit-vector insert) into this function; this port of the 2005 body keeps them as the 2005 shape, so most of the 1115-byte hot original is not reproduced
void __fastcall SsaGoptRenameLvals(tagBLOCK *blk, Tuple *instr, SSACLASS flag)
{
    Tuple *l = instr->dst;

    if (flag == SSACLASS_1) {
        for (; l != 0; l = l->next) {
            if (!SsaLeafIsUnaliased(l))
                continue;
            if (l->kind == 1 && !SsaOptIsAliasedRenameCandidate(l))
                continue;
            SsaOptPushDefRename(l, (SSA_CONTEXT)SSA_DEF, instr, (int)tls_11488[(unsigned)l->field_14 >> 2], blk);
        }
    } else if (flag == (SSACLASS)3) {
        for (; l != 0; l = l->next) {
            unsigned bit = 1u << l->kind;
            if ((bit & 6) == 0 || ((tagSYM *)l->field_24)->field_18 == 0 || l->kind == 1) {
                if ((bit & 6) == 0 && (bit & 0x60) == 0) {
                    if (l->kind == 2) {
                        SsaOptPushDefRename(l, (SSA_CONTEXT)SSA_DEF, instr, (int)l->field_14, blk);
                        return;
                    }
                } else {
                    SsaOptPushDefRename(l, (SSA_CONTEXT)SSA_DEF, instr, (int)tls_11488[(unsigned)l->field_14 >> 2], blk);
                }
            }
        }
    }
}
