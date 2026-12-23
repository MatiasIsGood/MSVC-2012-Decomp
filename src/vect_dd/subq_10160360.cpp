// @ 0x10160360 open 85% regalloc: the whole body is reconstructed (private static fastcall, 3 Tuple* args; map<pair<unsigned long,__int64>,Tuple*> lookup at loop->field_3c->refs with find/end/insert, then ChangeSDSUtoSDMU/SduMoveTreeBefore/Copy/set_ssa_DefNo, else FindUse/ReplaceSrc/SsaAddAllUses/SduRemoveTree, then the recursive scan over def->src with mask 6); c2 keeps def in edi and loop in esi where the original has def in ebx and loop in edi, and the frame is 0x3c vs 0x40; the profile's cold-block placement (kind != 7 path) is not reproduced
#include "tuple.h"
#include "pool.h"
#include <utility>

struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[0xf];
    Tuple *definition;      // 0x18
    char field_1c[4];
    unsigned field_20;      // 0x20
};
struct tagBLOCK {
    char field_0[0xac];
    Tuple *loop;            // 0xac
};
struct VectRecord {
    char field_0[0xdc];
    void *refs;             // 0xdc: sorted map of references
};

namespace std {
template<class K, class V, class C, class A, bool M> class _Tmap_traits {
public:
    typedef K key_type;
    typedef V mapped_type;
    typedef pair<const K, V> value_type;
};
template<class T> class _Tree_simple_types {};
template<class T> class _Tree_val {};
template<class T> class _Tree_iterator {
public:
    bool operator==(const _Tree_iterator &) const;
};
template<class Traits> class _Tree {
public:
    typedef typename Traits::key_type key_type;
    typedef _Tree_iterator<_Tree_val<_Tree_simple_types<typename Traits::value_type> > > iterator;
    iterator find(const key_type &);
    iterator end();
    pair<iterator, bool> insert(const typename Traits::value_type &);
};
template<class K, class V, class C, class A> class map : public _Tree<_Tmap_traits<K, V, C, A, false> > {};
template<class T> struct less;
}

typedef std::map<std::pair<unsigned long, __int64>, Tuple *, std::less<std::pair<unsigned long, __int64> >,
                 UTCPoolAllocator<33, std::pair<const std::pair<unsigned long, __int64>, Tuple *> > > RefMap;

template<int Pool, class T> T *Allocate();

bool VECT_IsInvariantStructAccess(Tuple *, Tuple *);
bool VECT_ControlDependenceDistributable(Tuple *, struct tagBLOCK *);
void SduMoveTreeBefore(Tuple *, Tuple *);
void SsaRemoveAllUses(Tuple *);
void SsaAddAllUses(Tuple *);
void SduRemoveTree(Tuple *);

class DataDependence {
    static bool DD_HoistStructAccessesInAddressExpressions(Tuple *, Tuple *, Tuple *);
};

bool DataDependence::DD_HoistStructAccessesInAddressExpressions(Tuple *loop, Tuple *stmt, Tuple *def)
{
    if (def->opcode == 0x512) {
        if (def->field_14 == (int)(size_t)stmt && VECT_IsInvariantStructAccess(def, loop)) {
            VectRecord *record = (VectRecord *)loop->field_3c;
            if (!record->refs)
                record->refs = Allocate<33, RefMap>();
            RefMap *refs = (RefMap *)record->refs;
            Tuple *t = def->src->src->sym->definition->src;
            Tuple *n = t->next;
            Tuple *v1, *v2;
            tagSYM *keySym;
            if (n->kind == 7) {
                v1 = (Tuple *)n->field_28;
                v2 = (Tuple *)n->field_2c;
                keySym = t->sym;
            } else {
                v1 = (Tuple *)t->field_28;
                v2 = (Tuple *)t->field_2c;
                keySym = n->sym;
            }
            std::pair<unsigned long, __int64> key(keySym->field_20, ((__int64)(int)v2 << 32) | (unsigned)v1);
            RefMap::iterator it = refs->find(key);
            if (it == refs->end()) {
                Tuple *use = Tuple::FindUse(def, &stmt);
                SsaRemoveAllUses(use);
                Tuple::ReplaceSrc(use, stmt, n);
                SsaAddAllUses(use);
                SsaRemoveAllUses(def);
                SduRemoveTree(def);
            } else {
                tagBLOCK *block = Tuple::FindBlock(def);
                if (VECT_ControlDependenceDistributable(loop, block)) {
                    Tuple::ChangeSDSUtoSDMU(def);
                    SduMoveTreeBefore(((tagBLOCK *)loop->field_3c)->loop, def);
                    Tuple *copy = Tuple::Copy(def->dst, 0);
                    copy->field_14 &= ~3;
                    copy->set_ssa_DefNo(0);
                    copy->prev = def->dst;
                    refs->insert(std::make_pair(key, copy));
                    def->field_14 = 0;
                    return true;
                }
                return false;
            }
        }
    }
    bool result = false;
    for (Tuple *t = def->src; t; t = t->next)
        if (((1 << t->kind) & 6) && t->sym->definition)
            result |= DD_HoistStructAccessesInAddressExpressions(loop, stmt, t->sym->definition);
    return result;
}
