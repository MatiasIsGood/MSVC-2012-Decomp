// Collapses a chain of unwind regions into the one region that continues it.
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagSEGDSCR;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    int line;
    union { tagSYM *sym; unsigned char size; int field_24; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
};
struct tagFUNCLOC {
    Tuple *tuple;
    int field_4;
    int field_8;
    int segment;
    int field_10;
};
struct tagWRAPRGN;
struct tagWRAPLST {
    tagWRAPLST *next;
    tagWRAPRGN *region;
};
struct tagUWLIST {
    int slots;
    unsigned char offset;
    unsigned char operation : 4;
    unsigned char info : 4;
    unsigned short operand[2];
    unsigned short field_a;
    tagUWLIST *next;
};
struct tagWRAPRGN {
    tagSYMBOL *sym;
    tagSYMBOL *unwindSym;
    tagSEGDSCR *segment;            // 0x08
    int id;
    tagWRAPRGN *parent;             // 0x10
    tagWRAPLST *children;           // 0x14
    tagSYMBOL *field_18;
    tagFUNCLOC *start;              // 0x1c
    tagFUNCLOC *end;                // 0x20
    long saved;
    long mask;                      // 0x28
    unsigned char version : 3;      // 0x2c
    unsigned char flags2 : 5;
    unsigned char prologSize;       // 0x2d
    unsigned char slots;            // 0x2e
    unsigned char frameRegister : 4;
    unsigned char frameOffset : 4;
    int field_30;
    tagUWLIST *codes;               // 0x34
    unsigned short *flatCodes;
    char field_3c[0x1c];
    unsigned char flags;            // 0x58
};

int __fastcall UWIsSepSeg(tagSEGDSCR *);
extern const unsigned short g_10042110[];
__declspec(noreturn) void assert(const unsigned short *, int);

// @ 0x10190a60 open 85% regalloc: profile-compiled; parent/codes loops rotated and registers assigned differently (counts forcing not available on this c2 build)
void __fastcall UWCollapseChains(tagWRAPLST *list)
{
    do {
        tagWRAPRGN *region = list->region;
        tagWRAPLST *children = region->children;
        if (!children)
            continue;
        tagFUNCLOC *start = region->start;
        tagFUNCLOC *end = region->end;
        if (start && end && !children->next && !(region->flags & 8)) {
            tagWRAPRGN *child = children->region;
            if ((region->mask | child->mask) == child->mask &&
                child->segment == region->segment &&
                end + 1 == child->start) {
                tagWRAPRGN *q = region;
                tagWRAPRGN *p = q->parent;
                while (p && p->segment == q->segment) {
                    q = p;
                    p = p->parent;
                }
                if (!p || UWIsSepSeg(q->segment)) {
                    tagUWLIST *code = child->codes;
                    if (code) {
                        while (code->offset)
                            code = code->next;
                    }
                    tagFUNCLOC *childStart = child->start;
                    int delta = childStart->field_4 - start->field_4;
                    delta -= (unsigned char)childStart->tuple->field_24;
                    delta += (unsigned char)start->tuple->field_24;
                    if (child->prologSize + delta < 0xff) {
                        child->start = start;
                        child->parent = region->parent;
                        if (code) {
                            code->offset += delta;
                            tagUWLIST *next = code->next;
                            if (next) {
                                UWCollapseChains(children);
                                continue;
                            }
                            code->next = region->codes;
                        }
                        child->prologSize += delta;
                        child->slots += region->slots;
                        region->flags |= 8;
                        UWCollapseChains(region->children);
                        continue;
                    }
                } else {
                    assert(g_10042110, 0x99c);
                }
            }
        }
        UWCollapseChains(children);
    } while (list = list->next);
}
