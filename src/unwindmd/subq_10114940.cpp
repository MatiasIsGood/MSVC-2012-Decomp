// @ 0x10114940 open 62%
// UWSetRunningCodeSize (unwindmd.obj): sizes and fills the per-function unwind
// location tables (tls_119f0/tls_119f8) from the tuple lists of a function and
// its funclets. Reconstructed from the disassembly; the rare paths (managed
// code, special tuples) are approximations.
#include "unwind.h"

struct tagEHFUNCLET;
struct tagFUNCLETLIST;
struct tagBLOCK { char field_0[0x1c]; Tuple *head; };
struct tagREGION { char field_0[0x10]; tagREGION *field_10; int field_14; int field_18; };
struct SymOffset { char field_0[0x18]; int field_18; };

struct tagFUNC {
    void *symbol;                   // 0x00
    char field_4[4];                // 0x04
    tagBLOCK **blocks;              // 0x08
    char field_c[0x20];             // 0x0c
    tagEHFUNCLET *funclet;          // 0x2c
    tagFUNCLETLIST *funclets;       // 0x30
};

struct tagEHFUNCLET {
    tagEHFUNCLET *next;             // 0x00
    int kind;                       // 0x04
    Tuple *head;                    // 0x08
    int field_c;                    // 0x0c
    int field_10;                   // 0x10
    int field_14;                   // 0x14
    int field_18;                   // 0x18
    int field_1c;                   // 0x1c
    int field_20;                   // 0x20
    char field_24[0x24];            // 0x24
    tagFUNC *func;                  // 0x48
};

struct tagFUNCLETLIST {
    tagEHFUNCLET *funclet;          // 0x00
    tagFUNCLETLIST *next;           // 0x04
};

extern __declspec(thread) int tls_123f4;
extern __declspec(thread) int tls_11bfc;
extern __declspec(thread) int tls_119ec;
extern __declspec(thread) int tls_119f4;
extern __declspec(thread) tagFUNCLOC *tls_119f0;
extern __declspec(thread) tagUWLIST tls_119fc[];
extern __declspec(thread) tagFUNC *tls_dccc;

extern "C" void *__cdecl memset(void *, int, unsigned);

// Skips a function's tuples: instructions that are neither a switch jump
// (0x54e) nor a label-like tuple (0x16a).
static __forceinline int CountTuples(tagFUNC *f)
{
    int n = 0;
    Tuple *t;
    for (t = (*f->blocks)->head; t; t = t->next) {
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        if (t->opcode == 0x54e)
            continue;
        if (t->opcode == 0x16a)
            continue;
        ++n;
    }
    return n;
}

void __fastcall UWSetRunningCodeSize(tagFUNC *func)
{
    tagFUNCLETLIST *link;
    tagFUNC *f;
    Tuple *t;
    tagFUNCLOC *loc;
    tagSEGDSCR *seg;
    tagFUNC *saved;
    int count, segments, offset, index, bytes, savedOffset, special;

    if (tls_123f4) {
        // Managed code: no native unwind tables. (guess: shared tail.)
        return;
    }
    tls_11bfc = 0;
    memset(tls_119fc, 0, sizeof(tagUWLIST) * 32);
    tls_119ec = 0;
    tls_119f4 = 0;
    for (link = func->funclets; link; link = link->next)
        link->funclet->field_18 = -1;

    saved = tls_dccc;
    segments = 1;
    for (link = func->funclets; link; link = link->next)
        ++segments;
    tls_dccc = func;
    tls_119ec = CountTuples(func);
    for (link = func->funclets; link; link = link->next) {
        f = link->funclet->func;
        tls_dccc = f;
        tls_119ec += CountTuples(f);
    }

    tls_119f0 = (tagFUNCLOC *)getmem(0, tls_119ec * sizeof(tagFUNCLOC));
    tls_119f8 = (tagSEGDSCR *)getmem(0, segments * sizeof(tagSEGDSCR));
    tls_119f4 = segments;

    seg = tls_119f8;
    index = 0;
    count = 0;
    offset = 0;
    bytes = 0;
    f = func;
    link = func->funclets;
    for (;;) {
        tls_dccc = f;
        seg->primary = (SegmentSymbol **)f;
        seg->symbol = (SegmentSymbol *)f->symbol;
        seg->base = 0;
        offset = 0;
        for (t = (*f->blocks)->head; t; t = t->next) {
            if (!(t->flags & TUPLE_IS_INSTR)) {
                if (t->kind == KIND_LABEL) {
                    // A label has no location of its own: it points at the
                    // location before it.
                    t->field_2c = count - 1;
                } else if (t->opcode == 0x59f) {
                    // A tuple that begins a segment of its own: the symbol of
                    // the next label or instruction becomes the segment's.
                    if (seg->base) {
                        ++seg;
                        ++index;
                        seg->primary = (SegmentSymbol **)f;
                        seg->base = 0;
                    }
                    Tuple *n = Tuple::FindNextLabelOrInstr(t);
                    SegmentSymbol *sym = (SegmentSymbol *)n->field_2c;
                    sym->flags |= 1;
                    seg->symbol = sym;
                    savedOffset = offset;
                } else if (t->opcode == 0x590) {
                    // A region boundary: the size is the distance between the
                    // two symbols' offsets, added to the running size.
                    SymOffset *a = (SymOffset *)t->field_2c;
                    if ((void *)f->symbol == (void *)seg->symbol) {
                        offset = a->field_18 - ((SymOffset *)f->symbol)->field_18;
                    } else {
                        int d = a->field_18 - ((SymOffset *)seg->symbol)->field_18;
                        savedOffset += d;
                        offset = d;
                        t->field_2c = savedOffset;
                    }
                }
                continue;
            }
            tagREGION *r = (tagREGION *)t->block;
            if (r && r->field_18 != index) {
                if (r->field_18 == -1) {
                    do {
                        r->field_18 = index;
                        r = r->field_10;
                    } while (r && r->field_18 == -1);
                }
            }
            if (t->opcode == 0x54e) {
                if (count > 0) {
                    loc = &tls_119f0[count - 1];
                    offset += (unsigned char)t->field_24;
                    t->field_2c = count - 1;
                    unsigned char old = (unsigned char)loc->field_10;
                    loc->field_10 = (loc->field_10 & 0xf0) |
                                    ((old + (unsigned char)bytes) & 0xf);
                }
                continue;
            }
            if (t->opcode == 0x16a) {
                t->field_2c = count - 1;
                continue;
            }
            loc = &tls_119f0[count];
            offset += (unsigned char)t->field_24;
            *(unsigned char *)&loc->field_10 &= 0xf0;
            loc->field_8 = t->field_2c;
            loc->segment = index;
            loc->tuple = t;
            loc->field_4 = offset;
            t->field_2c = count;
            ++count;
            bytes += sizeof(tagFUNCLOC);
        }
        seg->base = tls_119f0;
        ++index;
        ++seg;
        if (!link)
            break;
        f = link->funclet->func;
        link = link->next;
        if (!f)
            break;
    }
    tls_dccc = saved;
}



