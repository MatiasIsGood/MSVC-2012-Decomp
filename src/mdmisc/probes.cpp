// Machine-dependent probes and helper rewrites that are not yet byte-exact.
class Tuple;
struct tagFUNC;
struct tagSYM;
struct tagSYMBOL;

// @ 0x10252b50 open other: TLS reads, libname and several tuple constructors not yet reconstructed
void __fastcall MdmAdjustTlsArrayBaseSafety(Tuple *, int) {}

// @ 0x10252fb0 exact
extern __declspec(thread) int tls_11964;    // one more than the saved registers, it seems
extern __declspec(thread) int tls_11698;    // stack alignment
extern __declspec(thread) int tls_dd14;     // size of the locals
long __fastcall MdmGetRBPLocalOffset(tagFUNC *, long)
{
    long saved = (tls_11964 - 1);
    __assume(saved >= 0);                   // keeps this read first, ahead of the rounding
    return saved * -8 - ((tls_dd14 - 1 + tls_11698) & ~(tls_11698 - 1));
}

// @ 0x10253420 open other: TLS write and list insertion not yet reconstructed
void __fastcall MdmInsertProfileEntry(tagFUNC *, Tuple *) {}

// @ 0x10252be0 open other: symbol walk not yet reconstructed
void __fastcall MdmDeleteTmpVarDef(tagSYM *, Tuple *, int) {}

// @ 0x10253610 open layout: branch order and byte-range idiom not reproduced
unsigned __fastcall MdmOprEncodeCost(Tuple *) { return 0; }

// @ 0x10253690 open other: function walk not yet reconstructed
void __fastcall MdmPatchSetJmps(tagFUNC *) {}

// @ 0x10253490 open other: profile exit insertion not yet reconstructed
void __fastcall MdmInsertProfileExit(tagFUNC *, Tuple *) {}

// @ 0x10252c60 open other: large early-exit rewrite not yet reconstructed
void __fastcall MdmEarlyExits(tagFUNC *) {}

// @ 0x10253030 open other: large profile instrumentation not yet reconstructed
void __fastcall MdmInsertProfileCode(tagFUNC *) {}
