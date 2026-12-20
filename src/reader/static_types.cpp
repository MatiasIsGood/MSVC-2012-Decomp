#include "tuple.h"

struct tagMOD {
    char field_0[0x398];
    unsigned flags;
};
struct ReaderState {
    char field_8[0x848];
    tagMOD *module;
};
// The thread's block has eight bytes before the compiler's context at offset 8 (?tlsContext@@3UCContext@@A).
struct ThreadBlock {
    int field_0[2];
    ReaderState state;
};
extern __declspec(thread) ThreadBlock tls_0;

static __forceinline ReaderState *CurrentState()
{
    ReaderState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

struct tagRICHTYPE {
    int field_0;
    unsigned kind : 8;
    unsigned : 24;
    char field_8[8];
    tagRICHTYPE *type, *underlying;
};
struct TreeData {
    char field_0[8];
    int typeIndex;
    char field_c[0xc];
    union { unsigned short intrinsic; long value; };
};
struct tagILTREE {
    int op, field_4;
    TreeData *data;
    tagILTREE *left, *right;
};
namespace TypeSystem {
    tagRICHTYPE *GetType(tagMOD *, unsigned);
}
void RdrMatchArgument(tagILTREE *, tagRICHTYPE *&);

// @ 0x10135040 forced 0,1,2,3~,5,7,4~,6
tagRICHTYPE *RdrGetStaticType(tagILTREE *tree)
{
    TreeData *data = tree->data;
    tagRICHTYPE *entry = TypeSystem::GetType(CurrentState()->module, data->typeIndex);
    if (data->typeIndex < 0x1000 || !entry)
        return 0;
    tagRICHTYPE *type = entry->type;
    if (!type->kind)
        return 0;
    while (type->kind == 5)
        type = type->underlying;
    return type;
}

// @ 0x10135250 forced 0,2,3,4,5,1; speed off; reg t158 eax
void RdrMatchIntrinsic(tagILTREE *tree, tagRICHTYPE *&type, long &value)
{
    unsigned short id = tree->left->data->intrinsic;
    if (id == 0x736 || id == 0x737) {
        tagILTREE *args = tree->right->left;
        tagILTREE *first = args->left;
        tagILTREE *second = args->right;
        RdrMatchArgument(first->right, type);
        if (type)
            value = second->left->data->value;
    }
}

struct tagTUPSTACK {
    tagTUPSTACK *next;
    Tuple *head, *tail;
};

// @ 0x101aca50 open 86% type: cold intrinsic comparison uses a memory operand rather than zero-extending the number into eax
tagTUPSTACK *RdrRevArgs(tagTUPSTACK *args)
{
    tagTUPSTACK *rest = args->next;
    tagTUPSTACK *first = 0;
    if (!rest)
        return args;
    tagTUPSTACK *reversed = 0;
    if (CurrentState()->module->flags & 2) {
        Tuple *intrinsic = Tuple::FindPrev(args->tail, 0x12);
        if (intrinsic && intrinsic->intrinNum == 0x220) {
            first = args;
            args = rest;
        }
    }
    while (args) {
        tagTUPSTACK *next = args->next;
        args->next = reversed;
        reversed = args;
        args = next;
    }
    if (first) {
        first->next = reversed;
        reversed = first;
    }
    return reversed;
}
