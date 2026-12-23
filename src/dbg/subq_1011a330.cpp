// @ 0x1011a330 open 82% regalloc: flag chain reconstructed from merge targets; the original has 0x18-byte frame (ours 0x14), keeps the entry flags in a temp and lays the or-blocks out of line; 466 vs 519 hot bytes
// DebugInfoClasses::DebugSSymbols::db_frameproc: writes the S_FRAMEPROC (0x1012) record of a
// function and remembers where the flags word went, for db_frameproc_update.
struct tagSYMBOL {
    char field_0[0x5c];
    unsigned field_5c;        // 0x5c
    char field_60[0x18];      // 0x60
    unsigned field_78;        // 0x78
    unsigned field_7c;        // 0x7c
    char field_80[0xd];       // 0x80
    unsigned char field_8d;   // 0x8d
};
struct tagBLOCK {
    char field_0[0x20];
    unsigned field_20;        // 0x20
};
struct tagFUNC {
    tagBLOCK *entry;          // 0
    char field_4[0x5c];
    unsigned field_60;        // 0x60
    unsigned field_68;        // 0x68
    char field_6c[4];
    unsigned field_70;        // 0x70
    char field_74[0x70];
    unsigned flags;           // 0xe4
};
struct tagMOD {
    char field_0[0x396];
    unsigned char field_396;  // 0x396
};

extern __declspec(thread) tagFUNC *tls_dccc;
extern __declspec(thread) tagMOD *tls_850;
extern __declspec(thread) int tls_123f4;
extern __declspec(thread) int tls_ebdc;
unsigned MdmCvFrameProcFlags();

namespace DebugInfoClasses {
class SymbolBuffer {
public:
    char pad_0[0x410];
    void AppendWord(unsigned short word);
};
class DebugSSymbols {
public:
    virtual ~DebugSSymbols(); // vptr at 0
    int kind;                 // 4
    SymbolBuffer bytes;       // 8
    int field_418;            // 0x418
private:
    void db_frameproc(tagSYMBOL *fn);
};

static __forceinline void AppendDWord(SymbolBuffer &buffer, unsigned long value)
{
    const unsigned short *words = (const unsigned short *)&value;
    buffer.AppendWord(words[0]);
    buffer.AppendWord(words[1]);
}

void DebugSSymbols::db_frameproc(tagSYMBOL *fn)
{
    unsigned ff = tls_dccc->flags;
    unsigned flags = 0;
    if (ff & 0x200) flags |= 1;
    if (ff & 0x20) flags |= 2;
    if (tls_dccc->entry->field_20 & 0x400) flags |= 0x10;
    if (fn->field_5c & 0x2080) flags |= 0x20;
    if (ff & 0x4000000) flags |= 0x80;
    int idx = tls_123f4;
    if (ff & 0x1000) flags |= 0x2000;
    if (ff & 0x8a00000) {
        flags |= 0x100;
        if (tls_ebdc == 0 && idx == 0) flags |= 0x400;
    }
    if (ff & 0x800) flags |= 0x800;
    if (ff & 0x40) flags |= 0x1000;
    flags |= 0x200;
    if (fn->field_8d & 1) flags |= 0x800;
    if (idx == 0 && (ff & 8)) flags |= 0x1000;
    if (tls_dccc->entry->field_20 & 0x10000000) flags |= 0x2000;
    if (tls_850->field_396 & 1) {
        if (tls_dccc->field_68) flags |= 0x400;
    }
    flags |= MdmCvFrameProcFlags();
    SymbolBuffer &buffer = bytes;
    buffer.AppendWord(0x1c);
    buffer.AppendWord(0x1012);
    AppendDWord(buffer, tls_dccc->field_70);
    AppendDWord(buffer, 0);
    AppendDWord(buffer, 0);
    AppendDWord(buffer, tls_dccc->field_60 * 4);
    AppendDWord(buffer, 0);
    buffer.AppendWord(0);
    fn->field_78 = flags;
    fn->field_7c = field_418;
    AppendDWord(buffer, flags);
}
}


