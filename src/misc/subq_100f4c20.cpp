// @ 0x100f4c20 open 65% frame: the original aligns the frame (and esp, -8 = frame align on) and spills the tls base and guard; the tail's TK_INDIR/TK_INTRINSIC/TK_DATAADDR object hunt is only approximated here, and the pending-initializer arg-list loop of the 2005 source is not reconstructed
// MscGlobalCtorPrePass from misc.obj: for a function that initializes this module's
// globals, build the pending-initializer arg list and remember the constructed object.
#include "tuple.h"

struct tagFUNC;
struct tagSYMLIST;

class rwlock {
public:
    void Release();
};
extern rwlock *global_symtab_lock;
class AutoReadLock {
    rwlock *lock;
    bool held;
public:
    AutoReadLock(rwlock *, char *, int);
    void release() { if (held) lock->Release(); }
};

struct SymTarget { char pad_0[0x20]; unsigned field_20; };
struct SymDef { char pad_0[4]; SymTarget *field_4; };
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[8];
    unsigned char field_8;   // 0x08
    char field_9[3];
    SymDef *field_c;         // 0x0c
    char field_10[0x2b];
    int field_3b;            // 0x3b
    char field_3f[5];
    unsigned field_44;       // 0x44
    char field_48[0x45];
    unsigned char field_8d;  // 0x8d
};
#pragma pack(pop)
struct tagSYMLIST {
    tagSYMLIST *next;        // 0x00
    tagSYMBOL *field_4;      // 0x04
};

class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled {
public:
    T value;
};
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> MscInitializerDummyFuncSymbol;
extern tagSYMLIST *g_103e8164;

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    tagSYMBOL *entry;        // 0x00
    char field_4[4];
    tagFLOWGRAPH *graph;     // 0x08
};

struct TlsBlock {
    char pad_0[0x3b8];
    void *field_3b8;         // 0x3b8
    char pad_3bc[0xf5f0 - 0x3bc];
    Tuple *field_f5f0;       // 0xf5f0
    Tuple *field_f5f4;       // 0xf5f4
};
extern "C" int _tls_index;
extern "C" unsigned long __readfsdword(unsigned long);
#define TLS ((TlsBlock *)((void **)__readfsdword(0x2c))[_tls_index])

tagSYMBOL *__fastcall FindInitializerSymbol(tagSYMBOL *sym, int remove);
int __fastcall MscInitializerOptsAreAllowed(tagFUNC *func);
void __fastcall SSMarkIsBottomUpSafe(tagSYMBOL *sym);
TupleType __fastcall p2type(unsigned, unsigned long, unsigned short, unsigned short);
Tuple *__fastcall MakeCodeAddr(unsigned long op, tagSYMBOL *sym);
Tuple *__fastcall MakeCall(unsigned long op, TupleType type, Tuple *dst, Tuple *callee, unsigned char cc,
                           void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
void __fastcall MscMergeFuncInterf(tagSYMBOL *sym, tagSYMBOL *other);
int __fastcall WpaTupIsCtorCall(Tuple *t);

void __fastcall MscGlobalCtorPrePass(tagFUNC *f)
{
    TLS->field_f5f4 = 0;
    AutoReadLock guard(global_symtab_lock, 0, 0);
    tagSYMBOL *init = FindInitializerSymbol(f->entry, 0);
    guard.release();
    if (!init)
        return;
    f->entry->field_8d |= 8;
    if (!MscInitializerOptsAreAllowed(f))
        return;

    SSMarkIsBottomUpSafe(MscInitializerDummyFuncSymbol.value);
    {
        tagSYMBOL *sym = MscInitializerDummyFuncSymbol.value;
        TupleType ty = p2type(sym->field_3b & 0x1f, sym->field_44, 0, 0);
        Tuple *addr = MakeCodeAddr(0x505, sym);
        Tuple *call = MakeCall(0x545, ty, 0, addr, 0, 0, 0);
        TLS->field_f5f0 = call;
    }
    {
        tagSYMLIST *entry = g_103e8164;
        if (entry) {
            MscMergeFuncInterf(MscInitializerDummyFuncSymbol.value, entry->field_4);
            g_103e8164 = entry->next;
            entry->next = (tagSYMLIST *)TLS->field_3b8;
            TLS->field_3b8 = entry;
        }
    }
    for (Tuple *t = f->graph->first->first; t; t = t->next) {
        switch (t->opcode) {
        case 0x50d: {
            Tuple *src = t->src;
            if (src->kind != 3)
                continue;
            tagSYMBOL *sym = (tagSYMBOL *)src->sym;
            if ((sym->field_8 == 8 || sym->field_8 == 7) && sym->field_c->field_4
                && (sym->field_c->field_4->field_20 & 0x4000)) {
                Tuple *use = Tuple::FindUse(t, 0);
                if (use && use->src->next == (Tuple *)sym && WpaTupIsCtorCall(use)) {
                    if (!TLS->field_f5f4)
                        TLS->field_f5f4 = (Tuple *)sym;
                }
            }
            break;
        }
        case 0x510:
        case 0x525: {
            Tuple *d = t->dst;
            Tuple *obj = 0;
            if (d->kind == 6) {
                // the managed-object path, cold
                obj = (Tuple *)d->sym;
            } else if (d->kind == 2) {
                obj = (Tuple *)d->sym;
            }
            if (obj && (((tagSYMBOL *)obj)->field_8 == 7 || ((tagSYMBOL *)obj)->field_8 == 8)) {
                if (((tagSYMBOL *)obj)->field_c->field_4 != 0
                    && (((tagSYMBOL *)obj)->field_c->field_4->field_20 & 0x4000)) {
                    if (TLS->field_f5f4 != (Tuple *)obj) {
                        TLS->field_f5f4 = 0;
                        return;
                    }
                }
            }
            break;
        }
        }
    }
}
