#include "flowblocks.h"
struct tagWPARANGEPARAMINFO {
    unsigned char index;
    unsigned range;
};
int MscNumFormalParameters(tagSYMBOL *);
char *getmem(unsigned, unsigned);

// @ 0x10198de0 forced 0,1,7,9,2,3,4,6,10,8,5; counts entry=1000 bi@5.0=0:0:0 bi@21.0=0:0:0 fill; speed off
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
