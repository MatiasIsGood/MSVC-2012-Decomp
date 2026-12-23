// VECT_VectorizeMemoryAccess(Tuple *mem, Tuple *loop, bool *contiguous):
// decide whether the memory access can be vectorised in the loop, and whether
// it is contiguous. Reconstructed from the code of 17.00.61030.
#include <vect.h>

struct ContigNode {
    ContigNode *next;              // 0x00
    ContigNode *field_4;           // 0x04
    Tuple *field_8;                // 0x08
    char pad_c[4];
    int field_10;                  // 0x10
    int field_14;                  // 0x14
    char pad_18[2];
    unsigned char field_1a;        // 0x1a
};

struct ContigInfo {
    ContigNode *field_0;           // 0x00
    ContigNode *field_4;           // 0x04
    Tuple *field_8;                // 0x08
    char pad_c[0x24];
    unsigned char field_30;        // 0x30
    char pad_31[2];
    unsigned char field_33;        // 0x33
};

struct tagSYM {
    unsigned short ty;             // 0x00
    unsigned short field_2;        // 0x02
    int field_4;                   // 0x04
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    Tuple *field_18;               // 0x18
    int field_1c;                  // 0x1c
    unsigned field_20;             // 0x20
    unsigned field_24;             // 0x24
};

// @ 0x10175100 open 77% other: the access-record walk, the opcode switch and the type-class filter are reconstructed from the listing; the original's second symbol-compare loop and its 0xfff/0x10 mask spills are not matched
bool __fastcall VECT_VectorizeMemoryAccess(Tuple *a, Tuple *b, bool *c)
{
    ContigInfo *ci = (ContigInfo *)a->field_14;
    bool result = true;

    *c = false;

    ContigNode *p = ci->field_0;
    if (p) {
        do {
            if (p->field_4) {
                ContigNode *q = p->field_4;
                do {
                    if (q->field_4) {
                        Tuple *iv = ((VectInfo *)b->field_3c)->iv;
                        if (((Tuple *)q->field_4)->sym->field_20 == iv->sym->field_20) {
                            *c = true;
                            return true;
                        }
                    }
                    q = q->next;
                } while (q);
            }
            p = p->next;
        } while (p->next);
    }

    Tuple *t = p->field_8;
    tagSYM *s = (tagSYM *)t->field_24;
    Tuple *u = (Tuple *)s->field_18;
    unsigned off = 0;
    unsigned mask = 0xfff;

    if (ci->field_33 != 0) {
        result = false;
    } else if (ci->field_30 != 0) {
        if (((unsigned short)a->type.bits & 0xfff) != 1)
            result = false;
    } else {
        switch (u->opcode) {
        case 0x510:
        case 0x514:
            if (((unsigned short)a->type.bits & 0xfff) == 1)
                off = 1;
            break;
        case 0x52e: {
            Tuple *src = u->src;
            if (src->kind == 7) {
                if ((src->condition & 0x1f) == 0x1f) {
                    off = src->field_28;
                    mask = src->field_2c;
                }
            } else if (src->next->kind == 7 && (src->next->condition & 0x1f) == 0x1f) {
                off = src->next->field_28;
                mask = src->next->field_2c;
            }
            if (off != ((unsigned short)a->type.bits & mask))
                return false;

            bool ok = true;
            unsigned base = (s->ty >> 12) & 0x1f;
            unsigned mask2 = 1u << base;
            if (mask2 & 0x1e) {
                if (((unsigned short)s->ty & 0xfff) >= 4 || base == 5)
                    ok = false;
            } else if (base == 5) {
                ok = false;
            } else if (base == 0xc) {
                if (((unsigned short)s->ty & 0xfff) <= 0x10 && s->field_24 == 0x80)
                    ok = false;
            } else if (base == 0xd) {
                ok = ((unsigned short)s->ty & 0xfff) > 0x10;
            } else if (base == 0xe) {
                ok = ((unsigned short)s->ty & 0xfff) > 0x10;
            }
            if (!ok)
                return false;

            ContigNode *q = p->field_4;
            if (q->field_4) {
                do {
                    Tuple *iv = ((VectInfo *)b->field_3c)->iv;
                    if (((Tuple *)q->field_4)->sym->field_20 != iv->sym->field_20)
                        return false;
                    if (q->field_10)
                        return true;
                    if (q->field_14)
                        return true;
                    if (q->field_1a)
                        return false;
                    *c = true;
                    q = q->next;
                } while (q);
            }
            break;
        }
        default:
            result = false;
            break;
        }
    }
    return result;
}
