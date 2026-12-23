// Emits the debug record for a named symbol: register, stack, local or global.
static __forceinline int Bit(unsigned flags, int at)
{
    int found = flags >> at & 1;
    if (found)
        found = 1;
    return found;
}
#include <string.h>
struct tagSYMBOL;
char *und_name_aux(tagSYMBOL *, int, int);
char *sub_101a6910(char *);
#pragma pack(push, 1)
struct tagMOD {
    char field_0[0x394];
    unsigned flags;
};
struct SEGINFO {
    char field_0[0x4c];
    unsigned char kind;
};
struct tagSYMBOL {
    tagSYMBOL *link;
    char *name;
    tagMOD *mod;
    SEGINFO *segment;
    int field_10;
    int field_14;
    long offset;
    int size;
    unsigned flags;
    char field_24[0x10];
    unsigned char storage;
    char kind35;
    unsigned char field_36;
    char field_37[4];
    union {
        unsigned bits;
        struct {
            unsigned reg : 5;
            unsigned addressing : 4;
            unsigned bits_9 : 23;
        };
    };
    union {
        unsigned char field_3f;
        struct {
            unsigned char field_3f_0 : 1;
            unsigned char sclass : 3;
            unsigned char inreg : 1;
            unsigned char field_3f_5 : 3;
        };
    };
    unsigned char field_40;
    unsigned char field_41;
    char field_42[5];
    unsigned char field_47;
    char field_48[0x17];
    unsigned long id;
    char field_63[0x69];
};
#pragma pack(pop)
namespace DebugInfoClasses {
class DebugSSymbols {
    void db_namesym(tagSYMBOL *, tagSYMBOL *, long);
    void db_stacksym(tagSYMBOL *, tagSYMBOL *, int);
    void db_globsym(tagSYMBOL *, tagSYMBOL *, long);
    void db_locsym(tagSYMBOL *, tagSYMBOL *, long);
    void db_regsym(tagSYMBOL *);
};

// @ 0x1005f2d0 forced 0,12,13,28,14,15,17,20,1,2,4,5,11,16,21,22~,27,6,7,8,23~,26,3,24,25/9,10,18,19; conv ?db_stacksym@DebugSSymbols@DebugInfoClasses@@AAEXPAUtagSYMBOL@@0H@Z dead=2
void DebugSSymbols::db_namesym(tagSYMBOL *sym, tagSYMBOL *owner, long offset)
{
    int anonymous = 0;
    if (*sym->name == '?') {
        char *name = und_name_aux(sym, 0, 1);
        if (!name)
            return;
        if (!strncmp(name, "`anonymous namespace'::", 23))
            anonymous = 1;
        else {
            if (!*name)
                return;
            char *scope = strrchr(name, '`');
            if (scope) {
                if (scope <= name || scope[-1] != ':')
                    return;
                char *end = sub_101a6910(scope + 1);
                if (!end || *end != '\'' || end - name + 2 >= 0x101e)
                    return;
            }
            anonymous = 0;
        }
    }
    if (sym->kind35 && sym->kind35 != '$')
        return;
    if (sym->storage == 1) {
        unsigned flags = sym->field_3f;
        int sclass = flags >> 1 & 7;
        if (sclass == 1 || sclass == 3) {
            if (Bit(flags, 4)) {
                int reg = sym->reg;
                if (reg != 6 || reg != 6)
                    db_regsym(sym);
            } else
                db_stacksym(sym, owner, offset);
            return;
        }
    }
    if (sym->addressing == 4 || anonymous) {
        if (sym->sclass == 2 || sym->sclass == 6 || sym->sclass == 4) {
            db_locsym(sym, owner, offset);
            return;
        }
    }
    db_globsym(sym, owner, offset);
}
}
