// codew.obj: WvmDecode - encode one tuple into the VMW byte buffer.
struct DATABUF;
class Tuple {
public:
    char field_0[8];
    int opcode;          // 0x08
    char field_c[0x24];
    Tuple *src;          // 0x30
    int field_34;        // 0x34
    int field_38[2];
    int field_40;        // 0x40
};
struct tagSYM2 {
    char field_0[0xc];
    tagSYM2 *field_c;    // 0x0c
    char field_10[0x18];
    int field_28;        // 0x28
};
struct tagMOD9 {
    char field_0[0x398];
    unsigned char field_398;
};

extern int WvmInstrForm[];
extern unsigned char WvmInstrEncodeStd[];
extern void *g_100c4460[];
extern int g_1003ac28;
extern __declspec(thread) void *tls_848;

void __fastcall WvmCoGenCallFixup(int, int, DATABUF *);
int __fastcall WvmCoGetLabelOffset(Tuple *);
void __fastcall WvmCoApplyFixup(Tuple *, int, DATABUF *);
void __fastcall FMrt_r4(float *, void *);
void __cdecl assert(int, int);

// @ 0x100c42b0 open 10% partial: only the WvmInstrForm/WvmInstrEncodeStd table lookup and the switch entry are sketched; every encoding case (the g_100c4460 jump table), the fixup paths and the cold blocks are missing
int __fastcall WvmDecode(Tuple *t, char *buf, long a, int b, DATABUF *c)
{
    int opcode = t->opcode;
    Tuple *src = t->src;
    int n = 0;

    if (opcode == 0x6c1 || opcode == 0x6c2) {
        int *form = &WvmInstrForm[(opcode - 0x5bb) * 4];
        if (*form == 0x14 || *form == 0x16) {
            unsigned char *enc = &WvmInstrEncodeStd[(opcode - 0x5bb) * 3];
            unsigned short w = *(unsigned short *)enc;
            unsigned char b2 = enc[2];
            w = w;
            *buf = b2;
            n = enc[0];
            buf++;
            switch (*form - 1) {
            case 0:
                break;
            default:
                break;
            }
        }
    }
    return n;
}

