// @ 0x101278c0 open 32% partial: the attribute dispatch and the simple cases are ported from the 2005 source; the jump-table cases, warning table and list reading are not reconstructed
// build: ltcg /GS
// read_pragma_info: walks the attribute string of the node's pragma kind;
// each character says how to read the next operand.

struct tagILMAP {
    unsigned char *cur;                 // 0x00
};

struct PragmaList {
    int *keys;                          // 0x00
    short *vals;                        // 0x04
    int n;                              // 0x08
};

struct tagNODE {
    int op;                             // 0x00
    char field_4[0x10];
    int field_14;                       // 0x14
    __int64 i64;                        // 0x18
    char field_20[8];
    void *field_28;                     // 0x28
    unsigned char kind;                 // 0x2c
};

extern char *Pragma_attrs[];            // 8-byte entries; [kind] -> attrs string
extern int LinenumbersAre32bit;
extern unsigned char Tmp_bufname[];
extern unsigned long security_cookie;
extern int Key, P2_Start_Key;
extern char *Filename;
extern int UTC_KNOWN_WARNINGS[];

void __fastcall security_check_cookie(unsigned);
extern "C" void *__cdecl memcpy(void *, const void *, unsigned);
short __fastcall shread(tagILMAP *);
long __fastcall loread(tagILMAP *);
int __fastcall keyread(tagILMAP *);
int __fastcall lsread(tagILMAP *, int);
void *__fastcall getmem(int, unsigned);
void __fastcall read_comment(tagILMAP *, int);
int __fastcall ReadWarningInfo(short *, int);
void *__fastcall getfilename(int);

void __fastcall read_pragma_info(tagILMAP *il, tagNODE *n)
{
    char *a = Pragma_attrs[n->kind];
    int i, len;
    short buf[58];

    if (a == 0)
        return;
    for (; *a != 0; a++) {
        switch (*a) {
        case 'l':
            if (!LinenumbersAre32bit) {
                n->i64 = (unsigned short)shread(il);
                break;
            }
            // fall through: 32-bit lines use the long read
        case 0x14:
            n->i64 = loread(il);
            break;
        case 's':
            n->field_20[0] = 0;
            Filename = (char *)getfilename(keyread(il));
            n->op = 0x56;
            break;
        case 0x0b:
            read_comment(il, *il->cur++);
            break;
        case 0x0c:
            len = lsread(il, 0x1020);
            n->i64 = (__int64)getmem(0, len + 1);
            Tmp_bufname[len] = 0;
            memcpy((void *)n->i64, Tmp_bufname, len + 1);
            break;
        case 0x0e:
            n->i64 = shread(il);
            break;
        case 0x15:
            n->i64 = shread(il);
            break;
        case 0x16:
            Key = P2_Start_Key = keyread(il);
            break;
        case 0x17:
            len = ReadWarningInfo(buf, 0) * 4;
            n->field_28 = getmem(0, len);
            memcpy(n->field_28, buf, len);
            break;
        case 0x1a: {
            n->field_14 = shread(il);
            PragmaList *list = (PragmaList *)getmem(0, 0xc);
            list->keys = (int *)getmem(0, n->field_14 * 4);
            list->vals = (short *)getmem(0, n->field_14 * 2);
            list->n = n->field_14;
            n->field_28 = list;
            for (i = 0; i < n->field_14; i++) {
                list->keys[i] = keyread(il);
                list->vals[i] = shread(il);
            }
            break;
        }
        default:
            break;
        }
    }
}
