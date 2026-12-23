// warn.obj: inserts the warning push/pop pragmas around the tuples that change
// the warning state.

class TupleType {
public:
    unsigned bits;
};

class Tuple {
public:
    void *vtable;                                       // 0x00
    Tuple *next;                                        // 0x04
    unsigned long opcode;                               // 0x08
    unsigned char kind, flags, field_e, condition;       // 0x0c
    TupleType type;                                     // 0x10
    int field_14;
    union { Tuple *prev; Tuple *ud_link; };              // 0x18
    union { void *block; unsigned operandFlags; void *region; };  // 0x1c
    unsigned short line, field_22;                       // 0x20
    union { int field_24; void *sym; };                  // 0x24
    int field_28;
    int field_2c;
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *marker;                                      // 0x1c
    Tuple *last;                                        // 0x20
};

struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};

struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;                                // 0x08
};

struct WarnTls {
    char gap_0[0x7bc];
    Tuple *freePragmas;                                 // 0x7bc
};

extern __declspec(thread) WarnTls tls_0;
#pragma warning(disable : 4483)
extern int __identifier("??_7PragmaTuple@@6B@")[];
extern unsigned char g_1009799c[];
extern void *g_10097984[];

char *__fastcall getmem(unsigned pool, unsigned size);
void *__fastcall memset(void *dst, int c, unsigned n);
Tuple *__fastcall MakePragma(unsigned long code);
void __fastcall InsertBefore(Tuple *where, Tuple *t);
void __fastcall InsertAfter(Tuple *where, Tuple *t);

static __forceinline Tuple *NewPragmaTuple(unsigned long opcode)
{
    Tuple *t = tls_0.freePragmas;
    if (t)
        tls_0.freePragmas = t->next;
    else
        t = (Tuple *)getmem(0, 0x30);
    memset(t, 0, 0x30);
    t->field_e |= 1;
    t->kind = 0x16;
    t->vtable = (void *)__identifier("??_7PragmaTuple@@6B@");
    t->line = 0;
    t->opcode = opcode;
    return t;
}

// @ 0x100977a0 open 24% partial: the tuple walk and the pragma-pair creation are sketched, but the switch over the 0x5a3..0x5ae pragma opcodes, the counter state machine and the inlined PragmaTuple free-list allocation are not reproduced faithfully yet
void __fastcall WrnInsertWarnPragmas(tagFUNC *func)
{
    Tuple *end = func->graph->last->last;
    Tuple *t = func->graph->first->marker->next;
    int pushCount = 0;
    int popCount = 0;
    int flag = 0;
    while (t != end) {
        Tuple *next = t->next;
        unsigned long opcode = t->opcode;
        if (opcode >= 0x5a3) {
            if (opcode - 0x5a3 <= 0xb) {
                switch (g_1009799c[opcode - 0x5a3]) {
                default:
                    break;
                case 1:
                    pushCount = 0;
                    break;
                case 2: {
                    Tuple *push = MakePragma(0x5a8);
                    InsertBefore(t, push);
                    Tuple *pop = MakePragma(0x5a7);
                    InsertAfter(t, pop);
                    break;
                }
                case 3:
                    pushCount++;
                    break;
                case 4:
                    popCount++;
                    break;
                case 5:
                    popCount = 0;
                    break;
                }
            }
        } else if (((1 << t->kind) & 0xa0000) || t->kind == 0x1a) {
            // warning-relevant tuple: the cold piece updates the counters
            if (t->field_28 != 0) {
                flag++;
            } else
                flag = 0;
        }
        t = next;
    }
}
