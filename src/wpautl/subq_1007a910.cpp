// @ 0x1007a910 open 74% regalloc: the 2005 body is in the 2005 tree (wpautl.c 10c03610); reproduced with the 2012 shapes from src/wpautl/wpagetssarangeinfo.cpp (IsFixedReg via RegAttrib bit 4, DefNumber = field_14>>2, WPA_REGSYMKINDS 0x66) and the 2012 twist that the constant table is the second parameter, FCONST is gated by FPMOperationIsAllowed(0x14) and the phi/arg/assign/paren opcodes are 0x529 and 0x50d/0x510/0x517; the original keeps t in [ebp-0x10], dst number in esi and a 0x18 frame where this build makes two push ecx slots

struct tagSYMBOL;
struct s_realt;
struct tagSYMLINK { int field_0; int field_4; int field_8; void *field_c; int field_10; };
struct tagSYM {
    int type;                      // 0x00
    int field_4;                   // 0x04  the front-end symbol (ssr)
    unsigned char kind;            // 0x08
    unsigned char field_9, field_a, field_b;
    union { tagSYMLINK *owner; tagSYM *first; };   // 0x0c
    int field_10;                  // 0x10
    int field_14;                  // 0x14
    void *def;                     // 0x18
    int field_1c;                  // 0x1c
    int number;                    // 0x20
    int field_24;                  // 0x24
    int field_28;                  // 0x28
};
class Tuple {
public:
    void *field_0;                 // 0x00
    Tuple *next;                   // 0x04
    int opcode;                    // 0x08
    unsigned char kind;            // 0x0c
    unsigned char flags;           // 0x0d
    unsigned char field_e;         // 0x0e
    unsigned char condition;       // 0x0f
    unsigned type;                 // 0x10
    int field_14;                  // 0x14  SSA number << 2
    Tuple *prev;                   // 0x18
    void *block;                   // 0x1c
    int line;                      // 0x20
    union { tagSYM *sym; unsigned char size; };    // 0x24
    union { int field_28; tagSYM *reg; };          // 0x28
    union { int field_2c; tagSYM *indirect; };     // 0x2c
    Tuple *src;                    // 0x30
    Tuple *dst;                    // 0x34
};
struct tagWPACONSTINFO {
    unsigned char kind;            // 1 an integer, 2 a real, 3 and 4 a symbol
    char field_1[7];
    union {
        __int64 integer;
        s_realt *real;
        tagSYMBOL *symbol;
    };
};

enum FPMOperation { FPM_OP_14 = 0x14 };
unsigned char __fastcall FPMOperationIsAllowed(FPMOperation op);
extern const unsigned long RegAttrib[];
int __fastcall WpaEqualConstInfo(tagWPACONSTINFO *a, tagWPACONSTINFO *b);
int __fastcall WpaSymIsGlobal(tagSYM *sym);
char *__cdecl getmem(unsigned pool, unsigned size);

static __forceinline bool IsFixedReg(Tuple *leaf)
{
    tagSYM *reg = leaf->reg;
    return reg && reg->kind == 1 && (RegAttrib[reg->number] & 4);
}
static __forceinline unsigned DefNumber(Tuple *t) { return (unsigned)t->field_14 >> 2; }

// The constant fact for the value an assignment or phi defines; the table entry of its SSA number is
// filled when the source's fact is known. flag 0: not for user-visible (front-end backed) symbols.
unsigned char __fastcall WpaAnalyzeConstInfo(Tuple *t, tagWPACONSTINFO *tab, int flag)
{
    volatile unsigned char res = 0;
    Tuple *dst = t->dst;
    if (dst == 0 || !((1 << dst->kind) & 0x66) || (dst->kind == 1 && IsFixedReg(dst)))
        return 0;
    unsigned number = DefNumber(dst);
    if (number == 0)
        return 0;
    tagWPACONSTINFO *ent = &tab[number];
    if (ent->kind != 0)
        return res;
    if (flag == 0 && dst->sym->first->field_4 != 0)
        return 0;
    switch (t->opcode) {
    case 0x529: {                  // phi
        Tuple *first = t->src;
        Tuple *def = first->prev;
        if (def != 0) {
            tagWPACONSTINFO *e2 = &tab[DefNumber(def)];
            if (e2->kind != 0) {
                Tuple *p = first->next;
                unsigned char bad = 0;
                if (p != 0) {
                    do {
                        if (bad)
                            return 0;
                        if (p->prev == 0)
                            return 0;
                        bad = !WpaEqualConstInfo(e2, &tab[DefNumber(p->prev)]);
                        p = p->next;
                    } while (p != 0);
                    if (bad)
                        return 0;
                }
                *ent = *e2;
                return 1;
            }
        }
        break;
    }
    case 0x50d:
    case 0x510:
    case 0x517: {
        Tuple *src = t->src;
        Tuple *sd = src->prev;
        if (((1 << src->kind) & 0x66) && sd != 0 && DefNumber(sd) != 0 && tab[DefNumber(sd)].kind != 0) {
            *ent = tab[DefNumber(sd)];
            return 1;
        }
        res = src->kind == 8;
        if (res) {
            ent->kind = 1;
            ent->integer = *(int *)&src->field_28;
        }
        unsigned char k = src->kind;
        if (k == 4 && FPMOperationIsAllowed(FPM_OP_14)) {
            unsigned *p = (unsigned *)getmem(5, 12);
            ent->kind = 2;
            p[0] = src->field_28;
            p[1] = src->field_2c;
            p[2] = src->line;
            ent->real = (s_realt *)p;
            return 1;
        }
        if (k == 8) {
            if (src->sym != 0) {
                ent->kind = 3;
                ent->symbol = (tagSYMBOL *)src->sym->field_4;
                res = 1;
            }
        } else if (k == 3) {
            tagSYM *s = src->sym;
            if (s != 0 && s->first->field_10 == 0 && s->first->field_4 != 0 && WpaSymIsGlobal(s)) {
                ent->kind = 4;
                ent->symbol = (tagSYMBOL *)s->field_4;
                res = 1;
            }
        }
        break;
    }
    }
    return res;
}
