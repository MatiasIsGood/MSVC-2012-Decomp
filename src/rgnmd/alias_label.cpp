#include "regions.h"
tagSYMBOL *newlabel();
char *namestring2(tagSYMBOL *, unsigned char);
char *pstrdup(const char *, tagMEMPOOL);

// @ 0x10114e20 forced 0,2,3,4,1; shrinkwrap off; speed off
tagSYMBOL *RgnMdCreateStaticAliasLabel(tagSYMBOL *sym, tagFUNC *func)
{
    if (sym->kind != 4)
        return sym;
    unsigned linkage = (sym->attributes >> 5) & 15;
    if (linkage != 5)
        return sym;
    Tuple *where = Tuple::FindNext(func->graph->first->marker, 0x17);
    __assume(where != 0);
    Tuple *label = Tuple::MakeLabel(newlabel());
    Tuple::InsertAfter(where, label);
    tagSYMBOL *alias = (tagSYMBOL *)label->field_2c;
    alias->labelFlags |= 0x81;
    alias->storage = 0x53;
    alias->field_c = sym->field_c;
    alias->name = pstrdup(namestring2(alias, 0), namePool);
    alias->field_18 = sym->field_18;
    return alias;
}
