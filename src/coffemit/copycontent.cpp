// build: ltcg
#include "coffemit.h"

struct FileBuffer {
    FileBuffer *next;
    unsigned long used;
    int field_8;
    char *data;
};

struct tagIFILE {
    FileBuffer *first;
    unsigned long size;
    FileBuffer *current;
};

void IfileCopyToBufferOrFile(int, tagIFILE *, char *, unsigned);

// Keep the size lookup visible to the linker so it knows file survives in ecx.
__declspec(noinline) unsigned long IfileSize(tagIFILE *file)
{
    return file->size + (file->current ? file->current->used : 0);
}

// @ 0x100f5990 forced conv ?IfileCopyToBufferOrFile@@YIXHPAUtagIFILE@@PADI@Z dead=3
int CoffCopySectionContent(void *section, char *buffer, unsigned length)
{
    tagIFILE *file = ((tagCOFF_PHYSSECT *)section)->file;
    unsigned long size = IfileSize(file);
    IfileCopyToBufferOrFile(0, file, buffer, length);
    return size;
}
