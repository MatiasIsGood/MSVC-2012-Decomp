#include <stddef.h>

extern const unsigned char RegAttrib[];
extern __declspec(thread) int tls_113f4;

struct RegInfo {
    char pad[0x20];
    unsigned number;                // +0x20
};
struct tagSYM {
    char pad[8];
    unsigned char opcode;           // +8
    char pad2[3];
    RegInfo *info;                  // +0xc
};
class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    volatile unsigned char kind;    // 0x0c
    char pad[3];                    // 0x0d
    unsigned short type;            // 0x10
    char pad2[6];                   // 0x12
    Tuple *prev;                    // 0x18
    char pad3[4];                   // 0x1c
    unsigned field_20;              // 0x20
    union { int field_24; tagSYM *sym; };  // 0x24
    tagSYM *reg;                    // 0x28
    int field_2c;                   // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};

Tuple *__fastcall PpSsaFindDef(Tuple *use, Tuple **def);
unsigned __fastcall MapOpcode(unsigned op);
Tuple *__fastcall RegGetSubReg(int, int, int);

// @ 0x100816e0 open 45% regalloc: frame 0xc vs 0x20 (locals not spilled); opcode switch groups and the MapOpcode/RegGetSubReg rewrite path not fully reproduced
int __fastcall PpSsaSignZeroExtendProp(Tuple *t, Tuple **out)
{
    int changed = 0;
    Tuple *src = t->src;
    Tuple **outp = out;
    Tuple *def;
    Tuple *dst;
    Tuple *ds;
    unsigned mask;

    if (!PpSsaFindDef(src, &def))
        return 0;
    unsigned op = def->opcode;
    if (op != 0x13b && op != 0x15b && op != 0x15c && op != 0x15d &&
        op != 0x160 && op != 0x161 && op != 0x162)
        return 0;

    dst = def->dst;
    if (!dst || dst->kind != 1)
        return 0;
    tagSYM *dreg = dst->reg;
    if (!dreg || dreg->opcode != 1)
        return 0;
    if (((1u << dst->kind) & 6) == 0)
        return 0;
    if (RegAttrib[dreg->info->number * 4] & 4)
        return 0;
    if (!dst->prev)
        return 0;

    ds = def->src;
    if (!ds)
        return 0;
    switch (ds->kind) {
    case 7: case 4:
        return 0;
    case 3: case 5:
        break;
    case 6:
        break;
    default:
        break;
    }

    if (!t->dst || t->dst->kind != 1)
        return 0;
    tagSYM *sreg = t->dst->reg;
    if (!sreg || sreg->opcode != 1)
        return 0;
    if (((1u << t->dst->kind) & 6) == 0)
        return 0;
    if (RegAttrib[sreg->info->number * 4] & 4)
        return 0;
    if (!t->dst->prev)
        return 0;

    mask = 0xfff;
    unsigned short defType = dst->type & mask;
    unsigned short srcType = t->dst->type & mask;
    if (srcType > defType)
        return 0;

    unsigned short dsType = ds->type & mask;
    unsigned ext = dsType == 1 ? 0 : (dsType == 2 ? 1 : 0);
    if (t->opcode == 0x15c) {
        if (dsType == 1)
            return 0;
        def->opcode = MapOpcode(0x15c + ext);
    } else {
        def->opcode = MapOpcode(0x15b);
    }
    def->dst->type = ds->type;
    def->type = ds->type;
    def->dst->reg = (tagSYM *)RegGetSubReg(dreg->info->number * 0x64 + tls_113f4, dsType << 3, 0);
    changed = 1;
    *outp = t;
    return changed;
}
