// build: ltcg /Oi /GS /Zc:wchar_t-
// Functions of error.obj, p2symtab.obj and dbg.obj.
#include <stdarg.h>
#include <malloc.h>
#include <string.h>

extern int ___security_cookie;
extern "C" {
void __cdecl __security_check_cookie(void *);
__declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int, unsigned long, const char *, int, unsigned short *, int);
__declspec(dllimport) int __cdecl wcscpy_s(unsigned short *, unsigned int, const unsigned short *);
}
__declspec(noreturn) void __fastcall assert(const unsigned short *, int);
int __fastcall our_ltoaw(long number, unsigned short *out, int capacity, int radix);

static const unsigned short k_error_c[] = L"f:\\dd\\vctools\\compiler\\utc\\src\\common\\error.c";
static const unsigned short k_p2symtab_c[] = L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2symtab.c";

// The compiler's thread state: the debug-info fields and the name buffers.
struct ThreadState {
    char pad_0[0x388];
    unsigned char field_388;                     // 0x388
    char pad_389[0x398 - 0x389];
    unsigned char field_398;                     // 0x398
    char pad_399[0x850 - 0x399];
    void *field_850;                             // 0x850
    char pad_854[0x1858 - 0x854];
    char buf_1858[0x1020];                       // 0x1858
    char buf_2878[0x1020];                       // 0x2878
    char pad_3898[0xdbd4 - 0x3898];
    void *field_dbd4;                            // 0xdbd4
    char pad_dbd8[0xdccc - 0xdbd8];
    void *field_dccc;                            // 0xdccc
    char pad_dcd0[0xdcf4 - 0xdcd0];
    int field_dcf4;                              // 0xdcf4
};
extern __declspec(thread) ThreadState tls_0;

// @ 0x10194010 open 90% regalloc: the switch tree and the %s block come out in another shape; the frame lacks the zero local the original keeps in memory
void __cdecl do_format(unsigned short *buf, int capacity, const unsigned short *format, int flag, va_list args)
{
    unsigned short *end = buf + capacity;
    unsigned short term[1] = { 0 };
    void *wbuf = (void *)1;
    while (*format) {
        int longflag = 0;
        if (*format != L'%') {
            if (buf + 1 >= end) {
                *buf = 0;
                assert(k_error_c, 0x2fc);
            }
            *buf++ = *format++;
            continue;
        }
        for (;;) {
            switch (format[1]) {
            case L'l':
                longflag = 1;
                ++format;
                continue;
            case L'w':
            case L'F':
                ++format;
                continue;
            case L'$': {
                unsigned short c1 = format[2];
                ++format;
                if (c1 == L'p') {
                    if (format[2] != L'D')
                        break;
                    ++format;
                } else if (c1 != L'M' && c1 != L'*' && c1 != L'S') {
                    break;
                }
            }
            // falls into the string case
            case L's': {
                unsigned short *src;
                if (flag && wbuf) {
                    const char *narrow = va_arg(args, const char *);
                    int len = (int)strlen(narrow);
                    unsigned short *w = (unsigned short *)_alloca((len + 1) * sizeof(unsigned short));
                    wbuf = w;
                    MultiByteToWideChar(0xfde9, 0, narrow, -1, w, (int)strlen(narrow) + 1);
                    src = w;
                } else {
                    src = va_arg(args, unsigned short *);
                }
                if (src && *src) {
                    unsigned short *p = src;
                    while (*p++ != term[0])
                        ;
                    int len = (int)(p - src) - 1;
                    if (buf + len >= end) {
                        *buf = 0;
                        assert(k_error_c, 0x2d4);
                    }
                    wcscpy_s(buf, (unsigned int)(end - buf), src);
                    buf += len;
                }
                format += 2;
                wbuf = 0;
                break;
            }
            case L'c': {
                if (buf + 1 >= end) {
                    *buf = 0;
                    assert(k_error_c, 0x2ef);
                }
                *buf++ = (unsigned short)va_arg(args, int);
                format += 2;
                break;
            }
            case L'd':
            case L'x': {
                buf += our_ltoaw(longflag ? va_arg(args, long) : va_arg(args, int), buf,
                                 (int)(end - buf), format[1] != L'd' ? 16 : 10);
                format += 2;
                break;
            }
            default: {
                if (buf + 1 >= end) {
                    *buf = 0;
                    assert(k_error_c, 0x2f8);
                }
                *buf++ = *format;
                ++format;
                break;
            }
            }
            break;
        }
    }
    if (buf + 1 >= end) {
        *buf = 0;
        assert(k_error_c, 0x301);
    }
    *buf = 0;
}

void __cdecl format_wide(unsigned short *buffer, int capacity, const unsigned short *pattern, ...)
{
    va_list args;
    va_start(args, pattern);
    do_format(buffer, capacity, pattern, 0, args);
    va_end(args);
}

void __cdecl format_narrow(unsigned short *buffer, int capacity, const unsigned short *pattern, ...)
{
    va_list args;
    va_start(args, pattern);
    do_format(buffer, capacity, pattern, 1, args);
    va_end(args);
}

// ---------------------------------------------------------------------------
// Undecorating a symbol name (p2symtab.obj)
// ---------------------------------------------------------------------------

struct tagSYMBOL {
    char pad_0[4];
    char *field_4;                              // 0x4: the decorated name
    void *field_8;                              // 0x8
    char pad_c[0x20 - 0xc];
    int field_20;                               // 0x20
    char pad_24[0x34 - 0x24];
    unsigned char field_34;                     // 0x34
};
char *__fastcall cxx_undname_aux(const char *name, int wide);

// @ 0x101193c0 open 56% other: the string cleanup path is rebuilt from the disassembly; the block order and the buffer arithmetic differ
char *__fastcall und_name_aux(tagSYMBOL *sym, int flags, int wide)
{
    char *saved = (char *)tls_0.field_850;
    if (!saved)
        tls_0.field_850 = sym->field_8;
    char *name = sym->field_4;
    if (!name)
        assert(k_p2symtab_c, 0xa01);
    char *result = name;
    if (*name == '?') {
        result = cxx_undname_aux(name, wide);
        if (!*result)
            result = name;
        if (*result == '?' && (((unsigned char *)tls_0.field_850)[0x388] & 4) == 0)
            result = name;
        else if (*result == '?' && (((unsigned char *)tls_0.field_850)[0x388] & 4) != 0) {
            // Clean the decorated name into the thread's second buffer.
            int remaining = 0x1020;
            int started = 0;
            if ((int)strlen(name) >= remaining)
                assert(k_p2symtab_c, 0xa13);
            strcpy_s(tls_0.buf_1858, 0x1020, name + 1);
            char *dot = strchr(tls_0.buf_1858, '.');
            if (!dot)
                assert(k_p2symtab_c, 0xa16);
            *dot = 0;
            char *rest = tls_0.buf_1858;
            tls_0.buf_2878[0] = 0;
            for (;;) {
                dot = strchr(rest, '.');
                char *next = 0;
                if (dot) {
                    next = dot + 1;
                    *dot = 0;
                }
                int len = (int)strlen(rest);
                if (!started) {
                    if (remaining <= len)
                        assert(k_p2symtab_c, 0xa23);
                    started = 1;
                } else {
                    if (remaining <= len + 2)
                        assert(k_p2symtab_c, 0xa26);
                    strcat_s(tls_0.buf_2878, remaining, "::");
                    remaining -= 2;
                }
                strcat_s(tls_0.buf_2878, remaining, rest);
                remaining -= len;
                if (!dot)
                    break;
                rest = next;
                if (*rest == '.')
                    ++rest;
                if (remaining == 0)
                    break;
            }
            if (remaining == 0)
                assert(k_p2symtab_c, 0xa38);
            result = tls_0.buf_2878;
        }
    } else {
        int attr = sym->field_20;
        unsigned char kind = sym->field_34;
        unsigned char *ctx = (unsigned char *)tls_0.field_850;
        if ((attr & 0x200000) && kind == 4 && (attr & 0xc) == 0xc)
            result = name;
        else if ((attr & 0x200000) && kind == 1)
            result = name;
        else if (kind == 4 && (attr & 0x1c) == 0x10) {
            if (ctx[0x398] & 2)
                result = name;
            else
                result = name;
        } else if (kind == 4) {
            if (ctx[0x398] & 2) {
                if (ctx[0x398] & 1)
                    result = name;
            } else {
                result = name;
            }
        } else {
            if (ctx[0x398] & 2) {
                if (ctx[0x398] & 1)
                    result = name;
            } else if (kind == 4) {
                result = name;
            }
        }
    }
    tls_0.field_850 = saved;
    return result;
}

// ---------------------------------------------------------------------------
// Locals of a lexical block (dbg.obj)
// ---------------------------------------------------------------------------

struct tagLOCBLK;

namespace DebugInfoClasses {
class DebugSSymbols {
public:
    void db_symbol(tagSYMBOL *, bool);
private:
    void db_blockstart(tagSYMBOL *, long, long);
    void db_blockend();
    int db_locals(tagSYMBOL *, int);
};
}

struct tagLOCNode {
    short field_0;                              // 0x0
    char pad_2[2];
    void *field_4;                              // 0x4
    tagLOCNode *field_c;                        // 0xc
    tagLOCNode *field_10;                       // 0x10
};

int __fastcall LexicalBlockFindBinaryLocationByFunction(tagLOCNode *, tagSYMBOL *, unsigned *, unsigned *);
extern int g_103f99a4;

// @ 0x100feab0 open 56% other: the tree walk is rebuilt from the disassembly; the std::set lookup and the recursive block walk do not reproduce
int DebugInfoClasses::DebugSSymbols::db_locals(tagSYMBOL *sym, int n)
{
    if (!tls_0.field_dbd4)
        return n;
    int count = 0;
    if (tls_0.field_dcf4)
        count = g_103f99a4 == 0;
    int result = n;
    tagLOCNode *node = (tagLOCNode *)tls_0.field_dbd4;
    short level = node->field_0;
    while (tls_0.field_dbd4) {
        node = (tagLOCNode *)tls_0.field_dbd4;
        if (node->field_0 < level)
            break;
        unsigned lo, hi;
        if (!count) {
            if (LexicalBlockFindBinaryLocationByFunction(node, sym, &lo, &hi)) {
                count = 1;
            } else if (node->field_4 && ((int *)tls_0.field_dccc)[0x39] & 0x80000) {
                // the std::set<tagLOCBLK *> membership test, not reproduced
            }
        }
        if (node->field_4 && node->field_0 > 2 && count) {
            LexicalBlockFindBinaryLocationByFunction(node, sym, &lo, &hi);
            db_blockstart(sym, lo, hi - lo);
        }
        if (node->field_10) {
            tagLOCNode *child = (tagLOCNode *)node->field_4;
            while (child) {
                if (result >= 0x1f4)
                    break;
                ++result;
                db_symbol((tagSYMBOL *)child->field_4, child->field_0 == 1);
                child = (tagLOCNode *)child->field_4;
            }
        } else {
            tls_0.field_dbd4 = node->field_c;
            if (!tls_0.field_dbd4)
                break;
            if (((tagLOCNode *)tls_0.field_dbd4)->field_0 < node->field_0) {
                result = db_locals(sym, result);
                db_blockend();
            }
            continue;
        }
        tls_0.field_dbd4 = node->field_c;
    }
    return result;
}

