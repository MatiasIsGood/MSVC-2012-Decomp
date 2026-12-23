// @ 0x1005f0e0 open 87% layout: profiled block order; whole-program dead-this calls; frame 0xc larger
// build: /GS
// DebugInfoClasses::DebugSSymbols::db_symbol from dbg.obj: emits the CodeView
// record of one symbol, dispatching on its storage class and type.
// Best-effort body: the dispatch conditions are read off the listing; the
// nesting of the early checks is not settled.
struct tagMOD;
struct tagSYMDetail;
struct tagSEGDSCR {
    char field_0[0x4c];
    unsigned char field_4c;
};
struct tagMOD {
    char field_0[0x394];
    unsigned flags;                 // 0x394
};
#pragma pack(push, 1)
struct tagSYMBOL {
    void *field_0;                  // 0x00
    void *name;                     // 0x04
    tagMOD *mod;                    // 0x08
    tagSEGDSCR *segment;            // 0x0c
    char field_10[8];
    unsigned field_18;              // 0x18
    char field_1c[4];
    unsigned field_20;              // 0x20
    char field_24[8];
    unsigned field_2c;              // 0x2c
    char field_30[4];
    unsigned char storage;          // 0x34
    unsigned char field_35;         // 0x35
    unsigned char field_36;         // 0x36
    char field_37[4];
    unsigned field_3b;              // 0x3b
    unsigned char field_3f;         // 0x3f
    unsigned char field_40;         // 0x40
    unsigned char field_41;         // 0x41
    char field_42[0x17];            // 0x42
    unsigned field_59;              // 0x59
    char field_5d[2];
    tagSYMDetail *field_5f;         // 0x5f
    char field_63[0xcc - 0x63];
};
#pragma pack(pop)

namespace DebugInfoClasses {
class DebugSSymbols {
private:
    void db_namesym(tagSYMBOL *, tagSYMBOL *, long);
    void db_typedef(tagSYMBOL *);
    void db_frameproc_update(tagSYMBOL *);
    void db_label(tagSYMBOL *);
    void db_constant(tagSYMBOL *);
    void db_cconst(tagSYMBOL *);
    void db_annotation(tagSYMBOL *);
    void MergeComequIntoSymbol(tagSYMBOL *, tagSYMBOL *, tagSYMBOL *);
public:
    void db_symbol(tagSYMBOL *, bool);
};
}

tagSYMBOL *__fastcall symlook(tagSYMDetail *, tagMOD *);

void DebugInfoClasses::DebugSSymbols::db_symbol(tagSYMBOL *sym, bool isParam)
{
    tagSYMBOL local;
    tagSYMBOL *nameSym;
    bool kinds = isParam;
    bool types = false;
    if (!isParam) {
        if (!(sym->field_36 & 1)) {
            if (sym->storage != 1)
                return;
            unsigned kind = (sym->field_3f >> 1) & 7;
            if (kind != 3) {
                if (kind != 1 || (!(sym->field_20 & 0x800) && !((sym->field_3f >> 4) & 1)))
                    return;
            }
            kinds = true;
        } else if (sym->storage == 1) {
            if (!sym->name) {
                if (sym->mod->flags & 0x400000)
                    types = true;
                else
                    return;
            } else {
                db_namesym(sym, sym, 0);
                return;
            }
        } else if (sym->storage == 2) {
            db_namesym(sym, sym, 1);
            return;
        } else {
            return;
        }
    }
    if (kinds) {
        switch (sym->field_35) {
        case 0:
            if (sym->mod->flags & 0x400000)
                types = true;
            else
                return;
            break;
        case 2:
        case 0x5a:
            switch (sym->storage) {
            case 3:
                kinds = true;
                break;
            case 4:
                db_frameproc_update(sym);
                return;
            case 7:
                types = true;
                break;
            case 8:
                db_constant(sym);
                return;
            case 0xb:
                db_typedef(sym);
                return;
            default:
                return;
            }
            break;
        case 0x57:
            return;
        default:
            if (sym->field_42[5] & 1)
                db_label(sym);
            return;
        }
    }
    if (types) {
        if ((sym->field_20 & 0x600) != 0x600 || !sym->segment)
            return;
        unsigned char t = sym->segment->field_4c;
        if (t != 0 && t != 0x1b && t != 0x20) {
            if (t != 0x1f)
                return;
            db_cconst(sym);
            return;
        }
    }
    nameSym = symlook(sym->field_5f, sym->mod);
    if (!nameSym || nameSym->storage == 4 || !(nameSym->field_36 & 1))
        return;
    MergeComequIntoSymbol(sym, nameSym, &local);
    db_namesym(&local, nameSym, sym->field_18);
    nameSym->field_41 |= 1;
    if (sym->field_10)
        db_annotation(sym);
}


