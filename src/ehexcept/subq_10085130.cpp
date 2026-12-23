// @ 0x10085130 open 60%
// EhRenameStates: propagate the exception-handling state through a block and its
// successors. EhRenameStates(tagBLOCK *) from ehexcept.obj.
#include "tuple.h"

struct tagBLOCK;
struct tagARC {
    tagARC *nextOut;                   // 0x00
    tagARC *nextIn;                    // 0x04
    tagBLOCK *source;                  // 0x08
    tagBLOCK *destination;             // 0x0c
};

struct tagBLOCK {
    tagBLOCK *next;                    // 0x00
    tagBLOCK *prev;                    // 0x04
    tagARC *incoming;                  // 0x08
    tagARC *outgoing;                  // 0x0c
    char field_10[8];
    unsigned field_18;                 // 0x18: visited flag
    char field_19[3];
    Tuple *marker;                     // 0x1c
    Tuple *last;                       // 0x20
    char field_24[0x4c];
    int ehState;                       // 0x70
};

struct StateEntry {
    void *info;
    int state;
    StateEntry *next;
};
extern __declspec(thread) StateEntry *tls_dbfc;
extern __declspec(thread) int tls_dbf8;

void __fastcall EhPushState(Tuple *t, tagBLOCK *blk);
void __fastcall EhPopState(Tuple *t, tagBLOCK *blk);

void __fastcall EhRenameStates(tagBLOCK *blk)
{
    int renamed = 0;
    blk->field_18 |= 1;
    blk->ehState = tls_dbf8;
    Tuple *t;
    for (t = blk->marker->next; t != blk->last; t = t->next) {
        if (t->opcode == 0x581 || t->opcode == 0x57e || t->opcode == 0x548) {
            EhPushState(t, 0);
            continue;
        }
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        t->field_2c = tls_dbf8;
        if (renamed || t->opcode == 0x54e) {
            EhPushState(t, 0);
            renamed = 1;
        }
    }
    for (tagARC *arc = blk->outgoing; arc; arc = arc->nextOut) {
        tagBLOCK *dest = arc->destination;
        if (!(dest->field_18 & 1))
            EhRenameStates(dest);
        else if (dest->ehState < tls_dbf8)
            EhPopState(0, dest);
    }
}
