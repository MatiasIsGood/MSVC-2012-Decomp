// @ 0x1007d490 open 46%
// Reading a node's primitive type record from the IL stream and turning it into a c2 type (getattr.obj).

struct tagFUNC;
struct tagSYMBOL;
struct tagNODE;

struct tagILMAP {
    unsigned char *cursor;          // 0x00
};

struct tagNODE {
    unsigned op;                    // 0x00
    unsigned ty;                    // 0x04
    unsigned size;                  // 0x08
    unsigned short fl;              // 0x0c
    unsigned short pad_e;
    unsigned field_10;              // 0x10
    unsigned char pad_14[0x30 - 0x14];
    unsigned char align;            // 0x30
};

extern unsigned short Expdat_nodeattrib[];
extern int AlignmentInfo;
extern int FWvmMgdTypesUsed;
extern int FWvmAlignedTypesUsed;
extern int FWvmNonNativePtrUsed;

unsigned __int64 __fastcall loread(tagILMAP *);
void __fastcall tiskip(tagILMAP *);
void __fastcall ParsePackLength(tagILMAP *, int, int, int *);
void __fastcall Init(int *, unsigned, unsigned);

// A compressed unsigned integer from the IL stream.
static __forceinline unsigned ReadUInt(tagILMAP *ilmap)
{
    unsigned char *p = ilmap->cursor;
    unsigned char b = *p++;
    unsigned v;
    if ((signed char)b >= 0) {
        ilmap->cursor = p;
        return b;
    }
    unsigned char b2 = *p++;
    if (!(b & 0x40)) {
        ilmap->cursor = p;
        return ((b & 0x7f) << 8) | b2;
    }
    unsigned lo = b2;
    unsigned char b3 = *p++;
    unsigned char b4 = *p++;
    ilmap->cursor = p;
    v = ((b & 0x7f) << 8) | lo;
    v = (v << 8) | b3;
    v = (v << 8) | b4;
    return v;
}

static __forceinline unsigned long p2type(unsigned int feType, unsigned long size);

void __fastcall do_type(tagFUNC *func, tagILMAP *ilmap, tagNODE *node)
{
    unsigned rec = ReadUInt(ilmap);
    char bt = (char)(rec & 0xf);
    unsigned size;
    unsigned al;

    if ((rec & 0x1000) && (Expdat_nodeattrib[node->op] & 0x400))
        node->fl |= 0x800;
    if (node->op == 0x27)
        node->fl |= 0x4000;
    if (bt == 0xc) {
        node->fl |= 0x1000;
        FWvmMgdTypesUsed = 1;
    }
    size = rec >> 4 & 0x1f;
    if (bt == 6 && size == 0)
        size = (unsigned)loread(ilmap);
    if (node->op != 0x27) {
        if (AlignmentInfo == 0) {
            unsigned short ai = 0;
            unsigned t = size;
            while ((t >>= 1) != 0)
                ai++;
            al = ai;
        } else {
            al = (unsigned char)(rec >> 9) & 7;
        }
        node->ty = p2type(bt, size);
        node->align = (unsigned char)al;
        if (rec & 0x10000) {
            node->fl |= 0x2000;
            FWvmAlignedTypesUsed = 1;
        }
        if ((node->ty >> 12 == 6 || node->ty >> 12 == 7))
            node->field_10 = size;
    }
}

static __forceinline unsigned long p2type(unsigned int feType, unsigned long size)
{
    unsigned r = size;
    switch (feType) {
    case 0:
        return 0;
    case 5:
    case 10:
        if (r == 10)
            return 0x500a;
        return (unsigned short)(r | 0x5000);
    case 7:
        if (r != 0)
            return (unsigned short)(r | 0x6000);
        return 0x8000;
    case 1:
        return (unsigned short)(r | 0x1000);
    case 2:
        return (unsigned short)(r | 0x2000);
    case 3:
    case 0xb:
    case 0xc:
        return (unsigned short)((0x3000) | r);
    case 4:
        return (unsigned short)((0x4000) | r);
    case 6:
        return (unsigned short)((r < 0x1000 ? r : 0) | 0x6000);
    case 0xe:
        return 0x7000;
    case 0xd:
        switch (r) {
        case 0: return 0xc008;
        case 1: return 0xd010;
        case 3: return 0xf010;
        default: return 0xe010;
        }
    case 0x11:
        return 0xf010;
    case 0x12:
        return 0xe010;
    }
    return 0;
}
