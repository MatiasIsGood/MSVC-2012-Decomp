// @ 0x100f63f0 open 77%
// Copies an Ifile's buffers to a caller buffer or to the COFF file; spills a current
// buffer through p2malloc/the temporary file first.
#include <stdio.h>

extern "C" __declspec(dllimport) void *__cdecl memcpy(void *, const void *, unsigned);
extern "C" __declspec(dllimport) unsigned __cdecl fread(void *, unsigned, unsigned, FILE *);
extern "C" __declspec(dllimport) unsigned __cdecl fwrite(const void *, unsigned, unsigned, FILE *);
extern "C" __declspec(dllimport) int __cdecl fseek(FILE *, long, int);
extern "C" __declspec(dllimport) void __cdecl free(void *);

extern FILE *g_103e6fa8;
extern FILE *g_103e6ff8;
extern void (__fastcall *g_103e6fb8)(int, const unsigned short *, int);
void *__fastcall p2malloc(unsigned);

struct FileBuffer {
    FileBuffer *next;                              // 0x00
    unsigned long used;                            // 0x04
    int field_8;                                   // 0x08
    char *data;                                    // 0x0c
    int field_10;                                  // 0x10
    unsigned char flags;                           // 0x14
};

struct tagIFILE {
    FileBuffer *first;                             // 0x00
    unsigned long size;                            // 0x04
    FileBuffer *current;                           // 0x08
};

void __fastcall IfileCopyToBufferOrFile(int toFile, tagIFILE *file, char *buf, unsigned)
{
    char *read = 0;
    if (file->current) {
        unsigned size = file->current->used;
        read = (char *)p2malloc(size);
        if (!g_103e6ff8)
            g_103e6fb8(14, (const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\coffemit.c", 0xe18);
        fseek(g_103e6ff8, file->current->field_8, 0);
        fread(read, size, 1, g_103e6ff8);
    }
    unsigned offset = 0;
    FileBuffer *first = file->first;
    if (first) {
        FileBuffer *b = first->next;
        do {
            unsigned inMemory = (b->flags >> 6) & 1;
            offset += inMemory ? b->used : 0;
            char *data = b->data;
            if (inMemory) {
                memcpy(buf, data, b->used);
                buf += b->used;
            } else if (toFile) {
                if (fwrite(data, b->used, 1, g_103e6fa8) != 1)
                    g_103e6fb8(14, (const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\coffemit.c", 0xe2c);
            } else {
                memcpy(buf, read + offset, b->used);
                buf += b->used;
            }
            b = b->next;
        } while (b != first);
    }
    if (read)
        free(read);
}
