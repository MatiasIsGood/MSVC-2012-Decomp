// Removing a comparison whose result is already implied by a branch.
#include "globopt.h"
#include "accessors.h"

CHECKED_READ(dst)
CHECKED_READ(kind)

extern __declspec(thread) unsigned char tls[0xe000];
extern int tls_index;

void RemoveFromCondSetterList(Tuple *t, Tuple *list);
void GoptRemove(Tuple *t);
void GoptDeleteFlowArc(void *a, void *b, int c);
unsigned MapOpcode(unsigned op);
void RemoveSrc(Tuple *t, Tuple *src);
Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *a,
                 void (__fastcall *insert)(Tuple *, Tuple *), Tuple *b);
void HshEnterAssign(Tuple *t, unsigned char a);
void PogoTupCondToUncondBranch(Tuple *t, int flag);
Tuple *FindPrev(Tuple *t, unsigned char kind);
void SymSetSyDef(tagSYM *sym, Tuple *t);

// @ 0x10156da0 open 90% layout: the original moves the branch-conversion and symbol-definition paths into the cold area; this build keeps them inline and allocates the temporaries in different registers
Tuple *__fastcall GoptRemoveRedundantCmp(Tuple *a, Tuple *b, Tuple *c, tagBLOCK *blk, tagFUNC *fn, int cond)
{
    if (Read_kind(b) == 0x11) {
        unsigned char *p = tls + 0x1073c;
        if (*(int *)p) {
            PogoTupCondToUncondBranch(b, cond);
        } else {
            RemoveFromCondSetterList(a, b);
            GoptRemove(a);
            if (!cond) {
                Tuple *d = Read_dst(b);
                void *sym = d ? d->sym : 0;
                void *name = sym ? *(void **)((char *)sym + 0x37) : 0;
                Tuple *u = name ? *(Tuple **)((char *)name + 0x28) : 0;
                if (!u) {
                    u = FindPrev(name ? (Tuple *)name : b, 0x19);
                    u = u ? *(Tuple **)((char *)u + 0x28) : 0;
                }
                if (u) {
                    if (*(Tuple **)(tls + 0xde40) == b) {
                        *(Tuple **)(tls + 0xde40) = b->next;
                        GoptRemove(b);
                        GoptDeleteFlowArc(blk, fn, 0);
                        return 0;
                    }
                    unsigned op = MapOpcode(0x547);
                    b->opcode = op;
                    RemoveSrc(b, c);
                    b->flags &= 0xe0;
                }
            }
        }
    } else {
        if (!cond) {
            Tuple *s = b->src;
            Tuple *p = s ? *(Tuple **)((char *)s + 4) : 0;
            p = p ? *(Tuple **)((char *)p + 4) : 0;
            Tuple *r = MakeUnary(0x510, b->type, p, Tuple::InsertAfter, b);
            HshEnterAssign(r, 1);
            int bits = 1 << Read_kind(Read_dst(r));
            if (bits & 6) {
                Tuple *def = *(Tuple **)((char *)Read_dst(r)->sym + 0x18);
                if (!def) {
                    GoptRemove(a);
                    GoptRemove(b);
                    *(Tuple **)(tls + 0xde40) = r->next;
                } else if (*(int *)((char *)def->sym + 0x10) == 0) {
                    def->sym->field_18 = (tagSYM *)r;
                } else {
                    SymSetSyDef(Read_dst(r)->sym, r);
                }
            }
        }
    }
    return a;
}
