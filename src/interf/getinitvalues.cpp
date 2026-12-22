// Cache the transitive initializer references under the symbol-table lock.
#include "accessors.h"

CHECKED_READ(kind)

class rwlock {
public:
    void AcquireExclusive();
    void Release();
};
struct tagBV;
struct tagFUNC;
struct InitNode {
    unsigned kind;
    InitNode *next;
    int id;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char pad_0[0x20];
    unsigned char flags;
    char pad_21[7];
    unsigned bit;
    char pad_2c[8];
    unsigned char kind;
    char pad_35[2];
    InitNode *values;
};
#pragma pack(pop)
struct tagSYM {
    char pad_0[0xb];
    unsigned char flags;
};
struct State {
    char pad_8[0xdcc4];
    tagFUNC *func;
};
struct ThreadBlock {
    char pad_0[8];
    State state;
};
extern __declspec(thread) ThreadBlock tls_0;
extern rwlock *global_symtab_lock;
tagBV *__fastcall ItfFindInitValueRec(tagSYMBOL *sym);
tagBV *__fastcall ItfInsertInitValueRec(tagSYMBOL *sym);
tagSYMBOL *__fastcall SsrInitSymLookup(tagFUNC *func, tagSYMBOL *parent, int id);
tagSYM *__fastcall SSGetBESym(tagSYMBOL *sym);
unsigned char __fastcall SbvTestAndSetBit(tagBV *bv, unsigned long bit);
void __fastcall SbvOr(tagBV *dst, tagBV *src);

// @ 0x1012d2d0 open 90% regalloc: saved lock and symbol, traversal order and cold recursive union
tagBV *__fastcall ItfGetInitValues(tagSYMBOL *sym)
{
    rwlock *lock = global_symtab_lock;
    lock->AcquireExclusive();
    tagBV *bv = ItfFindInitValueRec(sym);
    if (!bv) {
        bv = ItfInsertInitValueRec(sym);
        InitNode *node = sym->values;
        if (node && Read_kind(node) == 0) {
            while ((node = node->next) != 0) {
                if (Read_kind(node) != 2)
                    continue;
                State *state = &tls_0.state;
                tagSYMBOL *found = SsrInitSymLookup(state->func, sym, node->id);
                if (Read_kind(found) == 1 && !SbvTestAndSetBit(bv, found->bit) &&
                    (found->flags & 0x80) && SSGetBESym(found) && (SSGetBESym(found)->flags & 0x80))
                    SbvOr(bv, ItfGetInitValues(found));
            }
        }
    }
    lock->Release();
    return bv;
}
