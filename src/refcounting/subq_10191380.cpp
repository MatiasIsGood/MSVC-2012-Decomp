// @ 0x10191380 open 71%
// RefCounting::GetLifetimeFromPushState from refcounting.obj: the lifetime of the
// operand a push-state tuple pushes, using the funclet's tuple list.

#include "pool.h"
#include <map>

class Tuple;

struct tagSYM {
    char field_0[8];
    unsigned char kind;             // +0x08
    char field_9[11];
    int lifetime;                   // +0x14
};

struct tagSYMBOL {
    char field_0[0x34];
    unsigned char field_34;         // +0x34
    char field_35[0x1b];
    unsigned field_50;              // +0x50
};

struct RefLifetimeInfo {
    Tuple *operand;                 // +0x00
    bool field_4;                   // +0x04
    bool merged;                    // +0x05
    char field_6[0xe];
    struct PushState *states;       // +0x14
    bool notMerged;                 // +0x18
    char field_19[3];
    int field_1c;
    void *sources;
};

typedef UTCPoolAllocator<8, std::pair<int, RefLifetimeInfo *> > LifetimeAllocator;
typedef std::map<int, RefLifetimeInfo *, std::less<int>, LifetimeAllocator> LifetimeMap;
template<> RefLifetimeInfo *&LifetimeMap::operator[](const int &);

class TupleType {
public:
    unsigned bits;
};

class Tuple {
public:
    void *vtable;                   // +0x00
    Tuple *next;                    // +0x04
    int opcode;                     // +0x08
    unsigned char kind;             // +0x0c
    unsigned char flags;            // +0x0d
    unsigned char field_e;          // +0x0e
    unsigned char condition;        // +0x0f
    TupleType type;                 // +0x10
    int field_14;                   // +0x14
    Tuple *prev;                    // +0x18
    void *block;                    // +0x1c
    unsigned short line;            // +0x20
    unsigned short field_22;        // +0x22
    union { int field_24; tagSYM *sym; };            // +0x24
    int field_28;                   // +0x28
    int field_2c;                   // +0x2c
    Tuple *src;                     // +0x30
    Tuple *dst;                     // +0x34
    int field_38;                   // +0x38
    union { int field_3c; void *clause; };           // +0x3c

    static tagSYMBOL *GetCallFeSym(Tuple *t);
};

struct Clause {
    void *handler;                  // +0x00
    struct Funclet {
        char field_0[0x34];
        void *function;             // +0x34
    } *funclet;                     // +0x04
    char field_8[8];
    void *tryInfo;
};

Tuple *EhFuncletTuples(Tuple *t);

class RefCounting {
private:
    int GetLifetimeFromPushState(Tuple *);
protected:
    LifetimeMap lifetimes;
};

int RefCounting::GetLifetimeFromPushState(Tuple *t)
{
    Clause *clause = (Clause *)t->clause;
    Tuple *tup = (Tuple *)clause->handler;
    if (clause->funclet && clause->funclet->function)
        tup = EhFuncletTuples(t);
    if (!tup)
        return 0;
    for (;;) {
        if (tup->flags & 1)
            break;
        tup = tup->next;
        if (!tup)
            return 0;
    }
    for (; tup; tup = tup->next) {
        for (Tuple *op = tup->src; op; op = op->next) {
            if (!((1u << op->kind) & 0xe))
                continue;
            tagSYM *sym = op->sym;
            if (sym->kind == 2 || !sym->lifetime)
                continue;
            int lifetime = sym->lifetime;
            RefLifetimeInfo *info = lifetimes[lifetime];
            bool merged = false;
            for (Tuple *scan = tup; scan; scan = scan->next) {
                if (!(scan->flags & 1))
                    continue;
                if (scan->kind == 0xe) {
                    tagSYMBOL *callee = Tuple::GetCallFeSym(scan);
                    if (callee && callee->field_34 == 4 && (callee->field_50 & 0x7f) == 6 && !merged) {
                        merged = true;
                        continue;
                    }
                }
                int pass = 0;
                Tuple *leaf = scan->dst;
                for (;;) {
                    while (leaf) {
                        if (((1u << leaf->kind) & 0xe) && leaf->sym->kind != 2 && leaf->sym->lifetime) {
                            if (leaf->sym->lifetime != lifetime) {
                                info->field_4 = true;
                                return 0;
                            }
                        }
                        leaf = leaf->next;
                    }
                    if (pass++)
                        break;
                    leaf = scan->src;
                }
            }
            return ((1u << op->kind) & 0xe) ? op->sym->lifetime : 0;
        }
    }
    return 0;
}
