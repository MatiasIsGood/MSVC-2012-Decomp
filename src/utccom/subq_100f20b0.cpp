// build: ltcg
// @ 0x100f20b0 open 88% inline: `delete p` gives a 5-byte `call ??3@YAXPAX@Z` thunk where the original has the
// 6-byte `call dword ptr [imp_??3@YAXPAX@Z]`. The compiler predeclares operator delete, so it cannot be redeclared
// dllimport (C2375); defining an inlined forwarder (global or class-specific, via __identifier import) makes LTCG
// fold the ??1CC2 call and the flags argument away (15 bytes), at every /Ob level tried.
// Scalar deleting destructor of CC2 (utccom.obj).
struct CC2 {
    char field_0[16];
    ~CC2();
};

void subq_100f20b0_probe(CC2 *p) { delete p; }
