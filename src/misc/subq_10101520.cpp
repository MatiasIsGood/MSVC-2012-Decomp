// build: /D_HAS_EXCEPTIONS=0
// @ 0x10101520 open 82% regalloc: the original keeps f in esi and the call-graph node in edi with the entry in stack slots, ours picks edi/ebx, and it sets up ecx for CanWriteRealValue where the original passes a dead one; the frame also lacks the 8-aligned cookie form.
// MscSetDeadParamMap: drops the dead formals of the entry tuple and gives each of
// them a user variable; also updates the function's dead parameter mask (misc.obj).
#include "pool.h"
#include <string>

class TupleType {
public:
    unsigned bits;
};
class Tuple {
public:
    void *field_0;                      // 0x00
    Tuple *next;                        // 0x04
    int opcode;                         // 0x08
    unsigned char kind;                 // 0x0c
    unsigned char flags, field_e, condition;
    TupleType type;                     // 0x10
    int field_14;                       // 0x14
    Tuple *prev;                        // 0x18
    void *block;                        // 0x1c
    int line;                           // 0x20
    void *sym;                          // 0x24
    int field_28, field_2c;              // 0x28, 0x2c
    Tuple *src, *dst;                    // 0x30, 0x34
    static Tuple *FindNext(Tuple *t, unsigned char kind);
};

struct tagSYM {
    int field_0;
    void *field_4;
    unsigned char kind;                 // 0x8
    unsigned char field_9, field_a, field_b;
    tagSYM *owner;                      // 0xc: the symbol's SSR
    tagSYM *equivNext;                  // 0x10
    int field_14;
    Tuple *def;
    int field_1c;
    int number;
    int field_24;
    int field_28, field_2c, field_30, field_34, field_38;
    Tuple *last;
};

struct tagSYMBOL {
    int field_0;
    char *name;                         // 0x4
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    unsigned field_20;                  // 0x20: flags
    char field_24[0xc];
    unsigned bits;                      // 0x30
    char field_34[0xc];
    unsigned char attr;                 // 0x3f
};

class BottomUpInformation {
public:
    unsigned get_deadParamMap();
    bool CanWriteRealValue();
};

struct tagCALLGRAPHNODE {
    char field_0[0x50];
    BottomUpInformation summary;        // 0x50
    char field_54[0x28];
    unsigned field_7c;                  // 0x7c
};

struct SSR_FUNC {
    char field_0[0x8d];
    unsigned char flags;                // 0x8d
};

struct tagBLOCK { char field_0[0x1c]; Tuple *first; };
struct tagFLOWGRAPH { tagBLOCK *first; tagBLOCK *last; };

struct tagFUNC {
    SSR_FUNC *entry;                    // 0x0
    tagSYMBOL *retSym;                  // 0x4
    tagFLOWGRAPH *graph;                // 0x8
    char field_c[4];
    tagSYM *field_10;                   // 0x10
};

bool CanWriteRealValue(BottomUpInformation *);
int WpaCodeGenParamIsConst(tagFUNC *, tagSYMBOL *, void **);
tagSYMBOL *dupsym(tagSYMBOL *);
unsigned newkey();
void SSSetKey(tagSYMBOL *, unsigned);
void SSSetBESym(tagSYMBOL *, tagSYMBOL *);
void symadd(tagSYMBOL *, int);
char *pstrdup(const char *);
tagSYM *SymMakeUserVar(tagSYMBOL *);
void ItfAddPasForTmpVar(tagSYM *);
extern char g_100186c8[];

void __fastcall MscSetDeadParamMap(tagFUNC *f)
{
    SSR_FUNC *e = f->entry;

    if (!(e->flags & 0x10))
        return;
    tagCALLGRAPHNODE *cg = *(tagCALLGRAPHNODE **)((char *)e + 0x58);
    if (!cg->summary.CanWriteRealValue())
        return;
    cg->field_7c = 0xffffffff;

    Tuple *entry = Tuple::FindNext(f->graph->first->first, 0x17);
    Tuple *p = (Tuple *)entry->field_2c;
    int idx = (f->retSym != 0) + 1;

    while (p) {
        tagSYM *base = (tagSYM *)p->sym;
        Tuple *nx = p->next;
        bool dead = false;

        tagSYM *ssr = (tagSYM *)base->owner;            // [eax + 0xc]
        if (idx == 0x20)
            return;
        if ((*(unsigned *)((char *)ssr->field_4 + 0x20) & 0x100) == 0)
            dead = true;
        else if (WpaCodeGenParamIsConst(f, (tagSYMBOL *)ssr, 0))
            dead = true;

        if (dead) {
            unsigned map = cg->summary.get_deadParamMap();
            map &= ~(1u << idx);
            if (cg->summary.CanWriteRealValue()) {
                cg->field_7c = map;
                tagSYMBOL *var = dupsym((tagSYMBOL *)ssr->field_4);
                SSSetKey(var, newkey());
                SSSetBESym(var, 0);
                symadd(var, 1);
                std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<8, char> >
                    name(var->name);
                name.append(g_100186c8);
                var->name = pstrdup(name.c_str());
                tagSYM *user = SymMakeUserVar(var);
                p->sym = user;
                ItfAddPasForTmpVar(user);
            }
        }

        ++idx;
        if (idx == 0x20)
            return;
        p = nx;
    }
}
