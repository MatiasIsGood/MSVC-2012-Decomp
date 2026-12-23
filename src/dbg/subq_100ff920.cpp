// @ 0x100ff920 open 33% partial: only the prologue and the plain call sequence are written; the DebugSSectionWriter/DebugSSymbols members and the four destructor paths are not reconstructed
// DbgInitModuleDebugInfo(MODULE *m): per-module debug info setup from dbg.obj.
// Partial first draft: the prologue and the plain calls; the section-writer members are not
// reconstructed yet.
struct tagSYMBOL;
struct MODULE {
    char field_0[0x2e8];
    tagSYMBOL *field_2e8;
    char field_2ec[0x90];
    void *strtab;               // 37c
    void *filehash;             // 380
    char field_384[0x10];
    unsigned flags;             // 394
};
struct DebugSSymbols {
    char field_0[0x428];
};
struct DebugSSectionWriter {
    char field_0[0x1438];
    void __fastcall Signature();
};
void Reset();
int db_objname(DebugSSymbols *, MODULE *);
int db_compile3(DebugSSymbols *, MODULE *);
void __fastcall db_signature(DebugSSectionWriter *);
void __fastcall AddSubsection(DebugSSectionWriter *, void *);
void __fastcall PadLastSubsection(DebugSSectionWriter *);
void __fastcall EmitSection(DebugSSectionWriter *);
void DbgEmitAllFileNames();
void __fastcall db_envblock(DebugSSymbols *);

extern "C" void __fastcall DbgInitModuleDebugInfo(MODULE *m)
{
    DebugSSectionWriter writer;
    DebugSSymbols syms;
    Reset();
    db_objname(&syms, m);
    db_compile3(&syms, m);
    if (!(m->flags & 0x1000)) {
        writer.Signature();
        AddSubsection(&writer, &syms);
        PadLastSubsection(&writer);
        EmitSection(&writer);
    }
    else {
        db_envblock(&syms);
        DbgEmitAllFileNames();
    }
}
