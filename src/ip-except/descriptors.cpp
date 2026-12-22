// build: ltcg /Ob1 /Oi
#include <string.h>
#pragma pack(push, 1)
struct DescriptorRecord {
    int kind;
    DescriptorRecord *next;
    int field_8;
    unsigned short field_c;
    char *name;
};

struct tagSYMBOL {
    char field_0[0x37];
    DescriptorRecord *records;
};
#pragma pack(pop)

namespace InterProceduralExceptionOptimization {

// @ 0x1013a4d0 exact
char *GetTypeDescriptorName(tagSYMBOL *descriptor)
{
    DescriptorRecord *record = descriptor->records;
    do {
        record = record->next;
    } while (record->kind != 1 || record->field_8 != 6);
    return record->name;
}

// @ 0x1013a3a0 forced 0,3,4,1,2
bool TypeDescriptorIsEllipsis(tagSYMBOL *descriptor)
{
    return !descriptor || !*GetTypeDescriptorName(descriptor);
}

struct HandlerType { unsigned adjectives; tagSYMBOL *type; };
struct CatchableType { unsigned properties; tagSYMBOL *type; };
struct ThrowInfo { unsigned attributes; };

// @ 0x1013a440 forced 0,1,2,3,4,5,6,7,8,10,11,21,12,14,16,18,19,9,13,15,17,20
bool TypeMatch(HandlerType *handler, CatchableType *caught, ThrowInfo *info)
{
    tagSYMBOL *type = handler->type;
    char *name;
    if (!type || !*(name = GetTypeDescriptorName(type)))
        return true;
    if (type != caught->type && strcmp(name, GetTypeDescriptorName(caught->type)))
        return false;
    return (!(caught->properties & 2) || (handler->adjectives & 8)) &&
        (!(info->attributes & 1) || (handler->adjectives & 1)) &&
        (!(info->attributes & 2) || (handler->adjectives & 2));
}

}
