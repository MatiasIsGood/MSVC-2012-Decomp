// Translates vectorizer intrinsic tuples into machine-dependent form.
class Tuple {
public:
    char pad_00[0x04];
    Tuple *next;           // 0x04
    unsigned long opcode;  // 0x08
    char pad_0c[0x01];
    unsigned char flags;   // 0x0d
};

struct tagBLOCK {
    char pad_00[0x1c];
    Tuple *first;          // 0x1c
    Tuple *last;           // 0x20
};

struct tagBLOCKLIST {
    tagBLOCK *head;        // 0x00
    tagBLOCK *tail;        // 0x04
};

struct tagFUNC {
    char pad_00[0x08];
    tagBLOCKLIST *blocks;  // 0x08
};

bool __fastcall VECT_CgMdTranslationRequired(Tuple *t);
Tuple *__fastcall VECT_CgTranslateIntrinsic(Tuple *t);

// @ 0x10097700 open 96% regalloc: t cannot stay in ecx across the extern VECT_CgMdTranslationRequired call, so the build saves one more register and reloads ecx before the second call; the loop-increment block also sits before the switch instead of after it
void __fastcall VECT_CgTranslateToMachineDependent(tagFUNC *func)
{
    tagBLOCKLIST *blocks = func->blocks;
    Tuple *end = blocks->tail->last;
    Tuple *next;
    for (Tuple *t = blocks->head->first->next; t != end; t = next) {
        next = t->next;
        if (!(t->flags & 1))
            continue;
        switch (t->opcode) {
        case 0x50d:
            continue;
        case 0x510:
            continue;
        case 0x553:
            if (VECT_CgMdTranslationRequired(t))
                VECT_CgTranslateIntrinsic(t);
            break;
        }
    }
}
