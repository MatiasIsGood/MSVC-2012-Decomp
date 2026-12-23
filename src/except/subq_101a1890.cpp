// SehAddOptConstraints (except.obj): adds the optimiser constraints for the variables an SEH filter touches.
#include "tuple.h"

struct tagSEHINFO;
struct tagEXCNODE {
    tagEXCNODE *next;       // 0x00
    tagSEHINFO *ti;         // 0x04
};
extern tagEXCNODE *Exception_Stack;
extern tagEXCNODE *Exception_free;
struct tagSEHINFO {
    unsigned flags;         // 0x00
    int field_4;            // 0x04
    int kind;               // 0x08
    int field_c;            // 0x0c
    int field_14;           // 0x14
    Tuple *lblFinally;      // 0x1c
    Tuple *lblFilter;       // 0x28
};
struct tagBLOCK {
    tagBLOCK *next;         // 0x00
    char field_4[0x18];
    Tuple *first;           // 0x1c
};
struct tagGRAPH {
    tagBLOCK *first;        // 0x00
};
struct tagFUNC {
    char field_0[8];
    tagGRAPH *graph;        // 0x08
};
extern int PogoFlag;
extern int FWvmManagedNative;

extern "C" void *__fastcall getmem(int pool, int size);
tagSEHINFO *__fastcall current_try();
void __fastcall except_push(tagSEHINFO *ti);
void __fastcall except_pop();
void __fastcall MakeOnError(Tuple *label, Tuple *t, int flag);
int __fastcall SehSymIsFilterDef(Tuple *s);
void __fastcall SehLookAssignsInFilter(Tuple *t);

// @ 0x101a1890 open 10% other: ported the 2005 skeleton (except.c:746); the 2012 binary is 2128 bytes and dispatches differently (per-opcode MakeBranch/GetRegion/set_region blocks), so only the tuple loops and the try/filter/finally bookkeeping overlap
void __fastcall SehAddOptConstraints(tagFUNC *f)
{
    Tuple *t;
    int nTry = 0;
    int nFilter = 0;
    int nFin = 0;
    int bal = 0;
    Tuple *g;
    Tuple *tgt;

    for (t = f->graph->first->first; t != 0; t = t->next)
        if (t->opcode == 0x590)
            t->field_24 = 0;
    for (t = f->graph->first->first; t != 0; t = t->next) {
        switch (t->opcode) {
        case 0x2bf:
            tgt = (Tuple *)t->field_2c;
            t->field_24 = 1;
            break;
        case 0x2c0:
        case 0x2c7:
            if (nTry != 0) {
                tagSEHINFO *ti = current_try();
                ti->flags &= ~8u;
                --nFin;
            }
            break;
        case 0x2cf: {
            tagSEHINFO *ti = (tagSEHINFO *)t->field_2c;
            tagEXCNODE *n = Exception_free;
            ++nTry;
            ti->flags &= ~0xcu;
            if (n == 0) {
                n = (tagEXCNODE *)getmem(0, 8);
            } else {
                Exception_free = n->next;
            }
            n->next = Exception_Stack;
            n->ti = ti;
            Exception_Stack = n;
            MakeOnError(ti->lblFinally, t, 1);
            if (ti->kind == 1) {
                SehLookAssignsInFilter(ti->lblFilter);
                MakeOnError(ti->lblFilter, t, 1);
            }
            if (FWvmManagedNative != 0)
                MakeOnError((Tuple *)ti->field_14, t, 1);
            break;
        }
        case 0x2d0: {
            tagSEHINFO *ti = (tagSEHINFO *)t->field_2c;
            --nTry;
            MakeOnError(ti->lblFinally, t, 1);
            if (ti->kind == 1)
                MakeOnError(ti->lblFilter, t, 1);
            break;
        }
        case 0x2d1:
            current_try()->flags |= 8;
            ++nFin;
            break;
        case 0x2d2:
            current_try()->flags &= ~8u;
            --nFin;
            except_pop();
            break;
        case 0x2d3:
            current_try()->flags |= 8;
            break;
        case 0x2d4:
            current_try()->flags &= ~8u;
            except_pop();
            break;
        case 0x2d5:
            current_try()->flags |= 4;
            ++nFilter;
            break;
        case 0x2d7:
            current_try()->flags &= ~4u;
            --nFilter;
            break;
        default:
            break;
        }
    }
}


