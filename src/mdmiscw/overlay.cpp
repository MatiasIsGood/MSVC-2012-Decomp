// Local variable overlays in mdmiscw.obj.
#include "fleet/mdmiscw_s046.h"

struct RegSym {
    RegSym *next;                                    // +0
    char field_4[0x30];
    RegSym *candidate;                               // +0x34
    char field_38[4];
    unsigned field_3c;                               // +0x3c
    unsigned offset;                                 // +0x40
    unsigned size;                                   // +0x44
};

struct Overlay {
    Overlay *next;                                   // +0
    RegSym *current;                                 // +4
    RegSym *pending;                                 // +8
};

// @ 0x101f7290 exact
tagSYM *WvmExtractRegCandidates(tagSYM *head, tagSYM **out)
{
    RegSym *list = (RegSym *)head, *sorted = 0;
    RegSym **link = &list;
    if (list) {
        do {
            RegSym *cur = *link;
            if (cur->field_3c) {
                *link = cur->candidate;
                RegSym **sortLink = &sorted;
                RegSym *p = sorted;
                while (p && p->size >= cur->size) {
                    sortLink = &p->candidate;
                    p = *sortLink;
                }
                cur->candidate = *sortLink;
                *sortLink = cur;
            } else {
                link = &cur->candidate;
            }
        } while (*link);
    }
    *out = (tagSYM *)sorted;
    return (tagSYM *)list;
}

struct OverlayRec {
    OverlayRec *next;                                // +0
    RegSym *sym;                                     // +4
    char field_8[4];
    tagBV *bv;                                       // +0xc
};

tagBV *BvAllocPbv(tagMEMPOOL);
void SbvSetBit(tagBV *, unsigned long);

// @ 0x101f7df0 exact
tagWVMOVERLAY *WvmOverlayLocals(tagFUNC *func, tagSYM *sym)
{
    WvmComputeLiveOnDef(func, sym);
    tagWVMOVERLAY *result = 0;
    for (RegSym *p = (RegSym *)sym; p; ) {
        RegSym *cur = p;
        p = cur->candidate;
        cur->candidate = 0;
        if (!WvmOverlayOneLocal(result, (tagSYM *)cur)) {
            OverlayRec *rec = (OverlayRec *)getmem(8, 16);
            rec->sym = cur;
            tagBV *bv = BvAllocPbv((tagMEMPOOL)8);
            *(unsigned char *)((char *)bv + 4) = 8;
            rec->bv = bv;
            SbvSetBit(bv, (unsigned long)cur->field_3c);
            rec->next = (OverlayRec *)result;
            result = (tagWVMOVERLAY *)rec;
        }
    }
    return result;
}

// Every overlay gives its first symbol back to the list, which is kept in the order of the weights, with the weights of
// all symbols of the overlay added up.
// @ 0x101f84c0 exact
tagSYM *WvmReinsertRegCandidates(tagSYM *head, tagWVMOVERLAY *overlays)
{
    for (Overlay *overlay = (Overlay *)overlays; overlay; overlay = overlay->next) {
        RegSym *sym = overlay->current;
        overlay->pending = sym;
        overlay->current = sym->candidate;
        for (RegSym *other = overlay->current; other; other = other->candidate)
            sym->offset += other->offset;
        RegSym **link = (RegSym **)&head;
        RegSym *next = *link;
        while (next && next->offset >= sym->offset) {
            link = &next->candidate;
            next = *link;
        }
        sym->candidate = *link;
        *link = sym;
    }
    return head;
}
