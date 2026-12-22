// MSIL label/offset list management.
#include "msil.h"

struct tagFUNC;
tagSYMBOL *__fastcall funcnewlabel(tagFUNC *f);

// @ 0x101f9ec0 forced frame align pad; copyprop L11#1 off
tagLABELOFFSETLIST *__fastcall MSILAddLabelOffset(tagLABELOFFSETLIST *list, unsigned offset, tagFUNC *func)
{
    tagLABELOFFSETLIST **link = &list;
    if (list) {
        tagLABELOFFSETLIST *p = list;
        do {
            if (p->offset == offset)
                return list;
            if (p->offset > offset)
                break;
            link = &p->next;
            p = *link;
        } while (p);
    }
    tagLABELOFFSETLIST *node = (tagLABELOFFSETLIST *)getmem(8, 0xc);
    node->offset = offset;
    tagSYMBOL *sym = funcnewlabel(func);
    node->label = Tuple::MakeLabel(sym);
    node->next = *link;
    *link = node;
    return list;
}
