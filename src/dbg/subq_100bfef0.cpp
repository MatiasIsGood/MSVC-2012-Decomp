// @ 0x100bfef0 open 64% regalloc: the 2005 body is in the 2005 tree (dbg.c 10b1edb0); the 2012 flow is reconstructed (InitLineNumbersForCon, Wvm flag at tls+0x123f4, the first-line search through LinVirtualToLineRange, FindNextInstr/FindNext to fill an empty line, the interval-tree lookup at tls+0x11540/0x11548, LinVirtualToPhysicalExtended + StartNewFileBlock + Append of the {offset,line|0x80000000} record with field_d58/field_544, the 0x59f stop, and the final virtual call + section reset + AddSubsection), but the original keeps a 0x28 frame against our 0x1c and has 115 bytes of cold code, so registers and slots differ

struct tagSOURCEHASH;
struct tagLINERANGE;
struct tagSYMBOL;
class Tuple {
public:
    void *field_0;                 // 0x00
    Tuple *next;                   // 0x04
    int opcode;                    // 0x08
    unsigned char kind;            // 0x0c
    unsigned char flags;           // 0x0d
    unsigned char field_e;         // 0x0e
    unsigned char field_f;         // 0x0f
    int type;                      // 0x10
    int field_14;                  // 0x14
    int field_18;                  // 0x18
    int field_1c;                  // 0x1c
    unsigned short line;           // 0x20
    unsigned short field_22;       // 0x22
    unsigned char field_24;        // 0x24
};
struct tagFLOWGRAPH { void *first, *last; };
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;           // 0x08
    char field_c[0x3c];
    int field_48;                  // 0x48
    char field_4c[0x20];
    int field_6c;                  // 0x6c
};
struct tagBLOCK {
    tagBLOCK *next;                // 0x00
    char field_4[0x18];
    Tuple *first;                  // 0x1c
    Tuple *end;                    // 0x20
};
struct tagSOURCEHASH { unsigned char field_0[4]; };

namespace DebugInfoClasses {

struct DebugSSubsection { char field_0[0x20]; };
class V7DebugSSectionWriter {
public:
    unsigned long AddSubsection(DebugSSubsection &sub);
};

class DebugSLines {
public:
    void *vtable;                  // 0x00
    int field_4;                   // 0x04
    char field_8[4];
    int field_c;                   // 0x0c
    char field_10[0x408];
    int field_418;                 // 0x418
    int field_41c;                 // 0x41c
    int field_420;                 // 0x420
    char field_424[0x108];
    int field_52c;                 // 0x52c
    char field_530[0x14];
    int field_544;                 // 0x544
    char field_548[0x810];
    int field_d58;                 // 0xd58

    void db_lines(V7DebugSSectionWriter &writer, tagFUNC *f, unsigned long x);
private:
    void InitLineNumbersForCon(tagSYMBOL *sym, int a, int b, unsigned long x);
    void StartNewFileBlock(const unsigned short *name, unsigned char a, unsigned char b, unsigned char *hash);
    void AddLineNumber(unsigned off, unsigned long line);
};

} // namespace DebugInfoClasses

using DebugInfoClasses::DebugSLines;
using DebugInfoClasses::DebugSSubsection;
using DebugInfoClasses::V7DebugSSectionWriter;

tagLINERANGE *__fastcall LinVirtualToLineRange(unsigned long line);
unsigned long __fastcall LinVirtualToPhysicalExtended(unsigned long line, unsigned short **file,
                                                     tagSOURCEHASH **hash);
Tuple *__fastcall FindNextInstr(Tuple *t);
Tuple *__fastcall FindNext(Tuple *t, unsigned char kind);
void __fastcall Append(void *buffer, const void *data, unsigned size, void **extra);

extern __declspec(thread) char tls_0[];   // the compiler's thread-local state

struct FileRangeNode { int field_0; FileRangeNode *next; int low; int high; int field_1c; };
struct LineState {
    char field_0[0x11540];
    FileRangeNode *ranges;              // 0x11540
    unsigned field_11544;               // 0x11544
    unsigned highLine;                  // 0x11548
    char field_1154c[0x123f4 - 0x1154c];
    int wvmFlag;                        // 0x123f4
};

// The line numbers of the function: walks the tuple stream and, for each instruction that starts a source
// line, adds {offset, line | 0x80000000 (statement)} to the block of the file the line maps to.
void DebugSLines::db_lines(V7DebugSSectionWriter &writer, tagFUNC *f, unsigned long x)
{
    Tuple *t = ((tagBLOCK *)f->graph->first)->first->next;
    unsigned short *file = 0;
    tagSOURCEHASH *hash = 0;
    int lastLine = 0;
    int off = 0;
    InitLineNumbersForCon((tagSYMBOL *)f->field_0, 0, f->field_6c, x);
    LineState *state = (LineState *)tls_0;
    if (state->wvmFlag == 0) {
        for (Tuple *p = t; p != 0; p = p->next) {
            if (p->line != 0) {
                tagLINERANGE *range = LinVirtualToLineRange(p->line);
                if (range != 0) {
                    unsigned long phys = LinVirtualToPhysicalExtended(p->line, &file, &hash);
                    StartNewFileBlock(file, hash->field_0[0], hash->field_0[1], hash->field_0 + 2);
                    AddLineNumber(0, (phys & 0xffffff) | 0x80000000);
                    break;
                }
            }
        }
    }
    Tuple *p = FindNextInstr(t);
    if (p != 0 && p->line == 0)
        p->line = FindNext(p, 0x17)->line;
    for (; t != 0; t = t->next) {
        if (t->opcode == 0x59f)
            break;
        if (!(t->flags & 1))
            continue;
        unsigned line = t->line;
        if (line == 0)
            continue;
        if (line > state->highLine)
            continue;
        int found = 0;
        for (FileRangeNode *n = state->ranges; n != 0; n = n->next) {
            if (line >= (unsigned)n->low && line <= (unsigned)n->high) {
                found = n->field_1c;
                break;
            }
        }
        unsigned resolved = found + f->field_48;
        if (lastLine != (int)resolved) {
            lastLine = resolved;
            unsigned long phys = LinVirtualToPhysicalExtended(resolved, &file, &hash);
            if (file != (unsigned short *)lastLine) {
                StartNewFileBlock(file, hash->field_0[0], hash->field_0[1], hash->field_0 + 2);
            }
            if (off >= 0) {
                int cl[2];
                cl[0] = off;
                cl[1] = (int)((phys & 0xffffff) | 0x80000000);
                Append(&field_548, cl, 8, 0);
                field_d58++;
                field_544 += 8;
            }
        }
        off += t->field_24;
    }
    ((void (__fastcall *)(DebugSLines *))vtable)(this);
    if (field_418 == 0xc) {
        field_c = 0;
        field_418 = 0;
        field_420 = 0;
        field_52c = 0;
    }
    writer.AddSubsection(*(DebugSSubsection *)&field_4);
}
