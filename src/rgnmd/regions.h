#pragma once
#include "tuple.h"

struct tagFUNC;
struct tagFUNCLOC;
struct RegionList {
    tagREGION *region;
    RegionList *next;
};
struct StateEntry {
    int state;
    tagREGION *region;
};
struct tagSTATETABLE {
    int count;
    StateEntry *entries;
};
struct tagREGION {
    int field_0, kind, field_8;
    RegionList *children;
    tagREGION *parent;
    char field_14[0x10];
    int handlerKind;
    union {
        tagSTATETABLE states;
        struct { int field_28; tagFUNCLOC *location; };
    };
    tagSYMBOL *funcInfo, *helper;
    char field_38[0x10];
    tagFUNC *funclet;
    tagSTATETABLE funcletStates;
    int field_54;
    unsigned flags;
    Tuple *start;
};
struct Boundary {
    tagFUNCLOC *first, *last;
    tagREGION *region;
    Boundary *next;
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *marker, *last;
};
struct tagFLOWGRAPH { tagBLOCK *first, *last; };
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;
    char field_c[0x20];
    tagREGION *region;
    RegionList *regions;
    Boundary *boundaries;
    char field_38[0x30];
    int field_68;
    char field_6c[0x78];
    unsigned flags;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0;
    char *name;
    int field_8, field_c;
    char field_10[8];
    int field_18;
    char field_1c[0x18];
    unsigned char kind, storage;
    char field_36[5];
    unsigned attributes;
    char field_3f[3];
    unsigned char flags;
    char field_43[4];
    unsigned short labelFlags;
};
#pragma pack(pop)
enum tagMEMPOOL { functionPool = 0, namePool = 4 };
typedef void (*RegionCallback)(Tuple *, tagREGION *);
void RgnWalkRegionBoundaries(tagFUNC *, RegionCallback, RegionCallback, int, int, int);
Tuple *RgnMdInsertNopAfter(Tuple *, int, tagREGION *);
