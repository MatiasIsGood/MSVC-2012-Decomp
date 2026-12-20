#pragma once
#include "flowblocks.h"

struct tagSYM {
    char field_0[8];
    unsigned char kind, flags, flags_a, field_b;
    tagSYM *root;
    int field_10;
    int lifetime;
    Tuple *definition;
    int field_1c;
    unsigned reg;
    char field_24[0xd];
    unsigned char flags_31;
#pragma pack(push, 1)
    struct {
        char field_32[5];
        Tuple *target;
    } label;
#pragma pack(pop)
};

struct PushState {
    PushState *next;
    Tuple *instruction;
};
struct RefLifetimeInfo {
    Tuple *operand;
    char field_4[0x10];
    PushState *states;
    bool notMerged, merged;
    int field_1c;
    tagBV *sources;
};

__forceinline int lifetimeOf(Tuple *t)
{
    return ((1u << t->kind) & 0xe) ? t->sym->lifetime : 0;
}

__forceinline bool hasLifetime(Tuple *t)
{
    return ((1u << t->kind) & 0xe) && t->sym->kind != 2 && t->sym->lifetime;
}
