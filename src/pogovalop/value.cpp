// Pogo value-profile probes: creation, collection, and lookup.
#include "fleet/pogovalop_s059.h"

char *getmem(unsigned pool, unsigned size);        // 0x10128440, memallo.obj

void __fastcall PogoSwExpandSwitches(tagFUNC *func);
void __fastcall SduUnnestTrees(tagFUNC *func);
void __fastcall PogoAnalyzeVCallProbe(tagFUNC *func, Tuple *tuple);
void __fastcall PogoAnalyzeValueProbe(tagFUNC *func, Tuple *tuple);

// @ 0x1021b270 open frame: the original realigns esp to 8 bytes with an ebp frame and saves ecx; the build uses a leaf-style prologue and pushes esi only at the call site
void __fastcall PogoExpandValueProbes(tagFUNC *func)
{
    PogoSwExpandSwitches(func);
    if (tls_1073c == 2) {
        tagPOGOVALUEPROBE *p = tls_107f0;
        while (p && p->field_28 != 0)
            p = p->next;
        if (p) {
            SduUnnestTrees(func);
            for (p = tls_107f0; p; p = p->next) {
                if (p->field_28 == 0) {
                    Tuple *t = p->tuple;
                    if (t->kind == 0xe)
                        PogoAnalyzeVCallProbe(func, t);
                    else
                        PogoAnalyzeValueProbe(func, t);
                }
            }
        }
        tls_107f0 = 0;
    }
}

// @ 0x1021b240 open regalloc: the original keeps the TLS base in edx and loads fs:2Ch before __tls_index; the build uses eax and reverses the two loads
void __fastcall PogoAppendValueProbe(tagPOGOVALUEPROBE *probe)
{
    tagPOGOVALUEPROBE *head = tls_107f0;
    if (!head) {
        tls_107f0 = probe;
        return;
    }
    tagPOGOVALUEPROBE *last = head->next;
    if (!last->next)
        last->next = probe;
}

// @ 0x1021ad00 forced shrinkwrap off
void __fastcall PogoAddValueProbe(Tuple *tuple, unsigned value)
{
    tagPOGOVALUEPROBE *probe = (tagPOGOVALUEPROBE *)getmem(0, 0x2c);
    probe->tuple = tuple;
    probe->value = value;
    PogoAppendValueProbe(probe);
}
