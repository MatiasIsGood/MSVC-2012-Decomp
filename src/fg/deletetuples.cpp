// build: ltcg
// Remove the tuples of a block, optionally preserving labels.
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    char field_d[0xb];
    Tuple *prev;
    static void Free(Tuple *);
    static void Remove(Tuple *, int);
    static void RemoveBranch(Tuple *);
    static void RemoveLabel(Tuple *);
    static void RemoveSwitch(Tuple *);
};

// As in color/rewrite.cpp, linking the unlink operation here lets LTCG
// see that the second argument is unused.
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *marker;
    Tuple *last;
};

// @ 0x1017e5d0 forced 0,1,2,3,6,9,10,8,4,5,7; shrinkwrap off
void FgDeleteTuples(tagBLOCK *block, unsigned char removeLabels)
{
    Tuple *last = block->last;
    Tuple *t = block->marker->next;
    while (t != last) {
        Tuple *next = t->next;
        switch (t->kind) {
        case 0x11:
            Tuple::RemoveBranch(t);
            break;
        case 0x13:
            Tuple::RemoveSwitch(t);
            break;
        case 0x1a:
            if (removeLabels) {
                Tuple::RemoveLabel(t);
                Tuple *prev = next->prev;
                if (prev->opcode == 0x59e)
                    Tuple::Remove(prev, 0);
            }
            break;
        default:
            Tuple::Remove(t, 0);
            break;
        }
        t = next;
    }
}
