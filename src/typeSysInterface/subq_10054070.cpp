// @ 0x10054070 open 80% layout: the middle of the function differs
// TypeSystem::OverriddenOrInheritSet from typeSysInterface.obj.
// Walks the vftable entry of one type and marks the symbols it overrides.

typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];

struct tagBV;
struct tagSYMBOL;
struct tagSYM { int field_0; tagSYMBOL *fe; char pad_8[0x20]; unsigned long field_28; };
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit; // 0x00
    BitWord bits;           // 0x04
    tagSBV *next;           // 0x0c
};
#pragma pack(pop)
tagSBV *SbvGetOrAddNode(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);

template <int Pool, class T> class UTCPoolAllocator {
public:
    typedef T value_type;
    UTCPoolAllocator() {}
    template <class U> UTCPoolAllocator(const UTCPoolAllocator<Pool, U> &) {}
};

namespace std {
template <class T, class A> class vector {
public:
    T *_Myfirst, *_Mylast, *_Myend;
    unsigned size() const { return _Mylast - _Myfirst; }
    T &operator[](unsigned i) const { return _Myfirst[i]; }
    void push_back(const T &);
};
}

namespace TypeSystem {

struct Vftable;

struct VftableSym {
    tagSYMBOL *sym;  // 0x00
    VftableSym *next; // 0x04
};

struct Vftable {
    int field_0;
    std::vector<VftableSym *, UTCPoolAllocator<8, VftableSym *> > *field_4;
    int field_8;
    int field_c;
    void *field_10;
};

typedef std::vector<Vftable *, UTCPoolAllocator<8, Vftable *> > VftableVec;

void __fastcall OverriddenOrInheritSet(Vftable *vt, unsigned long idx, tagSYMBOL *sym,
    tagBV *bv, VftableVec *out1, tagBV *bv2)
{
    if (!vt->field_4)
        return;
    if (idx >= vt->field_4->size())
        return;

    Vftable *cur = vt;
    int flag = 0;
    int one = 0;

    VftableSym *e = (*vt->field_4)[idx];
    do {
        tagSYMBOL *s = e->sym;
        if (s != sym) {
            if (bv) {
                tagSBV *node = SbvGetOrAddNode(bv, ((tagSYM *)s)->field_28);
                node->bits |= BIT_masks[((tagSYM *)s)->field_28 & 0x3f];
                flag = 1;
            }
        }
        else {
            // the symbol is already in the list: walk the vftables hanging off
            // vt->field_10 and recurse into the ones that hold idx
            for (Vftable **p = *(Vftable ***)vt->field_10; ; ++p) {
                Vftable *cand = *p;
                if (!cand->field_4)
                    break;
                if (idx >= cand->field_4->size())
                    break;
                if (!(*cand->field_4)[idx]) {
                    one = 1;
                    break;
                }
                OverriddenOrInheritSet(cand, idx, sym, bv, out1, bv2);
            }
        }
        e = e->next;
    } while (e);

    if (bv2)
        SbvSetBit(bv2, *(unsigned long *)vt->field_8);
    else if (flag)
        out1->push_back(cur);
}

} // namespace TypeSystem



