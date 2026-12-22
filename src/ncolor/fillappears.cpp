// Weight appearances in sorted ranges, keeping the list cursor between ranges.
struct tagNCOLRANGE {
    unsigned begin, end;
    unsigned firstAppear, lastAppear;
    unsigned weight;
    int stopsInside;
};
struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;
};

extern __declspec(thread) int tls_dd08;
extern __declspec(thread) unsigned *tls_f674;

// @ 0x100c8980 forced 0,1,2,3,4,12,13,14,5,6,7,8,10,11,9
unsigned __fastcall NColFillInRangesAppears(tagNCOLTUPNUMLIST *list, tagNCOLRANGE *ranges, int n)
{
    int weighted = tls_dd08;
    unsigned total = 0, weight = 0;
    if (n > 0) {
        do {
            ranges->firstAppear = 0;
            ranges->lastAppear = 0;
            ranges->weight = 0;
            for (; list; list = list->next) {
                unsigned pos = list->position;
                if (pos < ranges->begin)
                    continue;
                if (pos > ranges->end)
                    break;
                if (!ranges->firstAppear) {
                    weight = 0;
                    ranges->firstAppear = pos;
                }
                if (weighted) {
                    unsigned add = 1u << tls_f674[pos];
                    total += add;
                    weight += add;
                } else {
                    ++total;
                    ++weight;
                }
                ranges->weight = weight;
                ranges->lastAppear = pos;
            }
            ++ranges;
        } while (--n);
    }
    return total;
}
