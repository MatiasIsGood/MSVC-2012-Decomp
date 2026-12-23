#include "handlers.h"

char *getmem(unsigned, unsigned);
void RgnPushRegionChild(tagREGION *, tagREGION *);

// @ 0x10097120 forced 0,2,1
tagREGION *RgnMakeRegion(REGIONKIND kind, Tuple *start, int id, tagREGION *parent)
{
    tagREGIONLIST *link = (tagREGIONLIST *)getmem(0, sizeof(tagREGIONLIST));
    tagREGION *region = (tagREGION *)getmem(0, sizeof(tagREGION));
    link->next = tls_11400->regions;
    link->region = region;
    tls_11400->regions = link;
    region->children = 0;
    region->attributes &= ~1u;
    region->kind = kind;
    region->start = start;
    region->id = id;
    region->parent = parent;
    if (parent)
        RgnPushRegionChild(parent, region);
    return region;
}

// @ 0x101b42d0 forced frame align pad
void RgnCreateAndPushFilter(int id, Tuple *start)
{
    tls_113fc->flags |= 2;
    tls_113fc = RgnMakeRegion(RK_FILTER, start, id, tls_113fc);
    tls_113fc->info = (HandlerInfo *)start->inlineList;
}

// @ 0x101b4310 forced frame align pad
void RgnCreateAndPushExcept(int id, Tuple *start)
{
    tls_113fc->flags |= 1;
    tls_113fc = RgnMakeRegion(RK_EXCEPT, start, id, tls_113fc);
    tls_113fc->info = (HandlerInfo *)start->inlineList;
}
