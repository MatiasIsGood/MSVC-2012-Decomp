// build: /GS /Zc:wchar_t-
// Three functions of three object files: p2type (getattr.obj), WriteReloc (coffemit.obj) and
// PtInlDupInlineeBlock (ptinl.obj). Each declares what it needs locally.

#include "coffemit.h"

// ---------------------------------------------------------------------------------------------------------------
// getattr.obj: a packed type descriptor into a TupleType.

enum TyBaseType { TyNone = 0, TyStruct5 = 5, TyStruct6 = 6 };
enum TyFEAlign { DefaultAlign = 0 };

class TupleType {
    void Init(TyBaseType, unsigned short, TyFEAlign);
    friend TupleType __fastcall p2type(unsigned, unsigned long, unsigned short, unsigned short);
public:
    unsigned bits;
    TupleType() {}
    ~TupleType() {}
};

extern const TupleType g_103e7378, g_103e737c, g_103e7380, g_103e7384, g_103e7388;
extern const TupleType g_103e738c, g_103e7390, g_103e7394, g_103e7398;
extern __declspec(thread) unsigned tls_dca0, tls_dca4;
TupleType ParsePackLength(unsigned long, unsigned short, unsigned short);
__declspec(noreturn) void assert(const unsigned short *, int);

// @ 0x100be420 open 67% inline: the profiled build inlines Init at the hot case 3; ours calls it everywhere, and the dead align argument is 0 rather than the return buffer
TupleType __fastcall p2type(unsigned kind, unsigned long size, unsigned short, unsigned short)
{
    TupleType type = g_103e7378;
    TupleType t;
    switch (kind) {
    case 0: break;
    case 1: type.bits = 0x1000 | (size & 0xfff); break;
    case 2: type.bits = 0x2000 | (size & 0xfff); break;
    case 3: case 11: case 12:
        type.bits = ((tls_dca0 >> 12) & 0x1f) << 12 | (size & 0xfff);
        break;
    case 4:
        t.Init((TyBaseType)((tls_dca4 >> 12) & 0x1f), (unsigned short)size, DefaultAlign);
        type = t;
        break;
    case 5: case 10:
        t.Init(TyStruct5, (unsigned short)size, DefaultAlign);
        type = t;
        break;
    case 6:
        t.Init(TyStruct6, (unsigned short)(size < 0x1000 ? size : 0), DefaultAlign);
        type = t;
        break;
    case 7:
        if (size) {
            t.Init(TyStruct6, (unsigned short)size, DefaultAlign);
            type = t;
        } else
            type = g_103e7394;
        break;
    case 13: type = ParsePackLength(size, 0, 0); break;
    case 14: type = g_103e7398; break;
    case 17: type = g_103e7384; break;
    case 18: type = g_103e7380; break;
    case 19: type = g_103e737c; break;
    case 20: type = g_103e7388; break;
    case 21: type = g_103e7390; break;
    case 22: type = g_103e738c; break;
    default: assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\getattr.c", 0x3e4);
    }
    return type;
}

// ---------------------------------------------------------------------------------------------------------------
// coffemit.obj: write a section's relocation records into a buffer, or out to the object file.

extern "C" __declspec(dllimport) void *__cdecl memcpy(void *, const void *, unsigned);
#include <stdio.h>
extern FILE *g_103e6fa8;
extern void (__fastcall *g_103e6fb8)(int, const unsigned short *, int);
extern const unsigned short g_10016428[];

#pragma pack(push, 2)
struct _IMAGE_RELOCATION {
    unsigned long VirtualAddress;
    unsigned long SymbolTableIndex;
    unsigned short Type;
};
#pragma pack(pop)

struct tagCOFF_RELOC {
    unsigned used;
    unsigned capacity;
    tagCOFF_RELOC *next;
    _IMAGE_RELOCATION entries[1];
};

struct RelocBuf {
    RelocBuf *next;
    char field_4[0xc];
    tagCOFF_RELOC *relocations;
};

struct tagIFILE {
    RelocBuf *first;
};

// @ 0x100f64a0 open 78% regalloc: buffer lands in edi not ebx, value stays in a register where the original reloads it, and the frame is 4 bytes smaller
unsigned long __fastcall WriteReloc(tagCOFF_PHYSSECT *sect, unsigned long value, char *buffer)
{
    unsigned long total = 0;
    int failed;
    if (!sect->relocations)
        return 0;
    if (sect->relocations >= 0xffff) {
        _IMAGE_RELOCATION head;
        head.VirtualAddress = sect->relocations + 1;
        head.SymbolTableIndex = 0;
        head.Type = 0;
        if (buffer) {
            memcpy(buffer, &head, sizeof(head));
            buffer += sizeof(head);
            total = sizeof(head);
        } else {
            failed = fwrite(&head, sizeof(head), 1, g_103e6fa8) != 1;
            if (failed)
                g_103e6fb8(14, g_10016428, 0xec8);
        }
    }
    if (!sect->relocations)
        return total;
    RelocBuf *first = ((tagIFILE *)sect->file)->first;
    if (first) {
        RelocBuf *node = first;
        do {
            node = node->next;
            tagCOFF_RELOC *chunk = node->relocations;
            if (chunk) {
                tagCOFF_RELOC *end = chunk;
                do {
                    chunk = chunk->next;
                    unsigned n = chunk->used;
                    do {
                        --n;
                        chunk->entries[n].VirtualAddress += value;
                    } while (n);
                    if (buffer) {
                        memcpy(buffer, chunk->entries, chunk->used * sizeof(_IMAGE_RELOCATION));
                        buffer += chunk->used * sizeof(_IMAGE_RELOCATION);
                        total += chunk->used * sizeof(_IMAGE_RELOCATION);
                    } else if (fwrite(chunk->entries, sizeof(_IMAGE_RELOCATION), chunk->used, g_103e6fa8) != chunk->used) {
                        g_103e6fb8(14, g_10016428, 0xedc);
                    }
                } while (chunk != end);
            }
        } while (node != first);
    }
    return total;
}

// ---------------------------------------------------------------------------------------------------------------
// ptinl.obj: duplicate the block that starts an inlinee, for partial inlining.

struct tagARC;

class Tuple {
public:
    void *vtable;        // 0x00
    Tuple *next;         // 0x04
    int opcode;          // 0x08
    unsigned char kind;  // 0x0c
    unsigned char flags; // 0x0d
    unsigned char field_e;
    unsigned char condition;
    int type;            // 0x10
    int field_14;        // 0x14
    Tuple *prev;         // 0x18

    static Tuple *MakeBlock();
    static void InsertAfter(Tuple *where, Tuple *t);
    static Tuple *CopyUniqueList(Tuple *t, Tuple **tail);
    static Tuple *MakePragma(unsigned long op);
    static void InsertListAfter(Tuple *where, Tuple *list, Tuple *tail);
    static Tuple *GetListTail(Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void Remove(Tuple *t, int how);
};

struct tagBLOCK {
    tagBLOCK *next;        // 0x00
    tagBLOCK *prev;        // 0x04
    tagARC *incoming;      // 0x08
    tagARC *outgoing;      // 0x0c
    tagBLOCK *nextDFO;     // 0x10
    char field_14[4];      // 0x14
    unsigned flags;        // 0x18
    Tuple *first;          // 0x1c
    Tuple *last;           // 0x20
};

struct tagARC {
    tagARC *nextOut;       // 0x00
    tagARC *nextIn;        // 0x04
    tagBLOCK *source;      // 0x08
    tagBLOCK *sink;        // 0x0c
};

struct tagFUNC;

tagBLOCK *FgInsertBlock(tagFUNC *func, tagBLOCK *block, Tuple *a, Tuple *b);
tagARC *FgAddArc(tagFUNC *func, tagBLOCK *src, tagBLOCK *dst);
void PtInlDeleteBlockStartEnd(tagBLOCK *block);

extern __declspec(thread) int tls_dd30;

// @ 0x10044900 open 92% regalloc: block and the new block trade ebx/edi, and the frame is 4 bytes smaller
void __fastcall PtInlDupInlineeBlock(tagFUNC *func, tagBLOCK *block)
{
    Tuple *dup = Tuple::MakeBlock();
    Tuple::InsertAfter(block->first->prev, dup);
    tagBLOCK *nw = FgInsertBlock(func, block, dup, block->first);
    block->last->prev->next = 0;
    Tuple *t = block->first->next;
    if (t->kind == 0x1a)
        t = t->next;
    if (t) {
        Tuple *list = Tuple::CopyUniqueList(t, 0);
        Tuple *pragma = Tuple::MakePragma(0x5a7);
        Tuple *last = 0;
        for (Tuple *p = list; p && p->kind == 0x16; p = p->next)
            last = p;
        if (last) {
            Tuple::InsertListAfter(last, pragma, 0);
        } else {
            pragma->next = list;
            list->prev = pragma;
        }
        Tuple *pragma2 = Tuple::MakePragma(0x5a8);
        Tuple *tail = Tuple::GetListTail(list);
        Tuple *found = 0;
        for (Tuple *q = tail; q && (q->kind == 0x11 || q->kind == 0x16); q = q->prev) {
            found = q;
            if (q == pragma)
                break;
        }
        if (found == pragma)
            Tuple::InsertListAfter(found, pragma2, 0);
        else if (found)
            Tuple::InsertBefore(found, pragma2);
        else
            Tuple::InsertListAfter(tail, pragma2, 0);
        Tuple::InsertListAfter(nw->first, list, 0);
    }
    block->last->prev->next = block->last;
    nw->flags |= 2;
    block->flags &= ~2;
    if (tls_dd30) {
        PtInlDeleteBlockStartEnd(nw);
    } else {
        PtInlDeleteBlockStartEnd(block);
        Tuple *end = block->last;
        for (Tuple *p = block->first->next; p != end; ) {
            Tuple *next = p->next;
            if (p->opcode == 0x57a) {
                Tuple::Remove(p, 0);
            } else if (p->opcode == 0x57b) {
                do {
                    Tuple *n = p->next;
                    Tuple::Remove(p, 0);
                    p = n;
                } while (p && p->opcode != 0x57c);
                Tuple::Remove(p, 0);
                next = p->next;
            }
            p = next;
        }
    }
    for (tagARC *arc = block->outgoing; arc; arc = arc->nextOut)
        FgAddArc(func, nw, arc->sink);
}
