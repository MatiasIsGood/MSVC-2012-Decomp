// @ 0x100988b0 open 77%
// EhGenFunclet from ehexcept.obj (the 2005 compiler has it too: ehexcept.c EhGenFunclet).
// Compiles the funclet of an OPCATCH / OPPUSHSTATE tuple through the back end once.
#include "tuple.h"

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *head;                    // 0x1c
};
struct tagFUNC {
    char field_0[8];
    tagBLOCK **blocks;              // 0x08
    char field_c[0x20];
    void *funclet;                  // 0x2c
    char field_30[0x18];
    unsigned long firstLine;        // 0x48
    char field_4c[0x98];
    unsigned field_e4;              // 0xe4
};
struct EHCATCH {
    char field_0[0x30];
    tagFUNC *funclet;               // 0x30
};
struct tagEHSTATE {
    char field_0[0x20];
    int field_20;
    char field_24[0x10];
    tagFUNC *func;                  // 0x34
};
struct tagEHINFO {
    EHCATCH *f00;                   // 0x00
    tagEHSTATE *state;              // 0x04
};

class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe, NoCodeGenPass;
extern __declspec(thread) int tls_123f4;         // Wvm_flag: non-zero for WVM functions
extern __declspec(thread) int tls_dd44;          // VolatileOpsConverted
extern __declspec(thread) int tls_dcf4;
extern __declspec(thread) int tls_dd00;
extern __declspec(thread) unsigned long tls_dcb0, tls_dcbc;  // LineNumber, LineOffset

int EhMdGenFunclet(Tuple *t);
void MscRemoveDeadArguments(tagFUNC *);
void MscConvertVolatileOps(tagFUNC *);
void MscSetSkipLinenumber(tagFUNC *);
void Lower(tagFUNC *);
void EhgColor(tagFUNC *);
void FgDoLateFlowOpts(tagFUNC *, int);
void LoFinalLower(tagFUNC *);
void WvmFuncInit(tagFUNC *);
void WvmCanon(tagFUNC *);
void WvmTypeTmps(tagFUNC *);
void WvmLower(tagFUNC *);
void WvmCalculateStackLevels(tagFUNC *);

int EhGenFunclet(Tuple *t)
{
    tagFUNC *fn;
    int vol;

    if (tls_123f4) {
        if (t->opcode == 0x57e) {
            EHCATCH *c = ((tagEHINFO *)t->field_3c)->f00;
            fn = c->funclet;
            MscSetSkipLinenumber(fn);
            Tuple::SetLinenumbers(fn->blocks[0]->head, 0);
        } else {
            tls_dcb0 = 0;
            tls_dcbc = 0;
            tagFUNC *owner = ((tagEHINFO *)t->field_3c)->state->func;
            if (owner->field_e4 & 0x100000)
                return 0;
            owner->field_e4 |= 0x100000;
            fn = ((tagEHINFO *)t->field_3c)->state->func;
        }
        if (!NoCodeGenPass.value)
            MscRemoveDeadArguments(fn);
        vol = tls_dd44;
        MscConvertVolatileOps(fn);
        tls_dd44 = 1;
        if (tls_123f4) {
            WvmFuncInit(fn);
            WvmCanon(fn);
            WvmTypeTmps(fn);
            WvmLower(fn);
            if (!NoCodeGenPass.value)
                WvmCalculateStackLevels(fn);
        } else {
            if (!NoCodeGenPass.value) {
                if (tls_dcf4) {
                    int wvm = !FWvmSafe.value;
                    tls_dd00 = 1;
                    tls_dcf4 = 0;
                    Lower(fn);
                    tls_dd00 = wvm == 0;
                    tls_dcf4 = wvm;
                }
                EhgColor(fn);
                FgDoLateFlowOpts(fn, 0);
                LoFinalLower(fn);
            }
        }
        tls_dd44 = vol;
        return 1;
    }
    vol = tls_dd44;
    int result = EhMdGenFunclet(t);
    tls_dd44 = vol;
    return result;
}
