// build: /GS
#include <stdio.h>
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x18];
    unsigned size;
    char field_1c[0x27];
    unsigned field_43;
};
#pragma pack(pop)
char *pstrconcatdup(const char *, const char *, int);
unsigned long newkey();
tagSYMBOL *newseg(const char *, char *, unsigned long, int, int);
tagSYMBOL *seginit(tagSYMBOL *);
void coff_setsection(tagSYMBOL *);
void IfilePutNbytes(const char *, unsigned, int);

// @ 0x1011e690 forced 0,1,2,3,5,6,7,8,9,4; conv ?pstrconcatdup@@YIPADPBD0H@Z dead=2; frame align pad
tagSYMBOL *CilToObj(FILE *file, char *suffix, unsigned long remaining)
{
    char buffer[1024];
    char *name = pstrconcatdup(".cil$", suffix, 4);
    unsigned long key = newkey();
    tagSYMBOL *section = newseg(name, "ILFILE", key, 4, 1);
    seginit(section);
    section->field_43 = 1;
    coff_setsection(section);
    if (!remaining)
        remaining = ~0ul;
    do {
        unsigned count = fread(buffer, 1, remaining < sizeof(buffer) ? remaining : sizeof(buffer), file);
        if (count)
            IfilePutNbytes(buffer, count, 0);
        section->size += count;
        remaining -= count;
        if (count != sizeof(buffer))
            break;
    } while (remaining);
    return section;
}
