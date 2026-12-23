// build: ltcg
// Begin handling an entry: build the 0x577 except tuples and the RegTuple chain for the table
// entries that carry flag 0x10 (lglobmd.obj).
class Tuple;
struct RegTuple;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

extern int tls_index;
extern "C" unsigned long __readfsdword(unsigned long);

struct BigState {
    char field_0[0x7ac];
    RegTuple *field_7ac;        // 0x7ac: free RegTuple list
    char field_7b0[0x113f4 - 0x7b0];
    char *field_113f4;          // 0x113f4: the entry table
};

class Tuple {
public:
    void *vtable;              // 0x00
    Tuple *next;               // 0x04
    int opcode;                // 0x08
    unsigned char kind;        // 0x0c
    unsigned char field_d;
    unsigned char field_e;
    char field_f;
    TupleType type;            // 0x10
    int field_14;              // 0x14
    Tuple *prev;               // 0x18
    int field_1c;              // 0x1c
    int line;                  // 0x20
    void *sym;                 // 0x24
    int field_28;              // 0x28
    int field_2c;              // 0x2c
    static Tuple *MakeExcept(unsigned long, TupleType);
    static Tuple *MakePhysReg(unsigned, TupleType);
    static void AppendDst(Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
};
extern void *__fastcall operator new(unsigned, int, int);
extern void *__fastcall getmem(int, unsigned);

unsigned long __fastcall MapOpcode(unsigned long);
void __cdecl memset(void *, int, unsigned);

extern void *RegTuple_vftable;
extern void *ExceptTuple_vftable;

// @ 0x100bfa00 open 60% other: 2012-only table walk; entry struct, RegTuple allocation paths and the second loop's tuple linkage reconstructed from the listing
void __fastcall LmdBeginHandleEntry(Tuple *t)
{
    BigState *st = (BigState *)((void **)__readfsdword(0x2c))[tls_index];
    char *table = st->field_113f4;

    Tuple *except = Tuple::MakeExcept(0x577, *(TupleType *)(table + 0x1f4));
    Tuple::AppendDst(except, Tuple::MakePhysReg(5, *(TupleType *)(table + 0x1f4)));
    Tuple::InsertAfter(t, except);

    Tuple *cur = 0;
    int off = 0x64;
    do {
        int idx = *(int *)(table + off + 0x20) * 0x64;
        if ((*(unsigned char *)(table + idx + 9) & 0x10) != 0) {
            RegTuple *r = st->field_7ac;
            if (r == 0)
                r = (RegTuple *)operator new(0x2c, 0, 0);
            else {
                st->field_7ac = *(RegTuple **)((char *)r + 4);
                memset(r, 0, 0x2c);
            }
            *(unsigned char *)((char *)r + 0xc) = 1;
            *(void **)r = &RegTuple_vftable;
            *(int *)((char *)r + 8) = MapOpcode(0x4fb);
            *(TupleType *)((char *)r + 0x10) = *(TupleType *)(table + off);
            *(char **)((char *)r + 0x24) = table + off;
            *(char **)((char *)r + 0x28) = table + off;
            if (cur != 0)
                Tuple::AppendDst(cur, (Tuple *)r);
            else
                cur = (Tuple *)r;
        }
        off += 0x64;
    } while (off <= 0x640);

    off = 0x2bc0;
    do {
        int idx = *(int *)(table + off + 0x20) * 0x64;
        if ((*(unsigned char *)(table + idx + 9) & 0x10) != 0) {
            Tuple *e = Tuple::MakeExcept(0x577, *(TupleType *)(table + off));
            Tuple::AppendDst(cur, e);
        }
        off += 0x64;
    } while (off <= 0x319c);

    Tuple *last = Tuple::MakeExcept(0x577, *(TupleType *)(table + 0x89e4));
    Tuple::AppendDst(last, Tuple::MakePhysReg(0x161, *(TupleType *)(table + 0x89e4)));
    Tuple::InsertAfter(t, last);
}
