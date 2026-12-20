#include "tuple.h"

struct tagLOOP;
struct tagSYM {
    char pad[8];
    unsigned char kind;
    char pad_9[0x17];
    unsigned number;                     // 0x20
};
struct tagARC {
    tagARC *next;
    char pad_4[8];
    tagBLOCK *to;
};
struct tagBLOCK {
    tagBLOCK *next;
    char pad_4[8];
    tagARC *succ;
    char pad_10[0xc];
    Tuple *first, *last;
    char pad_24[0x88];
    tagLOOP *loop;                       // 0xac
};
struct LurExit { tagBLOCK *block; LurExit *next; };
struct tagLOOP {
    char pad[0x14];
    tagBLOCK *header, *latch;
    char pad_1c[8];
    LurExit *exits;
};
enum tagMEMPOOL { Scratch = 8 };
struct tagBV { void *head; unsigned char pool; };
extern unsigned RegAttrib[];
int LurSymsEqual(tagSYM *, tagSYM *);
int LurDefPulled(Tuple *);
tagBLOCK *LurDeriveBlock(Tuple *);
int LurBlockDominatesAllExits(tagBLOCK *, tagLOOP *);
int LurMultipleExits(tagLOOP *);
tagBV *BvAllocPbv(tagMEMPOOL);
int LurSearchUse(Tuple *, tagBLOCK *, tagBV *);
void SbvFree(tagBV *);

static inline bool HasDefinition(Tuple *src)
{
    if ((1u << src->kind) & 6) {
        if (src->kind == 1 && src->reg && src->reg->kind == 1 &&
            (RegAttrib[src->reg->number] & 4))
            return false;
    } else if (!((1u << src->kind) & 0x60)) {
        return false;
    }
    return src->ud_link != 0;
}

// @ 0x101d2380 open 94% frame: four-byte padding and different operand walk registers
int __fastcall LurDominatingCycle(tagLOOP *loop, Tuple *operand, Tuple *copy)
{
    tagBLOCK *header = loop->header;
    Tuple *phi = 0;
    for (Tuple *p = header->first->next; p != header->last; p = p->next) {
        if (p->opcode == 0x529 && LurSymsEqual(operand->sym, p->dst->sym)) {
            phi = p;
            break;
        }
        if ((p->flags & 1) && p->opcode != 0x529)
            break;
    }
    if (!phi || copy->opcode != 0x510)
        return 0;
    Tuple *src = copy->src;
    if (!HasDefinition(src))
        return 0;
    Tuple *def = src->ud_link->prev;
    tagBLOCK *stop = loop->latch->next;
    if (header != stop) {
        tagSYM *sym = operand->sym;
        for (tagBLOCK *b = header; b != stop; b = b->next) {
            for (Tuple *t = b->first->next; t != b->last; t = t->next) {
                if (t->kind != 0xc || t->opcode == 0x529 || LurDefPulled(t))
                    continue;
                // The first kind comes from the instruction source. The advance
                // and symbol comparison use the incoming operand chain.
                Tuple *p = t->src;
                while (p) {
                    if (p->kind == 2 && LurSymsEqual(sym, operand->sym) && t != def)
                        return 0;
                    operand = operand->next;
                    p = operand;
                }
            }
        }
    }
    if (LurBlockDominatesAllExits(LurDeriveBlock(copy), loop) && !LurMultipleExits(loop))
        return 1;
    tagBV *visited = BvAllocPbv(Scratch);
    visited->pool = Scratch;
    for (LurExit *exit = loop->exits; exit; exit = exit->next) {
        for (tagARC *arc = exit->block->succ; arc; arc = arc->next) {
            if (arc->to->loop != loop && LurSearchUse(phi->dst, arc->to, visited)) {
                SbvFree(visited);
                return 0;
            }
        }
    }
    SbvFree(visited);
    return 1;
}
