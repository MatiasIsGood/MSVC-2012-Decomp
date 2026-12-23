// @ 0x100c0a30 open 39% other: the 2012 Encode is heavily reworked from the 2005 one (CoffGetDataBuffer/Write/memset/memcpy emitters, WvmEmitEHTable, PogoRecordSegmentSize, obj_entry function pointers, a 20-entry kind jump table); only the prologue, the line tracking, the decode loop and part of the symbol/label handling are reconstructed, the /GS cookie and 190-byte cold area are missing.
// encode.obj: encode a function's tuples into the object file's code and data.
#include "tuple.h"

struct tagSYMBOL {
    char field_0[0xc];
    int field_c;              // 0x0c
    char field_10[8];
    int field_18;             // 0x18
};

struct tagGRAPHBLOCK {
    char field_0[0x1c];
    Tuple *marker;            // 0x1c
};

struct tagGRAPH {
    tagGRAPHBLOCK *first;     // 0x00
};

struct tagFUNC {
    tagSYMBOL *symbol;        // 0x00
    void *field_4;
    tagGRAPH *graph;          // 0x08
    char field_c[0x3c];
    int field_48;             // 0x48
    char field_4c[0x28];
    int field_74;             // 0x74
    int field_78;             // 0x78
    int field_7c;             // 0x7c
    char field_80[0x64];
    unsigned field_e4;        // 0xe4
};

extern __declspec(thread) char tls_0[];
extern void *security_cookie;
extern unsigned char DeferredEmission;
extern int PogoMasterFlag;
extern int PogoPagePacker;
extern void (*obj_entry)(void *);
extern void (*obj_entryend)(void *);

void *memset(void *, int, unsigned);
void *memcpy(void *, const void *, unsigned);
int decode(int, Tuple *, void *, unsigned, int);
int WvmDecode(Tuple *, void *, unsigned, int);
int LinVirtualToLineRange(int);
int LinSetLinenum(void *, int);
void *CoffGetDataBuffer(void *, int);
int WvmEmitFunctionHeader(tagFUNC *, int);
int WvmEmitEHTable(tagFUNC *, Tuple *);
void Write(void *, void *, int);
void PogoRecordSegmentSize(void *, int);
Tuple *FindNextLabelOrInstr(Tuple *);
void assert(const char *, int);

void __fastcall Encode(tagFUNC *f)
{
    tagSYMBOL *entry = f->symbol;
    int savedParam = f->field_74;
    int savedLocal = f->field_78;
    int savedThird = f->field_7c;
    Tuple *t = f->graph->first->marker;
    int curSeg = 0;
    unsigned off = 0xffffffff;
    Tuple *ehLabel = 0;
    Tuple *startLabel = 0;
    int lastLine = 0;
    int lastOff = 0;
    unsigned char buf[0x44];

    *(int *)(tls_0 + 0xdcb0) = 0;
    for (; t; t = t->next) {
        unsigned line = t->line;
        if (line != 0)
            *(int *)(tls_0 + 0xdcb0) = line + f->field_48;
        if ((t->flags & 1) != 0 && line != 0) {
            int lineNumber = line + f->field_48;
            if (lastLine != lineNumber) {
                lastLine = lineNumber;
                int range = LinVirtualToLineRange(lineNumber);
                if (range != 0) {
                    *(int *)(tls_0 + 0x11540) = range;
                    if (*(int *)(range + 0x14) != lastOff) {
                        lastOff = *(int *)(range + 0x14);
                        CoffGetDataBuffer((void *)lastOff, 1);
                    }
                }
            }
        }
        switch (t->kind) {
        default:
            break;
        case 0x17: {
            int seg = *(int *)((char *)t->sym + 0x18);
            if (t->opcode == 0x301) {
                Tuple *next = FindNextLabelOrInstr(t);
                curSeg = seg;
                startLabel = next;
                off = *(unsigned *)((char *)next + 0x2c);
            }
            break;
        }
        case 0x18: {
            void *sym = *(void **)((char *)t + 0x28);
            tagSYMBOL *s = *(tagSYMBOL **)sym;
            curSeg = s->field_c;
            off = s->field_18;
            if (off != (unsigned)*((int *)curSeg + 6)) {
                int pad = off - *((int *)curSeg + 6);
                if (pad > 0) {
                    void *b = CoffGetDataBuffer((void *)curSeg, 1);
                    memset(b, *(int *)(tls_0 + 0x123f4) == 0 ? 0xcc : 0, pad);
                    Write(b, 0, pad);
                }
            }
            if (*(int *)(tls_0 + 0x123f4) != 0) {
                int hdr = WvmEmitFunctionHeader(f, off);
                off += hdr;
            }
            if ((void *)s == (void *)entry)
                obj_entry(entry);
            break;
        }
        case 0x1b: {
            Tuple *lbl = t;
            if (ehLabel == 0 && *(unsigned char *)((char *)lbl + 0x43) & 8) {
                ehLabel = t;
                LinSetLinenum((void *)0xf00f00, *(int *)(tls_0 + 0xdcb0));
            }
            off = *(unsigned *)((char *)lbl + 0x2c);
            break;
        }
        case 0xd: case 0xe: case 0xf: case 0x10: case 0x11:
        case 0x12: case 0x13: case 0x14: case 0x15: case 0x16: {
            int len;
            if (*(int *)(tls_0 + 0x123f4) == 0)
                len = decode(1, t, buf, off, 0);
            else
                len = WvmDecode(t, buf, off, 1);
            if (len != 0) {
                off += len;
                memcpy((void *)0, buf, len);
            }
            break;
        }
        }
    }
    f->field_74 = savedParam;
    f->field_78 = savedLocal;
    f->field_7c = savedThird;
    if (*(int *)(tls_0 + 0x123f4) == 0) {
        CoffGetDataBuffer((void *)0, 1);
        obj_entryend(entry);
    }
    if (PogoMasterFlag == 2)
        return;
    if (PogoPagePacker != 0 && !(f->field_e4 & 0x80000))
        PogoRecordSegmentSize((void *)0, 0);
    obj_entryend(entry);
}
