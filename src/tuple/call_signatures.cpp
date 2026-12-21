// build: /EHs-c-
#include <string.h>
class rwlock {
public:
    void Release();
};
extern rwlock *global_symtab_lock;
class AutoReadLock {
    rwlock *lock;
    bool held;
public:
    AutoReadLock(rwlock *, char *, int);
    ~AutoReadLock() { if (held) lock->Release(); }
};
class AutoWriteLock {
    rwlock *lock;
    bool held;
public:
    AutoWriteLock(rwlock *, char *, int);
    ~AutoWriteLock() { if (held) lock->Release(); }
};
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
    static bool EquivType(const TupleType &, const TupleType &);
};
struct tagCALLSIGNATURETYPE {
    TupleType type;
    int kind;
};
struct tagCALLSIGNATURE {
    tagCALLSIGNATURE *next;
    int field_4;
    unsigned char field_8, convention;
    tagCALLSIGNATURETYPE result;
    int count;
    tagCALLSIGNATURETYPE args[1];
};
template<class T, rwlock *&Lock> class LockedAccess { public: T ptr; };
extern LockedAccess<tagCALLSIGNATURE *, global_symtab_lock> TupCallSignatureList[];
char *getmem(unsigned, unsigned);
class Tuple {
public:
    static int SameArgsInCallSignature(int, tagCALLSIGNATURETYPE *, tagCALLSIGNATURETYPE *);
    static tagCALLSIGNATURE *LookUpCallSignature(unsigned char, int, tagCALLSIGNATURETYPE, tagCALLSIGNATURETYPE *, unsigned);
    static tagCALLSIGNATURE *EnterCallSignature(unsigned char, int, tagCALLSIGNATURETYPE, tagCALLSIGNATURETYPE *);
};

// @ 0x100edd00 open 83% frame: the original puts args and hash at ebp+8 and +12 before the result type at +16; this build passes the result type first
tagCALLSIGNATURE *Tuple::LookUpCallSignature(unsigned char convention, int count,
    tagCALLSIGNATURETYPE result, tagCALLSIGNATURETYPE *args, unsigned hash)
{
    AutoReadLock guard(global_symtab_lock, 0, 0);
    tagCALLSIGNATURE **head = &TupCallSignatureList[hash].ptr;
    tagCALLSIGNATURE **link = head;
    tagCALLSIGNATURE *p = *head;
    while (p) {
        if (p->count == count && TupleType::EquivType(p->result.type, result.type) &&
            p->result.kind == result.kind && p->convention == convention &&
            SameArgsInCallSignature(count, p->args, args)) {
            if (p != *head) {
                *link = p->next;
                p->next = *head;
                *head = p;
            }
            break;
        }
        link = &p->next;
        p = p->next;
    }
    return p;
}

// @ 0x100edc10 open 81% frame: the original puts args before the result type on the stack, including at the call to LookUpCallSignature; a nontrivial copy constructor still gives the opposite order
tagCALLSIGNATURE *Tuple::EnterCallSignature(unsigned char convention, int count,
    tagCALLSIGNATURETYPE result, tagCALLSIGNATURETYPE *args)
{
    unsigned hash = result.type.bits ^ (result.type.bits >> 8);
    for (int i = 0; i < count; ++i) {
        unsigned bits = args[i].type.bits;
        hash = ((hash << 3) | ((hash >> 3) & 7)) ^ (bits >> 8) ^ bits;
    }
    hash = (hash ^ count) & 127;
    tagCALLSIGNATURE *p = LookUpCallSignature(convention, count, result, args, hash);
    if (!p) {
        p = (tagCALLSIGNATURE *)getmem(5, sizeof(*p) - sizeof(*args) + count * sizeof(*args));
        p->convention = convention;
        p->count = count;
        p->result = result;
        memcpy(p->args, args, count * sizeof(*args));
        p->field_4 = 0;
        AutoWriteLock guard(global_symtab_lock, 0, 0);
        p->next = TupCallSignatureList[hash].ptr;
        TupCallSignatureList[hash].ptr = p;
    }
    return p;
}
