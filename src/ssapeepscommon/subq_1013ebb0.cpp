// @ 0x1013ebb0 open 38%
// SSA peephole cleanup: walk each block with the incoming per-register definitions, rewrite redundant
// loads / copies / constants, then update the definitions the instruction changes (ssapeepscommon.obj).
struct tagFUNC;
struct tagBLOCK;
struct tagSYM {
    char pad_00[0x10];
    tagSYM *base;     // +0x10
    char pad_14[0x14];
    unsigned key;     // +0x28
};

class Tuple {
public:
    void *vtable;             // +0
    Tuple *next;              // +4
    int opcode;               // +8
    unsigned char kind;       // +c
    unsigned char flags;      // +d
    unsigned char field_e;    // +e
    unsigned char condition;  // +f
    int f10;                  // +10
    int f14;                  // +14
    Tuple *prev;              // +18
    int f1c;                  // +1c
    int f20;                  // +20
    int f24;                  // +24
    int f28;                  // +28
    int f2c;                  // +2c
    Tuple *src;               // +30
    Tuple *dst;               // +34
};

struct tagBLOCK {
    tagBLOCK *next;           // +0
    char pad_04[0xc];
    int number;               // +0x10
    char pad_14[8];
    Tuple *first;             // +0x1c
    Tuple *end;               // +0x20
};

struct tagGRAPH {
    tagBLOCK *first;          // +0
    tagBLOCK *last;           // +4
};

struct tagFLOWGRAPH {
    tagGRAPH g;               // +0
};

struct tagFUNC {
    void *symbol;             // +0
    int field_4;              // +4
    tagFLOWGRAPH *graph;      // +8
};

extern unsigned CleanSsaIn[16][0x4000];
extern unsigned RegnumToCleanSsaIndex[];
extern tagSYM RegSym[];
extern int tls_index;

int __fastcall CleanSsaMdIsRedundantLoad(Tuple *, tagBLOCK *, unsigned *);
int __fastcall CleanSsaMdSubstConst(Tuple *, tagBLOCK *, Tuple *, unsigned *);
int __fastcall CleanSsaMdSubstMem(Tuple *, tagBLOCK *, Tuple *, unsigned *);
int __fastcall CsTracked(unsigned);
unsigned __fastcall SbvNextEx(void *, void *);

void __fastcall CleanSsaOpt(tagFUNC *f)
{
    tagBLOCK *g;

    for (g = f->graph->g.first; g != 0; g = g->next) {
        unsigned in[16];
        Tuple *t;
        int i;

        for (i = 0; i < 16; i++)
            in[i] = CleanSsaIn[i][g->number];
        for (t = g->first->next; t != g->end; t = t->next) {
            Tuple *p;
            if (!(t->flags & 1))
                continue;
            switch (t->opcode) {
            case 0x2a2: case 0x2a3: case 0x2b7: case 0x2b8:
                break;
            default:
                if (!CleanSsaMdIsRedundantLoad(t, g, in)) {
                    for (p = t->src; p != 0; p = p->next) {
                        int r;
                        if (p->kind == 7)
                            r = CleanSsaMdSubstConst(t, g, p, in);
                        else if (p->kind == 5 && !(p->flags & 0x40))
                            r = CleanSsaMdSubstMem(t, g, p, in);
                        else
                            continue;
                        if (r)
                            break;
                    }
                }
            }
            if ((t->kind == 0x14 && t->opcode != 0x2d9) || t->opcode == 0x2c1) {
                for (i = 0; i < 16; i++)
                    in[i] = 0xffffffff;
            } else {
                for (p = t->dst; p != 0; p = p->next) {
                    unsigned rn;
                    if (p->kind == 4) {
                        tagSYM *r = (tagSYM *)p->f24;
                        if (r->base != 0 && CsTracked(rn = r->base->key)) {
                            if (p->f1c == 0)
                                in[RegnumToCleanSsaIndex[rn]] = 0xffffffff;
                            else
                                in[RegnumToCleanSsaIndex[rn]] = (unsigned)p->f1c >> 2;
                        }
                    } else if (p->kind == 6) {
                        void *rs = (void *)p->f24;
                        unsigned r;
                        for (r = SbvNextEx(rs, 0); r != 0xffffffff; r = SbvNextEx(rs, 0)) {
                            unsigned rb = RegSym[r].base->key;
                            if (CsTracked(rb))
                                in[RegnumToCleanSsaIndex[rb]] = 0xffffffff;
                        }
                    }
                }
            }
        }
    }
}


