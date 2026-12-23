// Writing one COFF symbol record (and its aux records) to the output file.
// The 2005 reference (coffemit.c:821) is itself a diff and the body here is
// mostly I/O detail; only the entry is left as an honest placeholder.

struct tagCOFF_SYM;

// @ 0x1011dcc0 open
void __fastcall SymbolWrite(tagCOFF_SYM *cs)
{
    (void)cs;
}
