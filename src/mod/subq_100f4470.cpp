// mod.obj: ModReplaceL2Ssr - nw takes old's place in the L2 tables.
// Reference: MSVC-2005-Decomp\c2\mod.c:691 (same function in the 2005 compiler).

#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *hashNext;   // 0x00
    char *name;            // 0x04
    void *module;          // 0x08
    char field_c[0x1c];
    unsigned key;          // 0x28
    char field_2c[8];
    unsigned char cls;     // 0x34
    char field_35[6];
    unsigned attr;         // 0x3b
};
#pragma pack(pop)

extern tagSYMBOL **L2Symtab;
extern tagSYMBOL **L2ReplacedSymtab;
extern void *g_103e81b4;   // SsrListModule

void __fastcall ModMergeL2Ssr(tagSYMBOL *, tagSYMBOL *);
tagSYMBOL *__fastcall get_import_helper(tagSYMBOL *);
void __fastcall remove_import(tagSYMBOL *);
void __fastcall ModDeleteSsrInNameSymtab(tagSYMBOL *);
tagSYMBOL *__fastcall ModReplaceL2Ssr(tagSYMBOL *, tagSYMBOL *, int);
void __fastcall ModRemoveFromSsrList(tagSYMBOL *);
void __fastcall ModDeleteSsrInL2Symtab(tagSYMBOL *);
void __fastcall RemoveEntry(void *, tagSYMBOL *);
void __fastcall SSSetKey(tagSYMBOL *, unsigned);
void __fastcall SsrFree(tagSYMBOL *);
int __fastcall ModNewSymHasMoreMetaInfo(tagSYMBOL *, tagSYMBOL *);
void __fastcall ModPatchSegmentName(tagSYMBOL *);
void __fastcall ModAddToSsrList(tagSYMBOL *);
void __fastcall SSSetIsWpaNoRestrict(int);
extern __declspec(thread) void *tls_858;

// @ 0x100f4470 open 78% frame: the original aligns the frame (and esp,-8; push ecx) - an LTCG-owned choice - and
// its cold blocks (import path, same-module cleanup) are moved away by the profile; register roles also differ.
tagSYMBOL *__fastcall ModReplaceL2Ssr(tagSYMBOL *old, tagSYMBOL *nw, int flag)
{
    tagSYMBOL **link;
    unsigned imp;

    ModMergeL2Ssr(nw, old);
    imp = (old->attr >> 11) & 1;
    if (imp == 0 || (nw->attr & 0x400) != 0) {
        if ((old->attr & 0x400) != 0 && imp == 0 && (nw->attr & 0x400) != 0)
            remove_import(old);
    } else {
        tagSYMBOL *p = get_import_helper(old);
        if (p != 0) {
            remove_import(old);
            if (old->module != nw->module) {
                char *t = old->name;
                old->name = nw->name;
                nw->name = t;
                ModPatchSegmentName(nw);
            }
            ModDeleteSsrInNameSymtab(old);
            ModReplaceL2Ssr(p, nw, 1);
            ModRemoveFromSsrList(old);
            old->attr &= ~0x800u;
            ModDeleteSsrInL2Symtab(old);
            SSSetKey(old, 0);
            SsrFree(old);
            return nw;
        }
    }
    link = &L2Symtab[((old->key >> 16) ^ old->key) & 0x3fff];
    while (*link != old)
        link = &(*link)->hashNext;
    *link = nw;
    nw->hashNext = old->hashNext;
    SSSetKey(nw, old->key);
    if (old->module != nw->module) {
        if (flag != 0) {
            char c = old->cls;
            old->hashNext = L2ReplacedSymtab[old->key & 0x1ff];
            L2ReplacedSymtab[old->key & 0x1ff] = old;
            if (c == 4 && ModNewSymHasMoreMetaInfo(old, nw)) {
                old->attr |= 0x400000;
                nw->name = old->name;
            }
        }
        if (((nw->attr ^ old->attr) & 0x400) == 0
            || (*((unsigned char *)old->module + 0x398) & 2) != 0 && old->cls == 4) {
            char *t = old->name;
            old->name = nw->name;
            nw->name = t;
            ModPatchSegmentName(nw);
        }
    } else {
        RemoveEntry(&tls_858, old);
        SSSetKey(old, 0);
        SsrFree(old);
    }
    if (nw->module == g_103e81b4)
        ModAddToSsrList(nw);
    return nw;
}

