// WpaBUEnterTupList from wpabu.obj: walks a tuple list and records the definitions and uses of
// its temporary symbols (2005: c2/wpabu.c line 525).
#include "pool.h"

struct tagSSR;
struct tagSYM;
class Tuple;

enum WPA_PHASE {
    WPA_PHASE_0
};

class Tuple {
public:
    void *field_0;                  // 0x00
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    int type;                       // 0x10
    int field_14;                   // 0x14
    Tuple *prev;                    // 0x18
    void *block;                    // 0x1c
    int line;                       // 0x20
    union { tagSYM *sym; unsigned char size; };              // 0x24
    union { int field_28; tagSYM *reg; };                    // 0x28
    union { int field_2c; tagSYM *indirect; };               // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    int field_38;                   // 0x38
    int field_3c;                   // 0x3c
    int field_40;                   // 0x40
    int field_44;                   // 0x44
};

struct tagSSR {
    char field_0[4];
    int field_4;                    // 0x04
};

struct tagSYM {
    char field_0[8];
    unsigned char field_8;          // 0x08
    char field_9[3];
    tagSSR *field_c;                // 0x0c
};

void __fastcall WpaBUAddDef(tagSYM *, Tuple *);
void __fastcall WpaBUAddUse(tagSYM *, Tuple *);
void __fastcall WpaSetSymNoRestrict(tagSYM *, WPA_PHASE);
void __fastcall WpaBUMakeAsmConserv(Tuple *, WPA_PHASE);
Tuple *__fastcall EhFuncletTuples(Tuple *);

// @ 0x10099770 open 90%
void __fastcall WpaBUEnterTupList(Tuple *t, WPA_PHASE phase)
{
    for (; t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        switch (t->opcode) {
        case 0x555:
            for (Tuple *l = t->dst; l; l = l->next) {
                if (l->kind != 2)
                    continue;
                tagSYM *s = l->sym;
                if (s && s->field_c->field_4)
                    WpaSetSymNoRestrict(s, phase);
            }
            WpaBUMakeAsmConserv((Tuple *)t->field_3c, phase);
            break;
        case 0x579:
            WpaBUEnterTupList(EhFuncletTuples(t), phase);
            break;
        default:
            for (Tuple *l = t->dst; l; l = l->next) {
                if (l->kind != 2)
                    continue;
                tagSYM *s = l->sym;
                if (s->field_8 == 3)
                    WpaBUAddDef(s, t);
            }
            for (Tuple *l = t->src; l; l = l->next) {
                if (l->kind != 2)
                    continue;
                tagSYM *s = l->sym;
                if (s->field_8 == 3)
                    WpaBUAddUse(s, t);
            }
            break;
        }
    }
}
