#include "coffemit.h"
#include <stdio.h>

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg, Fcvtcil, ECoff;
extern BTree<10, tagCOFF_PHYSSECT> *g_103e6fe0;
extern unsigned g_103e6fc4; // reserved section count
extern long g_103e6fc0; // object start
extern FILE *g_103e6fa8;
extern void *(__fastcall *g_103e6fb4)(unsigned);
__declspec(noreturn) void __cdecl fatal(int, ...);
void *p2malloc(unsigned);

// @ 0x1011db10 forced 0,2,5,1,3,4
void CoffCheckNumberOfSections(long count)
{
    if ((!Ltcg.value || Fcvtcil.value) && count > 0xfeff && !ECoff.value)
        fatal(0x80);
}

// @ 0x101a3720 exact
long CoffCreateSection(char *name, unsigned long flags, int)
{
    tagCOFF_VIRTSECT *section = (tagCOFF_VIRTSECT *)g_103e6fb4(sizeof(tagCOFF_VIRTSECT));
    section->flags_14 |= 8;
    section->flags = flags;
    unsigned index = g_103e6fdc->Append(section);
    section->field_1c = 0;
    section->name = name;
    section->index = index;
    return index;
}

// @ 0x100f69f0 exact
void CoffSetSectionTableSize(unsigned short)
{
    if (!g_103e6fc4) {
        long start = g_103e6fc0;
        unsigned headerSize = ECoff.value ? 56 : 20;
        g_103e6fc4 = g_103e6fe0->limit;
        if (fseek(g_103e6fa8, 40 * g_103e6fc4 + headerSize + start, SEEK_SET))
            fatal(0x25, "");
    }
}

struct DATABUF {
    char field_0[8];
    unsigned long size;
    void *data;
    unsigned field_10;
    unsigned char extended : 1;
};
struct ExtendedBuffer : DATABUF {
    char field_18[12];
};

// @ 0x100f69b0 forced 0,2,3,4,5,1
DATABUF *IfileAllocFixedBuf(unsigned long size, int extended)
{
    DATABUF *buf;
    if (extended)
        buf = (DATABUF *)g_103e6fb4(sizeof(ExtendedBuffer));
    else
        buf = (DATABUF *)g_103e6fb4(sizeof(DATABUF));
    if (size) {
        buf->data = p2malloc(size);
        buf->size = size;
    }
    buf->extended = extended;
    return buf;
}
