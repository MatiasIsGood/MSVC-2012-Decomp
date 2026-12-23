// @ 0x100f64a0 open 74%
// WriteReloc from coffemit.obj (the 2005 compiler has it too: coffemit.c WriteReloc).
// Writes (dst == 0) or copies (dst != 0) a contribution's relocations, each moved by delta.
// build: /GS
#include <stdio.h>

struct tagSYMBOL;
#pragma pack(push, 2)
struct COFF_RELOC {
    unsigned long addr;             // 0x00
    unsigned long symidx;           // 0x04
    unsigned short type;            // 0x08
};
#pragma pack(pop)
struct tagCOFF_RELOC {
    int count;                      // 0x00
    int capacity;                   // 0x04
    tagCOFF_RELOC *next;            // 0x08
    COFF_RELOC r[1];                // 0x0c
};
struct DATABUF {
    DATABUF *next;                  // 0x00
    int field_4;                    // 0x04
    unsigned size;                  // 0x08
    void *data;                     // 0x0c
    tagCOFF_RELOC *relocs;          // 0x10
    char field_14[8];
    tagSYMBOL *symbol;              // 0x1c
};
struct tagIFILE {
    DATABUF *first;                 // 0x00
};
struct tagCOFF_PHYSSECT {
    char field_0[0xc];
    tagIFILE *file;                 // 0x0c
    char field_10[0x1c];
    unsigned long relocations;      // 0x2c
};

extern FILE *g_103e6fa8;
extern void (__fastcall *g_103e6fb8)(int, const unsigned short *, int);
extern const unsigned short g_10016428[];
extern "C" __declspec(dllimport) unsigned __cdecl fwrite(const void *, unsigned, unsigned, FILE *);
extern "C" __declspec(dllimport) void *__cdecl memcpy(void *, const void *, unsigned);

unsigned long __fastcall WriteReloc(tagCOFF_PHYSSECT *phys, unsigned long delta, char *dst)
{
    unsigned copied = 0;

    if (phys->relocations == 0)
        return 0;
    if (phys->relocations >= 0xffff) {
        COFF_RELOC ov;
        ov.addr = phys->relocations + 1;
        ov.symidx = 0;
        ov.type = 0;
        if (dst != 0) {
            memcpy(dst, &ov, 10);
            dst += 10;
            copied = 10;
        } else if (fwrite(&ov, 10, 1, g_103e6fa8) != 1) {
            g_103e6fb8(14, g_10016428, 0xec8);
        }
    }
    DATABUF *first = phys->file->first;
    if (first == 0)
        return copied;
    DATABUF *buf = first->next;
    tagCOFF_RELOC *c = buf->relocs;
    if (c == 0)
        return copied;
    do {
        tagCOFF_RELOC *start = c;
        do {
            int k;
            COFF_RELOC *r;
            c = c->next;
            k = c->count;
            r = &c->r[0] + k;
            do {
                r--;
                r->addr += delta;
                k--;
            } while (k != 0);
            if (dst == 0) {
                if (fwrite(&c->r[0], 10, c->count, g_103e6fa8) != (unsigned)c->count)
                    g_103e6fb8(14, g_10016428, 0xedc);
            } else {
                memcpy(dst, &c->r[0], c->count * 10);
                dst += c->count * 10;
                copied += c->count * 10;
            }
        } while (c != start);
        buf = buf->next;
    } while (buf != first);
    return copied;
}
