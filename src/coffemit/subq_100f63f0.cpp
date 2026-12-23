// @ 0x100f63f0 open
// IfileCopyToBufferOrFile: copies an Ifile's ring of buffers to a memory buffer
// (toFile == 0) or to the output file (toFile == 1). Buffers that were spilled to
// the temporary file are read back first.
#include <stdio.h>

struct DATABUF {
    DATABUF *next;                  // 0x00
    unsigned used;                  // 0x04
    unsigned size;                  // 0x08
    char *data;                     // 0x0c
    int field_10;                   // 0x10
    unsigned char flags;            // 0x14
};
struct IfileSpill {
    long position;
    unsigned size;
};
struct tagIFILE {
    DATABUF *first;                 // 0x00
    unsigned size;                  // 0x04
    IfileSpill *spill;              // 0x08
};

extern FILE *g_103e6fa8;            // output file
extern FILE *g_103e6ff8;            // temporary file
extern void (__fastcall *g_103e6fb8)(int, const unsigned short *, int);
extern const unsigned short g_10016428[];
void *p2malloc(unsigned);
extern "C" __declspec(dllimport) unsigned __cdecl fwrite(const void *, unsigned, unsigned, FILE *);
extern "C" __declspec(dllimport) unsigned __cdecl fread(void *, unsigned, unsigned, FILE *);
extern "C" __declspec(dllimport) int __cdecl fseek(FILE *, long, int);
extern "C" __declspec(dllimport) void *__cdecl memcpy(void *, const void *, unsigned);
extern "C" __declspec(dllimport) void __cdecl free(void *);

void __fastcall IfileCopyToBufferOrFile(int toFile, tagIFILE *file, char *buffer, unsigned)
{
    char *temp = 0;
    if (file->spill) {
        temp = (char *)p2malloc(file->spill->size);
        if (!g_103e6ff8)
            g_103e6fb8(0xe, g_10016428, 0xe18);
        fseek(g_103e6ff8, file->spill->position, 0);
        fread(temp, file->spill->size, 1, g_103e6ff8);
    }
    DATABUF *p = file->first;
    if (p) {
        DATABUF *last = p;
        unsigned offset = 0;
        do {
            p = p->next;
            unsigned size = p->used;
            if (p->flags & 0x40) {
                memcpy(buffer, temp + offset, size);
                buffer += size;
                offset += size;
            } else if (toFile) {
                if (fwrite(p->data, size, 1, g_103e6fa8) != 1)
                    g_103e6fb8(0xe, g_10016428, 0xe2c);
            } else {
                memcpy(buffer, p->data, size);
                buffer += size;
            }
        } while (p != last);
    }
    if (temp)
        free(temp);
}
