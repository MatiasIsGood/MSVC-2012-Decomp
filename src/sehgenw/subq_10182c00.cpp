// @ 0x10182c00 open 76% other: try/finally walk matches the 2005 shape; the 2012 catch-clause loop (nested label->tuple compares, kind guard) could not be fully recovered from the listing, and the profiled block order/registers differ
// WvmEhRealignClauses (sehgenw.obj): make sure each catch / finally block sits right
// after the try it belongs to.
#include "tuple.h"

struct tagSYMBOL;

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;           // +1c
};
struct tagGRAPH {
    tagBLOCK *first;        // +00
};
struct tagFUNC {
    char field_0[8];
    tagGRAPH *graph;        // +08
};

struct ExceptData {
    void *handler;          // +00
    void *info;             // +04
    int field_8;            // +08
    int field_c;            // +0c
    void *tryInfo;          // +10
    int field_14;           // +14
};
struct _catch_info {
    _catch_info *next;      // +00
    unsigned flags;         // +04
    char field_8[4];
    tagSYMBOL *type;        // +0c
    tagSYMBOL *label;       // +10
    void *variable;         // +14
    char field_18[8];
    Tuple *scopeExit;       // +20
};
struct FinallyInfo {
    int field_0;            // +00
    tagSYMBOL *label;       // +04
};
struct _eh_info;
struct _eh_try_info {
    _eh_try_info *next;     // +00
    int field_4;            // +04
    _eh_info *info;         // +08
    char field_c[8];
    int catchState;         // +14
    int endState;           // +18
    unsigned count;         // +1c
    _catch_info *first;     // +20
    _catch_info *last;      // +24
    int field_28;           // +28
    char field_2c[0x14];
    FinallyInfo *finallyInfo; // +40
    int field_44;           // +44
    Tuple *scopeExit;       // +48
};

void __fastcall WvmEhMoveCodeOut(Tuple *, Tuple *);

void __fastcall WvmEhRealignClauses(tagFUNC *f)
{
    Tuple *t;

    for (t = f->graph->first->first; t; t = t->next) {
        _eh_try_info *tr;
        Tuple *h;
        if (t->opcode != 0x57d)
            continue;
        tr = (_eh_try_info *)((ExceptData *)t->field_3c)->tryInfo;
        h = Tuple::FindNextLabelOrInstr(tr->scopeExit);
        if (tr->finallyInfo != 0) {
            Tuple *lab = *(Tuple **)((char *)tr->finallyInfo->label + 0x37);
            if (h != lab)
                WvmEhMoveCodeOut(lab, h);
        } else {
            _catch_info *c = tr->first;
            _catch_info *lc = c;
            Tuple *after;
            while (lc->next)
                lc = lc->next;
            after = lc->scopeExit;
            if (after->kind == 0 || after->kind >= 0x20)
                continue;
            do {
                Tuple *lab = *(Tuple **)((char *)c->label + 0x37);
                if (h != lab) {
                    Tuple *nx = *(Tuple **)((char *)c->label + 4);
                    if (h != *(Tuple **)((char *)nx + 0x37))
                        WvmEhMoveCodeOut(lab, h);
                }
                if (c->next)
                    h = Tuple::FindNextLabelOrInstr(c->scopeExit);
                c = c->next;
            } while (c);
        }
    }
}
