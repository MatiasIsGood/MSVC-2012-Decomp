// @ 0x100b8920 open 90% layout: profile moved the managed path and epilogue blocks; ebx caches src->kind instead of reloading, sym kept in esi not eax 90%
// RdrSetUnionAccess from reader.obj: a union member access sets (or toggles) the
// BLOCK_SPLIT_CHANGED style bit 0x40000 on the tuple/block the access goes through.
// No 2005 source; the shape below is read off the disassembly.
#include <string.h>

struct tagMOD;
struct tagCILMETASCOPE;

struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};

struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    union { tagSYMLINK *owner; tagSYM *first; };
    tagSYM *next;
    int field_14;
    int field_18;
    int field_1c;
    int number;
};

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *field_0;
    Tuple *next;                               // 0x04
    int opcode;                                // 0x08
    unsigned char kind;                        // 0x0c
    unsigned char flags;                       // 0x0d
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    int field_1c;
    int line;
    tagSYM *field_24;                          // 0x24
    int field_28;
    int field_2c;
    Tuple *src;                                // 0x30
    tagSYM *field_34;                          // 0x34
};

int __fastcall ItfManagedParseObjectField(Tuple *t, int *a, int *b, tagMOD **c);
int IMetaIsSafeLayout(tagCILMETASCOPE *cls, unsigned long field);

void __fastcall RdrSetUnionAccess(Tuple *t)
{
    if (t->kind == 0x12) {
        int slots[4];                          // unused, offset, tagMOD*, field
        if (ItfManagedParseObjectField(t, &slots[3], &slots[1], (tagMOD **)&slots[2])) {
            if (!IMetaIsSafeLayout((tagCILMETASCOPE *)((char *)slots[2] + 0x2f4), (unsigned long)slots[3]))
                t->field_34->field_1c |= 0x40000;
            return;
        }
    }
    if (t->flags & 1) {
        tagSYM *s = t->field_34;
        if (t->opcode == 0x52c) {
            Tuple *src = t->src;
            tagSYM *ss = src->field_24;
            if (src->kind == 2 && ss->owner->field_4 != 0 && ss->field_4 != 0 && src->next->kind == 7) {
                unsigned bit = ((unsigned char *)ss->field_4)[0x3f] << 12;
                bit ^= s->field_1c;
                s->field_1c ^= bit & 0x40000;
                return;
            }
            if (src->next->kind == 2) {
                ss = src->next->field_24;
                if (ss->owner->field_4 != 0 && ss->field_4 != 0 && src->kind == 7) {
                    unsigned bit = ((unsigned char *)ss->field_4)[0x3f] << 12;
                    bit ^= s->field_1c;
                    s->field_1c ^= bit & 0x40000;
                    return;
                }
            }
            s->field_1c |= 0x40000;
            return;
        }
        t->field_34->field_1c |= 0x40000;
        return;
    }
    if (t->kind == 2) {
        tagSYM *ss = t->field_24;
        if (ss->owner->field_4 != 0 && ss->field_4 != 0) {
            unsigned bit = ((unsigned char *)ss->field_4)[0x3f] << 12;
            bit ^= t->field_1c;
            t->field_1c ^= bit & 0x40000;
            return;
        }
    }
    t->field_1c |= 0x40000;
}
