// Inlining state and the list of real entry blocks.
#include "ptinl.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// @ 0x101e0be0 exact
void BottomUpInformation::set_ipPtlInlineeNoReturn(bool on)
{
    if (CanWriteRealValue())
        flags_39 |= 0x10;
}

// @ 0x101e0ba0 forced 0,1,2,5,8,4,7,3,6; counts entry=1000 bi@5.0=0:0:0 fill; speed off; reg key edi; reg entry ecx
int __fastcall PtInlFindInRealEntryList(tagBLOCKLIST *entry, tagBLOCKLIST **list)
{
    tagBLOCKLIST *p = *list;
    int key = entry->key;
    if (key == p->key) {
        entry->field_8 = p->field_8;
        *list = p->next;
        return 1;
    }
    while (p->next) {
        _ReadWriteBarrier(); // Reload the successor after the loop test.
        tagBLOCKLIST *next = p->next;
        if (key == next->key) {
            entry->field_8 = next->field_8;
            p->next = p->next->next;
            return 1;
        }
        p = next;
    }
    return 0;
}
