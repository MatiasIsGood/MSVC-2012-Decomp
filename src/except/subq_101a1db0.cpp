// @ 0x101a1db0 open 80% regalloc: locals use shifted stack slots (nx at -8 vs lastExit -0xc, pending -0x10, end -0x14, f -4) and the tuple stays in a register (edi) instead of [ebp-8] reloads; the profile also moves the end-of-list label block and several rare cases to a cold piece. The outer switch (branch/EH/label/exit) and the 0x56d..0x574 opcode dispatch match line by line
// preprocess_SEH from except.obj: first pass over a function's tuple list that keeps
// the try level of every label, tracks the last exit tuple and moves unwind labels.
#include "tuple.h"

struct tagSYMBOL;
struct tagFUNC;
struct tagSEHINFO;
struct tagSSR;
#pragma pack(push, 1)
struct tagSYMBOL { char field_0[0x3b]; int field_3b; };
#pragma pack(pop)

extern int tls_index;
extern "C" unsigned long __readfsdword(unsigned long);

struct TlsBlock {
    char field_0[0xdbdc];
    int finallyLevel;           // 0xdbdc+8? reached with an 8-byte base bias below
    int field_dbe0;
    int field_dbe4;             // finally nesting count
    Tuple *exitLabel;           // 0xdbe8: the exit label tuple
    tagSEHINFO *tryHead;        // 0xdbec: current try record list head
    tagSEHINFO *tryFree;        // 0xdbf0: the try record free list
    tagSEHINFO *tries;          // 0xdbf4
    char field_dbf8[0xdd48 - 0xdbf8];
    int sehDefaultTryLevel;     // 0xdd48
    char field_dd4c[0x123f4 - 0xdd4c];
    int wvmCodegen;             // 0x123f4
};
#define TLS ((TlsBlock *)((void **)__readfsdword(0x2c))[tls_index])

struct tagSEHINFO {
    tagSEHINFO *next;       // 0
    int kind;               // 4
    int field_8;
    int level;              // 0xc
    int field_10;
    int parent;             // 0x14
    char field_18[0x30];
    unsigned fields48;      // 0x48
    char field_4c[0x28];
    Tuple *owner;           // 0x74
};

struct tagSYM {
    char field_0[0x35];
    unsigned char field_35; // 0x35
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first, *end;
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;
    char field_c[0xdb];
    unsigned char field_e7; // 0xe7: a flag byte
};

tagSSR *newlabel();
Tuple *MakeLabel(tagSSR *);
void InsertBefore(Tuple *, Tuple *);
tagSEHINFO *current_try();
tagSEHINFO *new_tryinfo();
Tuple *move_na_unwind(Tuple *, Tuple **);
Tuple *SehCloneFinally(Tuple *);
unsigned long MapOpcode(unsigned long);

void __fastcall preprocess_SEH(tagFUNC *f)
{
    Tuple *end = f->graph->last->end;
    Tuple *t = f->graph->first->first->next;
    Tuple *lastExit = 0;
    Tuple *pending = 0;
    Tuple *nx;

    for (;;) {
        if (t == end) {
            Tuple *lt = MakeLabel(newlabel());
            TLS->exitLabel = lt;
            ((tagSYMBOL *)lt->field_2c)->field_3b = TLS->sehDefaultTryLevel;
            InsertBefore(lastExit, lt);
            return;
        }
        nx = t->next;
        switch (t->kind) {
        case 0x11:      // branch: a goto to an unwind label
            if (((tagSYM *)t->src->sym)->field_35 == 0x47 && (f->field_e7 & 1) == 0)
                nx = move_na_unwind(t, &pending);
            break;
        case 0x14:      // EH instruction
            switch (t->opcode) {
            case 0x56d:
                t->field_3c = (int)new_tryinfo();
                break;
            case 0x56e: {
                tagSEHINFO *ti = current_try();
                ti->fields48 |= 2;
                t->opcode = MapOpcode(0x56f);
                ti = current_try();
                t->field_3c = (int)ti;
                ti->kind = 2;
                ti->owner = t;
                TLS->finallyLevel++;
                break;
            }
            case 0x56f:
                t->field_3c = (int)current_try();
                break;
            case 0x573: {
                tagSEHINFO *ti = current_try();
                t->field_3c = (int)ti;
                if (ti->kind == 2)
                    TLS->finallyLevel--;
                break;
            }
            case 0x574:
                t->field_3c = (int)current_try();
                break;
            }
            break;
        case 0x18: {    // try/label record
            tagSEHINFO *ti = (tagSEHINFO *)t->field_3c;
            if (ti) {
                ((tagSYMBOL *)t->field_2c)->field_3b = ti->level;
                break;
            }
            ti = current_try();
            t->field_3c = (int)ti;
            tagSEHINFO *head = TLS->tryHead;
            TLS->tryHead = TLS->tryFree;
            TLS->tryFree = head;
            int clone = 0;
            if (ti->kind == 2) {
                if (ti->fields48 & 1)
                    clone = 1;
                TLS->field_dbe4--;
                if (clone == 0 && TLS->wvmCodegen == 0)
                    clone = (int)SehCloneFinally(t);
            }
            (void)clone;
            break;
        }
        case 0x1a:      // exit
            lastExit = t;
            break;
        }
        t = nx;
    }
}


