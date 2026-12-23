// build: ltcg
// Attach the data buffers to their segments before emission (coffemit.obj).
struct tagSYMBOL;
struct tagMOD;
struct MDATABUF;
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x18];
    int field_18;              // 0x18
    char field_1c[0x1a];
    unsigned char field_36;    // 0x36
    char field_37[0x16];
    unsigned char field_4d;    // 0x4d
    char field_4e[0x19];
    void *field_67;            // 0x67
};
#pragma pack(pop)

extern int tls_index;
extern "C" unsigned long __readfsdword(unsigned long);
extern void (*obj_setcurrent)();
extern unsigned char DeferSymbolEmission;
extern int BGIEnabled;
extern int Ltcg;

struct ThreadState {
    char field_0[0x850];
    tagMOD *field_850;          // 0x850
    char field_854[0xca04 - 0x854];
    MDATABUF *field_ca04;       // 0xca04: data buffer list
};

struct MDATABUF {
    MDATABUF *next;             // 0x00
    unsigned size;              // 0x04
    char field_8[0x10];
    tagSYMBOL *sym;             // 0x18
    int field_1c;               // 0x1c
    char field_20[0x47];
    unsigned char flags_67;     // 0x67
};

class rwlock {
public:
    void *lock;                 // 0
    long count;                 // 4
    unsigned long owner;        // 8
    void AcquireExclusive();
    void Release();
};
extern rwlock *global_symtab_lock;

void __fastcall to_be_emitted(tagSYMBOL *, int);
void __fastcall IfileCreate(tagSYMBOL *, int);
unsigned long __fastcall IfileSize();
void __fastcall IFileUpdateCurUsed(void *, unsigned long);
int __fastcall GetSegmentType(tagSYMBOL *);
tagSYMBOL *__fastcall GetSymbolSegment(tagSYMBOL *, int);
int __fastcall GetSegmentAlign(int, tagSYMBOL *);
void __fastcall SSUpdateAlign(tagSYMBOL *);
int __fastcall CompareSymOrderInternal(tagSYMBOL *, tagSYMBOL *);
void *__fastcall IfileAllocFixedBuf(unsigned long);
void __cdecl memset(void *, int, unsigned);

// @ 0x1011c410 open 45% other: 2012-only buffer/segment attach reconstructed approximately; sort-insertion and cold allocation path simplified, struct offsets guessed
void __fastcall CoffAttachDataBuffersToSegments()
{
    ThreadState *tls = (ThreadState *)((void **)__readfsdword(0x2c))[tls_index];
    MDATABUF *head = tls->field_ca04;

    if (head == 0)
        return;
    MDATABUF *p = head;
    do {
        rwlock *lock = global_symtab_lock;
        tagSYMBOL *sym = p->sym;
        MDATABUF *next = p->next;
        lock->AcquireExclusive();
        if (DeferSymbolEmission != 0)
            to_be_emitted(sym, (sym->field_36 >> 5) & 1);
        else
            obj_setcurrent();
        if (p->flags_67 == 0)
            IfileCreate(sym, 0);
        sym->field_4d |= 8;
        unsigned used = IfileSize();
        tagSYMBOL *seg = 0;
        if (used < (unsigned)p->sym->field_18) {
            unsigned need = (unsigned)p->sym->field_18 - used;
            MDATABUF *buf = (MDATABUF *)IfileAllocFixedBuf(need);
            buf->size = need;
            memset(buf->field_8, 0, need);
            if (next == 0)
                buf->next = buf;
            else {
                buf->next = next->next;
                next->next = buf;
            }
            IFileUpdateCurUsed(p->sym->field_67, need);
        } else {
            int segType = GetSegmentType(sym);
            tagSYMBOL *segment = GetSymbolSegment(sym, 1);
            int align = GetSegmentAlign(segType, segment);
            if (BGIEnabled == 0)
                SSUpdateAlign(sym);
        }
        if (next != 0) {
            MDATABUF *q = next;
            while (q->next != 0)
                q = q->next;
            if (q != p) {
                if (CompareSymOrderInternal(q->sym, p->sym) < 0) {
                    p->next = q;
                    q->next = p;
                }
            }
        }
        p->sym->field_18 += p->size;
        lock->Release();
        p = next;
    } while (p != 0);
    tls->field_ca04 = 0;
}
