#include "handlers.h"

tagREGION *RgnFindContainingKind(tagREGION *, REGIONKIND);
void RgnAddOpOnErrorBefore(Tuple *, tagREGION *);

// @ 0x101b4210 forced 0,1,4,2,5,6,3
void RgnTranslateExcept(tagREGION *region)
{
    tagREGION *owner = region->parent;
    region->owner = owner;
    volatile unsigned *flags = (volatile unsigned *)((char *)region + 0x30);
    unsigned d = (*(unsigned char *)((char *)region->info + 0x50) >> 1) & 1;
    *flags ^= ((*flags ^ d) & 1);
    if (!region->partner) {
        tagREGION *filter = 0;
        for (tagREGIONLIST *p = owner->children; p; p = p->next) {
            filter = p->region;
            if (filter->kind == RK_FILTER)
                break;
        }
        region->partner = filter;
        filter->partner = region;
        region->owner->exceptRegion = region;
        region->owner->filterRegion = filter;
    }
}

// @ 0x101b4260 open 75% other: the compiler shifts by three rather than extracting bit four and doubling it, and keeps region in ecx
void RgnTranslateFilter(tagREGION *region)
{
    region->owner = region->parent;
    HandlerInfo *info = region->info;
    region->filterFlag4 = info->filterFlag4;
    region->filterFlag = info->filterFlag;
    if (!region->partner) {
        tagREGION *handler = 0;
        for (tagREGIONLIST *p = region->owner->children; p; p = p->next) {
            handler = p->region;
            if (handler->kind == RK_EXCEPT)
                break;
        }
        region->partner = handler;
        handler->partner = region;
        region->owner->filterRegion = region;
        region->owner->exceptRegion = handler;
    }
}

// @ 0x101a2e70 forced frame align pad
void RgnAddErrorTargets(Tuple *where)
{
    tagREGION *region = RgnFindContainingKind((tagREGION *)where->block, RK_TRY);
    if (!region)
        return;
    switch (region->tryKind) {
    case 1:
        RgnAddOpOnErrorBefore(where, region->filterRegion);
        // Fall through: the exception handler is also a target.
    case 0:
        RgnAddOpOnErrorBefore(where, region->exceptRegion);
        break;
    default:
        for (int i = 0; i < region->catchCount; ++i) {
            tagREGION *handler = region->catches[i];
            if (!(((HandlerInfo *)handler->start->inlineList)->flags & 2))
                RgnAddOpOnErrorBefore(where, handler);
        }
    }
}

// @ 0x1019f310 forced 0,1,2,3,6,4,5,8,9,7,11,12/10
void RgnDeleteTryRegion(tagREGION *region)
{
    tagREGION *parent = region->parent;
    tagREGIONLIST **child = &region->children;
    for (tagREGIONLIST *p = *child; p; p = p->next)
        p->region->parent = parent;
    tagREGIONLIST **link = &parent->children;
    tagREGIONLIST *old;
    while ((old = *link) && region != old->region)
        link = &old->next;
    // Replace the try in its parent's list with its non-catch children.
    tagREGIONLIST *p = *child;
    while (p) {
        if (p->region->kind == RK_CATCH) {
            child = &p->next;
            p = *child;
        } else {
            *child = p->next;
            *link = p;
            link = &p->next;
            p = *link;
            *link = 0;
        }
    }
    *link = old->next;
}
