// build: /Zc:wchar_t-
struct tagILMAP;
unsigned primtype_read(tagILMAP *);
__declspec(noreturn) void assert(const unsigned short *, int);
enum tagSSR_TYPE { SSR_UNKNOWN = 0 };

// @ 0x101239c0 forced 0,1,2,3,4,5,6,13,16,26,17,18,19,24,27,7,12,15,20,23,8,9,10,14,11,21,22,25/28,30,31,32,29
int ssr_sizeof(tagSSR_TYPE type)
{
    switch ((int)type) {
    case 1: case 11: case 26: return 0x68;
    case 2: case 7: return 0x70;
    case 3: return 0x52;
    case 4: return 0x5c;
    case 5: return 0x47;
    case 8: return 0x72;
    case 9: return 0x6b;
    case 13: case 19: return 0;
    case 14: return 0xc2;
    case 16: return 0x60;
    case 33: return 0x3b;
    default: assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2symtab.c", 0x107d);
    }
}

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x34];
    unsigned char kind;
    char field_35[6];
    unsigned primitive : 5;
    unsigned field_3b : 27;
    unsigned char flags;
    unsigned char field_40 : 4;
    unsigned char alignment : 4;
    unsigned char field_41;
    unsigned char field_42 : 1;
    unsigned char originalAlignment : 4;
    unsigned char explicitAlignment : 1;
};
#pragma pack(pop)
struct ThreadState {
    char field_0[0x12404];
    int hasExplicitAlignment;
};
extern __declspec(thread) ThreadState tls_8;

// @ 0x101978d0 open 67% other: c2 folds the second kind test and uses an immediate instead of keeping 1 in EDI.
void read_015(tagILMAP *map, tagSYMBOL *sym)
{
    unsigned type = primtype_read(map);
    char primitive = type & 31;
    if (primitive & 16) {
        primitive &= ~16;
        sym->flags |= 0x40;
    }
    sym->primitive = primitive;
    int kind = sym->kind;
    if (kind == 1 && (type & 0x40000))
        sym->flags |= 1;
    if (kind == 1) {
        unsigned char alignment = (type >> 9) & 15;
        if (type & 0x10000) {
            sym->explicitAlignment = 1;
            ThreadState *state = &tls_8;
            __assume(state != 0);
            state->hasExplicitAlignment = kind;
        }
        sym->alignment = alignment - 1;
        sym->originalAlignment = sym->alignment;
    }
}
