struct tagFUNC {
    char field_0[0xe4];
    unsigned flags;
};
struct CallInfo {
    char field_0[20];
    signed char kind;
};
struct tagSYMBOL {
    char field_0[0x54];
    CallInfo *info;
};
struct CallTarget {
    char field_0[8];
    tagSYMBOL *symbol;
};
class Tuple {
public:
    char field_0[8];
    unsigned opcode;
    unsigned char kind;
    char field_d[0x17];
    tagSYMBOL *symbol;
    char field_28[8];
    Tuple *src;
    char field_34[8];
    CallTarget *target;
};
struct DATABUF {
    void Fixup(unsigned long, tagSYMBOL *, unsigned short);
};
void WvmEmitEITForEH(tagFUNC *, long, DATABUF *);
void WvmEmitEITForSEH(tagFUNC *, long, DATABUF *);
extern __declspec(thread) int tls_1241c, tls_12424;

// @ 0x100c4b90 forced 0,1,3,4/2
long WvmEmitEHTable(tagFUNC *func, long offset, DATABUF *buf)
{
    if (tls_1241c) {
        if (func->flags & 0x4000000)
            WvmEmitEITForSEH(func, offset, buf);
        else
            WvmEmitEITForEH(func, offset, buf);
    }
    return 4 + 24 * tls_12424;
}

// @ 0x100c44b0 open 62% other: the unused call-info kind test disappears; spilling direct restores a stack slot but not the missing test
void WvmCoGenCallFixup(Tuple *call, long offset, DATABUF *buf)
{
    Tuple *src = call->src;
    int direct = src->kind == 4;
    int special = call->opcode == 0x5f0 || call->opcode == 0x5f1;
    // The original computes this in esi, but only the opcode test in edx
    // selects the symbol passed to Fixup.
    CallInfo *info = direct ? src->symbol->info : 0;
    int knownKind = info && info->kind >= 0 && info->kind <= 5;
    (void)knownKind;
    if (direct)
        buf->Fixup(offset, special ? src->symbol : call->target->symbol, 13);
    else
        buf->Fixup(offset, call->target->symbol, 13);
}
