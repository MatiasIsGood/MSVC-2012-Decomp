struct tagBV;
struct tagRICHTYPE;
struct Field { tagRICHTYPE *type; Field *next; };
struct tagRICHTYPE {
    unsigned long number;
    unsigned char kind;
    char field_5[11];
    tagRICHTYPE *underlying, *element;
    Field *fields;
};
unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);

namespace TypeSystem {
// @ 0x1019d280 forced 0,1,2,3,4,5,6,7,9,10,11,13,14,16,17,18,19,20,8,12,15; frame align on
void FieldTypeClosureImplementation(tagRICHTYPE *type, tagBV *seen, unsigned char include)
{
    do {
        if (SbvTestBit(seen, type->number))
            return;
        unsigned kind = type->kind;
        switch (kind) {
        case 2: case 7:
            type = type->underlying;
            break;
        case 5:
            type = type->element;
            break;
        case 3: case 4: case 9:
            if (include)
                SbvSetBit(seen, type->number);
            while (type->kind == 5)
                type = type->element;
            for (Field *field = type->fields; field; field = field->next)
                FieldTypeClosureImplementation(field->type, seen, 1);
            return;
        default:
            return;
        }
        if (type)
            include = 1;
    } while (type);
}
}
