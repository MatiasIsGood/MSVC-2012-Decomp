// misc.obj: MscCxxGetSDMUSrc; ehexcept.obj: EhGenFunclet; mod.obj: ModMarkSymAsReferenced.
#include "mod.h"
#include "tuple.h"

// The symbol as this code reads it (the offsets of src/include/internal.h, whose field_18 is an int).
struct tagSYM {
    int field_0;
    int field_4;
    union { int field_8; unsigned char byte_8; };
    int field_c;
    int field_10;
    int field_14;
    Tuple *field_18;                    // heads a list of tuples
};

Tuple *__fastcall SduReplicateDeftree(Tuple *def, Tuple *src, Tuple **first, Tuple **last);

// @ 0x101a4350 open 89% regalloc: the original keeps 0 in esi and reloads field_18 where ours caches it, and uses and/mask where ours tests the low byte
Tuple *__fastcall MscCxxGetSDMUSrc(Tuple *t, Tuple *where)
{
    if (t->kind == 6) {
        Tuple *u = t->src;
        if (!u || (((1u << u->kind) & 6) && u->sym->field_18)) {
            Tuple *v = t->dst;
            if (!v || (((1u << v->kind) & 6) && v->sym->field_18)) {
                Tuple *tmp = Tuple::MakeTmpVar(t->type);
                Tuple::MakeUnary(0x510, t->type, tmp, t, Tuple::InsertBefore, where);
                return tmp;
            }
        }
    }
    if (((1u << t->kind) & 6) && t->sym->field_18) {
        Tuple *first, *last;
        Tuple *src = t->sym->field_18;
        Tuple *def = src->dst;
        Tuple *copy = SduReplicateDeftree(def, src, &first, &last);
        if (((1u << copy->kind) & 6) && copy->sym->byte_8 == 3 && !copy->sym->field_18
            && first == last && first->opcode == 0x510) {
            Tuple::InsertListAfter(src, first, 0);
            return copy;
        }
        Tuple::FreeList(first);
        return 0;
    }
    return t;
}

// ---------------------------------------------------------------------------------------------------
// ehexcept.obj: EhGenFunclet

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled {
public:
    T value;
    __forceinline operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

// The thread's block of compiler state (only what this function reads), at offset 0 of the block.
struct EhThreadState {
    char pad_0[0xdcb0];
    int field_dcb0;                     // 0xdcb0
    char pad_dcb4[0xdcbc - 0xdcb4];
    int field_dcbc;                     // 0xdcbc
    char pad_dcc0[0xdcf4 - 0xdcc0];
    int field_dcf4;                     // 0xdcf4
    char pad_dcf8[0xdd00 - 0xdcf8];
    int field_dd00;                     // 0xdd00
    char pad_dd04[0xdd44 - 0xdd04];
    int field_dd44;                     // 0xdd44
    char pad_dd48[0x123f4 - 0xdd48];
    int field_123f4;                    // 0x123f4
};
extern "C" int __tls_index;
extern "C" unsigned long __readfsdword(unsigned long);
#pragma intrinsic(__readfsdword)

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                       // 0x1c
};
struct tagBLOCKS {
    tagBLOCK *head;
};
struct tagFUNC {
    char field_0[8];
    tagBLOCKS *blocks;                  // 0x08
    char field_c[0xe4 - 0xc];
    unsigned field_e4;                  // 0xe4
};

// What t->field_3c points at: two owners, each with a function at 0x30/0x34.
struct EhOwner {
    char field_0[0x30];
    tagFUNC *field_30;
    tagFUNC *field_34;
};
struct EhChain {
    EhOwner *field_0;
    EhOwner *field_4;
};

int __fastcall EhMdGenFunclet(Tuple *t);
void __fastcall MscSetSkipLinenumber(tagFUNC *func);
void __fastcall MscRemoveDeadArguments(tagFUNC *func);
void __fastcall MscConvertVolatileOps(tagFUNC *func);
void __fastcall WvmFuncInit(tagFUNC *func);
void __fastcall WvmCanon(tagFUNC *func);
void __fastcall WvmTypeTmps(tagFUNC *func);
void __fastcall WvmLower(tagFUNC *func);
void __fastcall WvmCalculateStackLevels(tagFUNC *func);
void __fastcall Lower(tagFUNC *func);
void __fastcall EhgColor(tagFUNC *func);
void __fastcall FgDoLateFlowOpts(tagFUNC *func, int merge);
void __fastcall LoFinalLower(tagFUNC *func);

// @ 0x100988b0 open 90% regalloc: saved tls_dd44 goes to ebx and 0 to eax in the original, ours swaps them; its cold Lower path is inline here
int __fastcall EhGenFunclet(Tuple *t)
{
    EhThreadState *tls = (EhThreadState *)((void **)__readfsdword(0x2c))[__tls_index];
    if (tls->field_123f4 == 0) {
        int saved = tls->field_dd44;
        int result = EhMdGenFunclet(t);
        tls->field_dd44 = saved;
        return result;
    }
    tagFUNC *func;
    if (t->opcode == 0x57e) {
        func = ((EhChain *)t->field_3c)->field_0->field_30;
        MscSetSkipLinenumber(func);
        Tuple::SetLinenumbers(func->blocks->head->first, 0);
    } else {
        tls->field_dcb0 = 0;
        tls->field_dcbc = 0;
        func = ((EhChain *)t->field_3c)->field_4->field_34;
        if (func->field_e4 & 0x100000)
            return 0;
        func->field_e4 |= 0x100000;
        func = ((EhChain *)t->field_3c)->field_4->field_34;
    }
    if (!NoCodeGenPass)
        MscRemoveDeadArguments(func);
    int saved = tls->field_dd44;
    MscConvertVolatileOps(func);
    tls->field_dd44 = 1;
    if (tls->field_123f4) {
        WvmFuncInit(func);
        WvmCanon(func);
        WvmTypeTmps(func);
        WvmLower(func);
        if (!NoCodeGenPass)
            WvmCalculateStackLevels(func);
    } else if (!NoCodeGenPass) {
        int old = tls->field_dcf4 && !FWvmSafe;
        tls->field_dd00 = 1;
        tls->field_dcf4 = 0;
        Lower(func);
        tls->field_dd00 = !old;
        tls->field_dcf4 = old;
        EhgColor(func);
        FgDoLateFlowOpts(func, 0);
        LoFinalLower(func);
    }
    tls->field_dd44 = saved;
    return 1;
}

// ---------------------------------------------------------------------------------------------------
// mod.obj: ModMarkSymAsReferenced

class ValidateNoWorkerAccess;
struct tagSYMKEYLIST;
struct tagSYMLISTOFKEYS {
    tagSYMLISTOFKEYS *next;              // 0x00
    tagSYMKEYLIST *keys;                // 0x04
    tagSYMBOL *symbol;                  // 0x08
};
extern AccessControlled<tagSYMLISTOFKEYS *, ValidateNoWorkerAccess> InitRefList;

int __fastcall to_be_emitted(tagSYMBOL *sym, int flag);
int __fastcall SSMarkIsInstantiate(tagSYMBOL *sym);
void __fastcall ModMarkExtEntryReferenced(tagSYMBOL *sym, int flag);
void __fastcall ModMarkSymKeyListAsReferenced(tagSYMKEYLIST *keys);
void __fastcall ModMarkWeakEntryReferenced(tagSYMBOL *sym, int flag);

// @ 0x10116340 open 79% regalloc: saves are shrink-wrapped and 0x8000 takes ebx where the original keeps 1 in ebx; its 8-aligned frame is not reproduced
int __fastcall ModMarkSymAsReferenced(tagSYMBOL *sym, int flag)
{
    if (sym->kind == 4) {
        if ((sym->typeInfo & 0x10000) && !(sym->flags36 & 1)) {
            ModMarkWeakEntryReferenced(sym, 1);
        } else if ((sym->typeInfo & 0x1e0) == 0x80) {
            tagSYMBOL *p = 0;
            if (sym->managed.globalRef54)
                p = sym->managed.globalRef54->definition;
            to_be_emitted(sym, (sym->flags36 >> 5) & 1);
            if (p && (p->typeInfo & 0x8000) && !(p->typeInfo & 0x20000) && (sym->typeInfo & 0x80000))
                sym = p;
        }
        if ((sym->typeInfo & 0x8000) && !(sym->flags5c & 0x20)) {
            to_be_emitted(sym, (sym->flags36 >> 5) & 1);
            if (!(sym->typeInfo & 0x400) || (sym->typeInfo & 0x800))
                SSMarkIsInstantiate(sym);
            ModMarkExtEntryReferenced(sym, 0);
        }
        return 1;
    }
    if (sym->kind == 1) {
        if ((sym->flags & 0x20) && !(sym->flags & 0x40)) {
            sym->flags |= 0x40;
            if (sym->flags & 0x80) {
                for (tagSYMLISTOFKEYS *p = InitRefList; p; p = p->next)
                    if (p->symbol == sym) {
                        ModMarkSymKeyListAsReferenced(p->keys);
                        break;
                    }
            }
        } else if ((sym->typeInfo & 0x1e0) == 0x40) {
            to_be_emitted(sym, (sym->flags36 >> 5) & 1);
            return 1;
        } else {
            return 0;
        }
    }
    return 1;
}
