// More region helpers (rgn.obj). The compiled symbols are named after each
// function's address so the check can find them while they are open.
#define RgnBacktrackFromLabelForRgnTup sub_101e4160
#define RgnBacktrackFromInstrForRgnTup sub_101e40f0
#define RgnDeadCatch sub_101e41f0
#define RgnMakeReturnStubForLocalUnwind sub_101e4300

void* __fastcall RgnBacktrackFromLabelForRgnTup(void* t);
// @ 0x101e40f0 open other: walks back from an instruction to a region tuple
void* __fastcall RgnBacktrackFromInstrForRgnTup(void* t)
{
    (void)t;
    return 0;
}

void __fastcall RgnDeadCatch(void* r);
// @ 0x101e4300 open other: builds a return stub for local unwind (large switch on iltype)
void* __fastcall RgnMakeReturnStubForLocalUnwind(void* a, void* b, void* c, void* d)
{
    (void)a; (void)b; (void)c; (void)d;
    return 0;
}
