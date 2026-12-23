// build: /GS
#include "list.h"
#include "accessors.h"

CHECKED_READ(flags3)

extern int utcIsPrint(unsigned c);
extern int csize(void *p);
extern void *getmem(unsigned size, unsigned flag);
extern void *p2malloc(unsigned size);
extern unsigned short *__NMSG_TEXT(int n);
extern void dbprintw(const unsigned short *fmt, ...);
extern int fprintf(void *f, const char *fmt, ...);

extern "C" __declspec(dllimport) int fclose(void *f);
extern "C" __declspec(dllimport) void *_wfsopen(const unsigned short *name, const unsigned short *mode, int flags);
extern "C" __declspec(dllimport) int WideCharToMultiByte(unsigned cp, unsigned flags, const unsigned short *s, int len,
                                                         char *dst, int dstlen, const char *def, int *used);
extern "C" __declspec(dllimport) int _vsnwprintf_s(unsigned short *dst, unsigned size, unsigned count,
                                                   const unsigned short *fmt, char *ap);
extern "C" __declspec(dllimport) void free(void *p);

extern void UncMaxStrLenInCodepage(void *s);
extern void PrintToBuffer(void *s);
extern int ModListHead;
extern int DeferSymbolEmission;
extern void __fastcall LiFSetNewFile();
extern int __cdecl _snprintf_s(char *buf, unsigned size, unsigned count, const char *fmt, ...);
extern "C" __declspec(dllimport) int _fgetc(void *f);
extern "C" __declspec(dllimport) int _ungetc(int c, void *f);
extern "C" __declspec(dllimport) int fseek(void *f, long off, int whence);
extern "C" __declspec(dllimport) char *fgets(char *buf, int n, void *f);
extern "C" __declspec(dllimport) char *strchr(const char *s, int c);
extern "C" __declspec(dllimport) long ftell(void *f);
extern char g_10028500[];
extern char g_100286b0[];
extern char g_100286b8[];
extern char g_100286c0[];
extern char g_100286cc[];
extern char g_100286d8[];
extern char g_100286e4[];
extern char g_100163b1[];
extern char g_10028320[];
extern char g_1001648c[];
extern unsigned short g_100176d8[];
extern char g_10028514[];
extern char g_10028520[];
extern char g_10028530[];
extern char g_10028538[];
extern char g_1002853c[];
extern char g_10028540[];
extern char g_10028548[];
extern char g_10028574[];
extern char g_10028578[];
extern char g_10028618[];
extern char g_1002862c[];
extern char g_10028634[];
extern char g_10028638[];
extern char g_10028644[];
extern char g_1002864c[];
extern char g_10028650[];
extern char g_10028654[];
extern char g_10028664[];
extern char g_1002866c[];
extern char g_10028674[];
extern char g_10028750[];
extern char g_100176dc[];
extern char g_10028460[];
extern char g_100284d0[];
extern char g_100284d4[];
extern char g_100284d8[];
extern char g_100284dc[];
extern char g_100284e0[];
extern char g_100284e4[];
extern char g_100284ec[];
extern char g_100284f0[];
extern char g_100284f4[];

struct initil {
    char field_0[8];
    int kind;
    char field_c[2];
    short size;
    char data[1];
};

struct tagBLOCK {
    char field_0[0x1c];
    void *first;
    void *last;
};

struct tagFUNC {
    char field_0[8];
    tagBLOCK *blocks;
    char field_c[0xa0];
    int field_b8;
    char field_bc;
    char field_bd[0x10];
    int field_d0;
    int field_d4;
};

Tuple *LiPrintInstr(Tuple *a, struct tagFUNC *f, Tuple *b, long *c);

struct tagSYMBOL {
    char field_0[0x34];
    char flags;
    char flags2;
    char flags3;
    char field_37[4];
    int storage;
};

// @ 0x101cf160 open 67%
// type: tagSYMBOL field offsets and the segment-end / masm-size helper sequence are only partially known.
void LiPrintExtern(tagSYMBOL *sym)
{
    if (!(Read_flags3(sym) & 1) && !(Read_flags3(sym) & 4) && tls_0.module->field_394) {
        tls_0.segment = (tagSYMBOL *)LiPrintSegEnd(tls_0.segment, tls_0.segment);
        const char *sz;
        if (sym->flags == 4)
            sz = g_100285d0;
        else
            sz = LiSizeToMasmSz(sym->storage & 0x1f, *(short *)(sym->field_0 + 0x1c));
        if (!sz)
            sz = LiSizeToMasmSz(1, 0);
        tls_0.column += LiPrint(g_100285d8, sz);
        tls_0.column = 0;
        LiSetColumn(8);
        tls_0.column += LiPrint(g_100285e0, list_namestring(sym));
        if (*(char **)((char *)sym + 4) && **(char **)((char *)sym + 4) == '?')
            LiUndnameComment(sym, 1);
        tls_0.column = 0;
        LiPrint(szNewline);
    }
}

// @ 0x101cf2a0 open
// other: the float/double branches and their column/count printing are too intricate to reproduce byte-for-byte.
void LiPrintFloatObject(int size, char *data, long value)
{
    if (size != 0x1004) {
        LiSetColumn(8);
        tls_0.column += LiPrint(g_10028650);
        LiSetColumn(0x10);
        if (size != 1)
            tls_0.column += LiPrint(g_10028638, size);
        tls_0.column += LiPrint(g_10028654, *(int *)data, *(int *)(data + 4));
        if (size != 1)
            tls_0.column += LiPrint(g_1002853c);
        LiSetColumn(0x30);
        LiStartComment();
    } else {
        LiSetColumn(8);
        tls_0.column += LiPrint(g_10028634);
        LiSetColumn(0x10);
        if (size != 1)
            tls_0.column += LiPrint(g_10028638, size);
        tls_0.column += LiPrint(g_10028644, *(int *)data);
        if (size != 1)
            tls_0.column += LiPrint(g_1002853c);
        LiSetColumn(0x30);
        LiStartComment();
    }
    tls_0.column += LiPrint(g_1002864c, value);
}

// @ 0x101cf3f0 open
// other: initil has many type-specific print paths; the full switch is not yet reconstructed.
long LiPrintInit(initil *p)
{
    return 0;
}

// @ 0x101cf680 open
// other: printable-character grouping with quote handling; the column-limit logic is not yet exact.
void LiPrintInitData(char *data, int count)
{
    LiSetColumn(8);
    tls_0.column += LiPrint(g_10028618);
    LiSetColumn(0x10);
    if (tls_0.column > 0x48)
        tls_0.column = 0x47;
    for (; count; --count) {
        unsigned char c = (unsigned char)*data++;
        if (utcIsPrint(c))
            tls_0.column += LiPrint(g_1002862c, c);
    }
    tls_0.column = 0;
    LiPrint(szNewline);
}

// @ 0x101cf830 open
// other: the initil type switch and float/size printing paths are not yet reconstructed.
void LiPrintInitObject(initil *p)
{
    if (p->kind == 5) {
        if (p->size == 4) {
            LiPrintFloatObject(0x1004, p->data, *(long *)p->data);
            return;
        }
        if (p->size == 8) {
            LiPrintFloatObject(0x1008, p->data, *(long *)p->data);
            return;
        }
    }
    LiSetColumn(8);
    tls_0.column += LiPrint(g_10028320, 0);
    LiSetColumn(0x10);
    if (p->data[1] > 1)
        tls_0.column += LiPrint(g_10028638, p->data[1]);
    tls_0.column += LiPrint(g_1002862c, *(unsigned short *)p->data);
    if (p->data[1] > 1)
        tls_0.column += LiPrint(g_1002853c);
}

// @ 0x101cfb10 open
// type: Tuple/tagFUNC field layout for instruction operands is only partially known.
Tuple *LiPrintInstr(tagFUNC *f, Tuple *a, long *c)
{
    return a;
}

// @ 0x101cef70 open
// type: tagBLOCK/tagFUNC field layout and the csize-based instruction counting are only partially known.
void LiPrintBlock(tagFUNC *f, tagBLOCK *block, long n)
{
    int count = 0;
    for (void *p = block->first; p != block->last; p = *(void **)((char *)p + 4))
        count += csize(p);
    tls_0.column = 0;
    LiPrint(szNewline);
    LiStartComment();
    tls_0.column += LiPrint(g_10028514, f->field_b8);
    tls_0.column += LiPrint(g_10028548, count, n);
    tls_0.column = 0;
    LiPrint(szNewline);
    tls_0.column = 0;
    LiPrint(szNewline);
}

// @ 0x101d0130 open
// other: uninitialised-symbol reporting has many size/format branches that are not yet reconstructed.
void LiPrintUninit(tagSYMBOL *sym)
{
    LiStartComment();
    tls_0.column += LiPrint(g_10028320, 0);
    tls_0.column = 0;
    LiPrint(szNewline);
}

// @ 0x101d0400 open
// other: varargs formatting with dynamic buffer growth and WideCharToMultiByte is not yet reconstructed.
int LiPrintW(const unsigned short *fmt, ...)
{
    unsigned short small[0x200];
    int n = _vsnwprintf_s(small, 0x200, -1, fmt, (char *) &fmt + 4);
    if (n == -1) {
        unsigned short *big = (unsigned short *)p2malloc(0x400);
        n = _vsnwprintf_s(big, 0x400, -1, fmt, (char *) &fmt + 4);
        if (n != -1) {
            char *out = (char *)p2malloc(0x400);
            WideCharToMultiByte(0, 0, big, -1, out, 0x400, 0, 0);
            if (ModListHead)
                PrintToBuffer(out);
            else
                fprintf(0, g_10028320, out);
            free(out);
            free(big);
        }
    }
    return n;
}

// @ 0x101d0610 open
// type: the source-file list (TLS 0x6b8/0x6e0/0x9894) and its fields are only partially known.
struct SourceFile {
    void *link;
    unsigned short *name;
    void *stream;
    int lineBase;
    char flags[4];
};

void LiSetCurSource(unsigned short *name)
{
    SourceFile *&cur = *(SourceFile **)((char *)&tls_0 + 0x6b4);
    if (cur)
        tls_0.listingFile = cur;
    if (!cur || cur->name != name) {
        cur = (SourceFile *)getmem(0x18, 4);
        cur->name = name;
        if (*name != 0x2a) {
            cur->stream = _wfsopen(name, (const unsigned short *)g_1001648c, 0x40);
            if (!cur->stream) {
                dbprintw(__NMSG_TEXT(0x10e), name);
                dbprintw(g_100176d8);
            }
        }
    }
    tls_0.listingFile = cur->stream;
}

// @ 0x101cec80 open
// type: tagSYMBOL segment-kind / class fields and the funcTable vtable call are only partially known.
tagSYMBOL *LiMdMasmPrintSegDef(tagSYMBOL *seg, int flag)
{
    LiStateExtra &e = *(LiStateExtra *)&tls_0;
    if (!seg)
        return seg;
    if (seg != tls_0.segment)
        tls_0.segment = (tagSYMBOL *)LiPrintSegEnd(tls_0.segment, seg);
    int kind = *(signed char *)((char *)seg + 0x4b);
    if (kind == 0) {
        e.field_dcb0 = 0;
        return seg;
    }
    tagSYMBOL *p = seg;
    if (kind != 1 && kind != 3 && kind != 7) {
        char t = *(char *)((char *)seg + 0x62);
        if (t != 5 && t != 8)
            p = *(tagSYMBOL **)((char *)seg + 0x5e);
    }
    LiStartComment();
    if (*(int *)((char *)seg + 4) == 0)
        LiPrint(g_100286c0);
    else
        LiPrint(g_100286cc, MdGetSegName(seg));
    if (e.field_dcb0)
        LiFSetNewFile();
    LiPrint(g_100286d8, MdGetSegName(p));
    if (flag) {
        int lim = e.field_11698;
        if (lim > *(int *)((char *)p + 0x43))
            lim = *(int *)((char *)p + 0x43);
        LiPrint(g_100286e4, LiAlignToSz((char *)p + 0x3b, lim));
    }
    tls_0.column = 0;
    LiPrint(szNewline);
    return seg;
}

// @ 0x101ce8b0 open
// other: the source-line cache (fgetc/fseek/fgets/ftell) and BOM handling are not yet reconstructed byte-for-byte.
int LiGetSrcLine(char *buf, unsigned long line)
{
    LiStateExtra &e = *(LiStateExtra *)&tls_0;
    if (*(char *)((char *)tls_0.source + 0x15))
        return _snprintf_s(buf, 0x800, -1, g_10028500, *(void **)((char *)tls_0.source + 4));
    if (!e.field_9884)
        return 0;
    if (*(int *)((char *)e.field_9884 + 8) == 0) {
        int c = _fgetc(e.field_9884);
        _ungetc(c, e.field_9884);
    }
    if (**((unsigned short **)((char *)tls_0.source + 8) + 1) == 0xffef)
        return 0;
    if (**((unsigned short **)((char *)tls_0.source + 8) + 1) == 0xfeff)
        return 0;
    if (line > (unsigned long)e.field_988c) {
        e.field_988c = 0;
        e.field_9888 = 0;
    }
    if ((long)line >= e.field_9890) {
        fseek(e.field_9884, e.field_9888, 0);
        e.field_9890 = e.field_988c;
    }
    if (!fgets(buf, 0x800, e.field_9884))
        return 0;
    if (!strchr(buf, '\n')) {
        size_t n = 0;
        while (buf[n]) ++n;
        if (n == 0x7ff)
            buf[0x7ff] = '\n';
    }
    if (e.field_988c == 0)
        e.field_9888 = ftell(e.field_9884);
    e.field_988c = line;
    char *cr = strchr(buf, '\r');
    if (cr)
        *(unsigned short *)cr = '\n';
    return 1;
}
