#include "flowblocks.h"
struct tagWPARANGEPARAMINFO {
    unsigned char index;
    unsigned range;
};
int MscNumFormalParameters(tagSYMBOL *);
char *getmem(unsigned, unsigned);

// @ 0x10198de0 open 88% layout: c2 duplicates both loop tests, including the formal-count calls, and spills count instead of first.
tagWPARANGEPARAMINFO *WpaBUCompressRangeInfo(tagFUNC *func, tagWPARANGEPARAMINFO *info)
{
    int first = 1;
    int count = first;
    for (int i = first; i <= MscNumFormalParameters(func->symbol); ++i) {
        if (info[i].index)
            ++count;
    }
    tagWPARANGEPARAMINFO *result = (tagWPARANGEPARAMINFO *)getmem(18, count * sizeof(*result));
    tagWPARANGEPARAMINFO *out = result;
    for (int i = first; i <= MscNumFormalParameters(func->symbol); ++i) {
        if (info[i].index) {
            out->range = info[i].range;
            out->index = info[i].index;
            ++out;
        }
    }
    return result;
}
