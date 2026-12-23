// @ 0x1007cbf0 open 98%
// ehexcept.obj: canonicalize an OPPOPSTATE tuple.

struct _eh_info;
struct _eh_list;
struct tagSYM;

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    int type;                       // 0x10
    int field_14;                   // 0x14
    Tuple *prev;                    // 0x18
    Tuple *field_1c;                // 0x1c
    int field_20;                   // 0x20
    tagSYM *sym;                    // 0x24
    int field_28;                   // 0x28
    int field_2c;                   // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    int field_38;                   // 0x38
    void *field_3c;                 // 0x3c
    static Tuple *FindUse(Tuple *t, Tuple **out);
    static void FreeList(Tuple *list);
    static void Remove(Tuple *t, int how);
};

struct tagSYM {
    char field_0[0x18];
    unsigned def;                   // 0x18
};

struct _eh_info {
    _eh_info *hashNext;             // 0x00
    int field_4;                    // 0x04
    _eh_info *stackNext;            // 0x08
    int field_c;                    // 0x0c
    unsigned flags;                 // 0x10
    int state;                      // 0x14
    int previousState;              // 0x18
    Tuple *list;                    // 0x1c
    char field_20[0xc];             // 0x20
    unsigned field_2c;              // 0x2c
};

struct _eh_list {
    _eh_list *next;                 // 0x00
    _eh_list *prev;                 // 0x04
    _eh_list *tail;                 // 0x08
    _eh_info *info;                 // 0x0c
};

struct EHAUX {
    int field_0;                    // 0x00
    _eh_list *field_4;              // 0x04
    unsigned flags;                 // 0x08
};

_eh_info *__fastcall ehstate_pop();
_eh_list *__fastcall ehlist_add(_eh_list *, _eh_info *);
Tuple *__fastcall SduTreeRoot(Tuple *);
void __fastcall SduHoistTuple(Tuple *);

void __fastcall canon_OPPOPSTATE(Tuple *t)
{
    EHAUX *a = (EHAUX *)t->field_3c;
    int left = a->field_0;
    _eh_list *states = 0;
    int count = 0;

    if ((a->flags & 7) == 2) {
        if (t->dst) {
            Tuple *u = Tuple::FindUse(t, 0);
            Tuple *d = u->dst;
            if (d && ((1 << d->kind) & 6) && d->sym->def) {
                Tuple *root = SduTreeRoot(u)->next;
                if (u != root) {
                    for (Tuple *p = u; ; p = p->next) {
                        if (p == root)
                            break;
                        if (p->opcode == 0x57a && p->dst) {
                            SduHoistTuple(u);
                            return;
                        }
                    }
                }
            }
        }
        return;
    }
    do {
        _eh_info *s = ehstate_pop();
        if ((s->flags & 0xff) != 7) {
            Tuple::FreeList(s->list);
            s->list = 0;
            if (!(s->flags & 0x200)) {
                states = ehlist_add(states, s);
                s->field_2c++;
                count++;
            }
        }
        left--;
    } while (left > 0);
    if (count == 0) {
        Tuple::Remove(t, 0);
        return;
    }
    ((EHAUX *)t->field_3c)->field_0 = count;
    ((EHAUX *)t->field_3c)->field_4 = states;
}
