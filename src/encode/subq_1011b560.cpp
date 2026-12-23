// @ 0x1011b560 open 71% regalloc: adapted from the 2005 reconstruction of the same function to the 2012 listing (kinds 0x16 entry / 0x17 align-or-seg / 0x1a label / 0x11 branch, opcodes 0x59c/0x59f, label fields at 0x18/0x35/0x37/0x47, size byte at Tuple+0x24, MdAdjustBranchLength/WvmMdAdjustBranchLength taking &t, AlignmentWins, CoffGetDataBuffer, TLS fields 0x123f4/0xdd08/0xdcf4 with __readfsdword(0x2c)); the jump L_8c of the 2005 source was rewritten as two copies of the changed check; c2 uses a 0x20 frame where the original has 0x2c, assigns registers differently, and does not rotate the fixpoint loop the same way; the profile's cold-block split is not reproduced
#include <intrin.h>

// Thread state fields this function reads, at the offsets the original code shows.
struct ThreadState {
    char pad_0[0xdcf4];
    int globoptFlag;            // 0xdcf4
    char pad_dcf8[0x10];
    int speed;                  // 0xdd08
    char pad_dd0c[0x46e8];
    int wvmFlag;                // 0x123f4
};
extern "C" unsigned long _tls_index;
static __forceinline ThreadState *Tls()
{
    return *(ThreadState **)((char *)__readfsdword(0x2c) + _tls_index * 4);
}

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe, DeferSymbolEmission;

class Tuple;
#pragma pack(push, 1)
// A segment/SSR entry: offset 0x18, class char 0x35, tuple 0x37, flags 0x47, segment 0xc.
struct tagSEG {
    char field_0[0xc];
    tagSEG *seg;                // 0xc
    int field_10;
    int field_14;
    int field_18;               // 0x18: offset
    char field_1c[0x19];
    char cls;                   // 0x35
    char field_36;
    Tuple *tup;                 // 0x37
    char field_3b[0xc];
    unsigned char flags;        // 0x47
};
#pragma pack(pop)
class Tuple {
public:
    void *vtable;               // 0
    Tuple *next;                // 4
    int opcode;                 // 8
    unsigned char kind;         // c
    unsigned char flags;        // d
    unsigned char field_e;
    unsigned char condition;
    unsigned type;             // 0x10
    unsigned short line;        // 0x20
    unsigned short field_22;
    struct tagSYM *sym;         // 0x24
    int field_28;               // 0x28
    int field_2c;               // 0x2c
    Tuple *src;                 // 0x30
    Tuple *dst;                 // 0x34
};
struct Entry {
    char field_0[0xc];
    tagSEG *seg;                // 0xc
};
struct BlockList {
    char field_0[0x1c];
    Tuple *first;               // 0x1c
};
struct FgGraph {
    BlockList *g;               // 0
};
struct tagFUNC {
    Entry *entry;               // 0
    char field_4[4];
    FgGraph *fg;                // 8
};

int __fastcall AlignmentWins(Tuple *, unsigned);
int __fastcall MdAdjustBranchLength(Tuple **, long, int, long, tagSEG *);
int __fastcall WvmMdAdjustBranchLength(Tuple **, long, int, long);
void *__fastcall CoffGetDataBuffer(tagFUNC *, int);

// Iterate the offsets, growing short branches that no longer reach; repeat while something changed.
void __fastcall EncLengthenBranches(tagFUNC *f)
{
    tagSEG *seg0 = f->entry->seg;
    unsigned off = 0;
    tagSEG *curSeg = 0;
    unsigned char pass = 0;

    do {
        int changed = 0;
        long adj = 0;
        Tuple *t;
        Tuple *next;

        ++pass;
        t = f->fg->g->first;
        if (t == 0)
            return;
        do {
            next = t->next;
            if (t->kind == 0x16) {
                tagSEG *sym = (tagSEG *)t->field_28;
                off = sym->field_18;
                curSeg = sym->seg;
            } else if (t->kind == 0x17) {
                if (t->opcode == 0x59c) {
                    unsigned al = (unsigned)t->field_28;
                    off = (off + al - 1) & ~(al - 1);
                } else if (t->opcode == 0x59f) {
                    curSeg = (tagSEG *)t->field_28;
                    if (DeferSymbolEmission.value)
                        off = 0;
                    else
                        off = curSeg->field_18;
                }
            } else {
                if (!(t->flags & 1)) {
                    if (t->kind == 0x1a) {
                        tagSEG *lbl = (tagSEG *)t->field_2c;
                        char cls = lbl->cls;
                        if ((cls == 'T' || cls == 'U') && Tls()->wvmFlag == 0)
                            curSeg = seg0;
                        if ((lbl->flags & 4) == 0 || Tls()->wvmFlag != 0 || Tls()->speed == 0 ||
                            Tls()->globoptFlag == 0 || FWvmSafe.value != 0 || (int)(off & 0x8000000f) < 1 ||
                            AlignmentWins(t, off) == 0 || curSeg != seg0) {
                            if (cls == 2 && next->opcode == 0x74 && (next->type & 0xfff) == 4) {
                                off = (off + 3) & ~3u;
                                if (off != (unsigned)lbl->field_18)
                                    changed = 1;
                            }
                        } else {
                            off = (off + 0xf) & ~0xfu;
                            if (off != (unsigned)lbl->field_18)
                                changed = 1;
                        }
                        lbl->field_18 = off;
                        *(unsigned char *)&lbl->tup->sym = pass;
                    }
                } else {
                    off += ((unsigned char *)&t->sym)[0];
                }
                if (t->kind == 0x11) {
                    long d;
                    if (Tls()->wvmFlag != 0)
                        d = WvmMdAdjustBranchLength(&t, off, pass, adj);
                    else
                        d = MdAdjustBranchLength(&t, off, pass, adj, curSeg);
                    adj += d;
                    off += d;
                    if (d != 0 && !changed)
                        changed = 1;
                }
            }
            t = next;
        } while (next != 0);
        if (!changed)
            return;
    } while (1);
}

