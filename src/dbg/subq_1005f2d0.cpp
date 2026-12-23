// @ 0x1005f2d0 open 85%
// DebugInfoClasses::DebugSSymbols::db_namesym from dbg.obj: emits the debug record
// of one symbol, choosing stack, local, global or register by its storage class.

#include <string.h>

struct tagSYMBOL;

#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *link;                // 0x00
    char *name;                     // 0x04
    void *mod;                      // 0x08
    tagSYMBOL *segment;             // 0x0c
    int field_10;
    int field_14;
    int offset;                     // 0x18
    int size;                       // 0x1c
    unsigned flags;                 // 0x20
    int field_24[4];
    unsigned char storage;          // 0x34
    unsigned char field_35;
    unsigned char field_36;
    void *init;                     // 0x37
    unsigned bits;                  // 0x3b
    unsigned char field_3f;
    unsigned char field_40;
    unsigned char field_41;
    unsigned char field_42;
};
#pragma pack(pop)

namespace DebugInfoClasses {
class DebugSSymbols {
private:
    void db_stacksym(tagSYMBOL *, tagSYMBOL *, int);
    void db_locsym(tagSYMBOL *, tagSYMBOL *, long);
    void db_globsym(tagSYMBOL *, tagSYMBOL *, long);
    void db_regsym(tagSYMBOL *);
    void db_namesym(tagSYMBOL *, tagSYMBOL *, long);
};
}

char *__fastcall und_name_aux(tagSYMBOL *, int, int);
char *sub_101a6910(char *);
extern const char g_10016520[];

void DebugInfoClasses::DebugSSymbols::db_namesym(tagSYMBOL *sym, tagSYMBOL *target, long offset)
{
    int flag = 0;
    if (sym->name[0] == '?') {
        char *name = und_name_aux(sym, 0, 1);
        if (!name)
            return;
        if (strncmp(name, g_10016520, 0x17)) {
            if (!*name)
                return;
            char *scope = strrchr(name, '`');
            if (scope) {
                int reg = 0;
                if ((unsigned)scope > (unsigned)name && scope[-1] == ':') {
                    char *tail = sub_101a6910(scope + 1);
                    if (tail && *tail == '\'' && (unsigned)(tail - name + 2) < 0x101e)
                        reg = 1;
                }
                if (!reg)
                    return;
                if ((sym->bits & 0x1f) != 6)
                    db_regsym(sym);
                return;
            }
        }
    }
    for (;;) {
        if (sym->field_35 && sym->field_35 != '$')
            return;
        if (sym->storage == 1) {
            unsigned v = sym->field_3f;
            if (((v >> 1) & 7) == 1) {
                if ((v >> 4) & 1)
                    break;                  // cold piece
                db_stacksym(sym, (tagSYMBOL *)1, offset);
                return;
            }
            if (((v >> 1) & 7) == 2) {
                db_locsym(sym, target, offset);
                return;
            }
            flag = 1;
            continue;
        }
        if (((sym->field_3f >> 1) & 7) == 3) {
            flag = 1;
            continue;
        }
        if ((sym->bits & 0x1e0) == 0x80 || flag) {
            if ((sym->bits & 0x1f) != 6)
                db_regsym(sym);
            return;
        }
        db_globsym(sym, target, offset);
        return;
    }
}
