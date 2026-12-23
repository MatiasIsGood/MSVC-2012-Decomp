// Emits one COFF section: walks the section's data nodes, aligns/pads them, updates the checksum
// and spills ifiles when the output gets too big (coffemit.obj). Partial: mainline sketch.
#include <stdio.h>
struct tagIFILE {
    tagIFILE *next;               // 0x00
    unsigned size;                // 0x04
    int field_8;
    unsigned char *data;          // 0x0c
};
struct tagNODE {
    tagNODE *next;                // 0x00
    char field_4[0x10];
    unsigned char flags;          // 0x14
    char field_15[0xb];
    int field_20;                 // 0x20
};
struct tagSECT {
    tagNODE *nodes;               // 0x00
    unsigned field_4;             // 0x04
    unsigned field_8;             // 0x08
    tagIFILE *ifile;              // 0x0c
    struct tagSECTINFO *info;     // 0x10
};
struct tagSECTINFO {
    char field_0[0x4d];
    unsigned char flags;          // 0x4d
};
struct tagCOFF_PHYSSECT {
    char field_0[0xc];
    tagSECT *sect;                // 0x0c
};

extern int Ltcg;
extern void *g_103e6fe4;
extern void *g_103e6fe8;
extern void *g_103e6ff8;
extern void *g_103e6fb8;
extern void *g_10016428;
extern __declspec(thread) char tls_0[];

void *p2malloc(unsigned);
void CoffUpdateChecksum(void *, void *);
void CoffSpillIfilesToTmpFiles();
tagIFILE *IfileAllocFixedBuf(unsigned, int);
int MdmAlignFuncStartForHotPatch(tagSECTINFO *, int, int);
void *Find(void *, unsigned);
extern "C" __declspec(dllimport) void *__cdecl memset(void *, int, unsigned);

// @ 0x100f6680 open 37%
void __fastcall CoffProcessSection(tagCOFF_PHYSSECT *sect)
{
    tagSECT *s = sect->sect;
    if (s == 0)
        return;
    tagSECTINFO *info = s->info;
    if (info != 0 && (info->flags & 2))
        return;
    tagNODE *node = s->nodes;
    if (node == 0 || info == 0 || !(info->flags & 8))
        return;
    if (s->field_8 != 0) {
        // the node data is still on disk: read it back into a fresh ifile
        tagIFILE *file = (tagIFILE *)p2malloc(*(unsigned *)((char *)s->field_8 + 4));
        if (g_103e6ff8 == 0) {
            g_103e6ff8 = ((tagIFILE *(*)(unsigned, void *, int))g_103e6fb8)(0xe, g_10016428, 0x1082);
        }
        fseek((FILE *)g_103e6ff8, **(int **)((char *)s->field_8 + 8), 0);
        fread(file, 1, *(unsigned *)((char *)s->field_8 + 4), (FILE *)g_103e6ff8);
    }
    unsigned total = 0;
    unsigned written = 0;
    for (tagNODE *n = node; n != 0; n = n->next) {
        unsigned char flags = n->flags;
        if (flags & 0x40)
            continue;
        if (!(flags & 1))
            continue;
        if (flags & 2) {
            int pad = MdmAlignFuncStartForHotPatch(info, (flags >> 2) & 1, (flags >> 3) & 1) - written;
            if (pad > 0)
                total += pad;
            n->flags &= ~2;
        }
        if (flags & 0x20) {
            tagIFILE *f = (tagIFILE *)n->field_20;
            void *saved = *(void **)(tls_0 + 0x58f0);
            *(int *)(tls_0 + 0x58f0) = 1;
            CoffUpdateChecksum(f->data, (void *)n->field_4);
            *(void **)(tls_0 + 0x58f0) = saved;
            n->flags &= ~0x20;
        }
        written += n->field_20;
    }
    s->field_4 += written;
    *(void **)((char *)g_103e6fe8 + 0) = (void *)((char *)g_103e6fe8 + written);
    if (!Ltcg)
        s->info->field_0[0x18] += written;
}
