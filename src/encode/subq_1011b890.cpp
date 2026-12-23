// @ 0x1011b890 open 61%
// EncCondCodes: encode branch condition codes for the machine, remove OPEXITGOTO markers.
#include "tuple.h"

struct tagBLOCK {
    char pad[0x1c];
    Tuple *first;                   // +0x1c
    Tuple *last;                    // +0x20
};
struct tagFUNC {
    char pad[8];
    tagBLOCK *fg;                   // +8
};
struct tagLabel {
    char pad[0x47];
    unsigned short flags;           // +0x47
};
struct tagTLSBig {
    char pad[0x123ec];
    int wvmFlag;
};
extern __declspec(thread) tagTLSBig tls_8;
extern unsigned char TupCCEncode[];

void *__fastcall newlabel();
Tuple *__fastcall MakeLabel(void *label);
void __fastcall InsertBefore(Tuple *where, Tuple *t);
Tuple *__fastcall FindPrevInstr(Tuple *t);
int __fastcall HasFallThrough(Tuple *t);

void __fastcall EncCondCodes(tagFUNC *f)
{
    Tuple *end = f->fg->last;
    Tuple *t = f->fg->first;
    int labelTup = 0;

    while (t != end) {
        unsigned op = t->opcode;
        Tuple *next = t->next;

        if (op == 0x54e) {
            Tuple *n;
            labelTup = ((tagLabel *)t->field_2c)->flags;
            n = MakeLabel(newlabel());
            n->field_2c = labelTup;
            InsertBefore(next, n);
            ((tagLabel *)n->field_2c)->flags |= 2;
            ((tagLabel *)n->field_2c)->flags |= 1;
        } else if (op != 0x54d && t->kind == 0x11
                   && (t->condSetterList != 0
                       || (op > 0x5bb && op < 0x71d && op != 0x63f && op != 0x6ae
                           && op != 0x627 && op != 0x6af))
                   && tls_8.wvmFlag == 0) {
            unsigned char b = t->condition;
            t->condition = ((TupCCEncode[(b & 0x1f) * 4] ^ b) & 0x1f) ^ b;
        }
        t = next;
    }
    if (labelTup != 0) {
        ((tagLabel *)labelTup)->flags |= 2;
        ((tagLabel *)labelTup)->flags |= 1;
    }
}

