#pragma once
#include "tuple.h"

struct _eh_try_info;
struct _catch_info {
    _catch_info *next;
    unsigned long flags;
    unsigned char field_8;
    unsigned char field_9;
    tagSYMBOL *type;
    tagSYMBOL *label;
    tagSYMBOL *variable;
    char field_18[0xc];
    tagFUNC *funclet;
    char field_28[0xc];
};
struct SharedHandler {
    char field_0[0x64];
    unsigned refs;
};
struct _eh_info {
    _eh_info *hashNext, *next, *stackNext, *original;
    union {
        unsigned char kind;
        struct {
            unsigned field_10 : 8;
            unsigned hasFlag : 1;
            unsigned field_11 : 1;
            unsigned keepLabel : 1;
        };
    };
    int state, previousState;
    _eh_try_info *owner;
    int field_20;
    unsigned long flag;
    tagSYM *flagSymbol;
    int field_2c, field_30;
    SharedHandler *handler;
    char field_38[0xc];
};
struct FinallyInfo {
    int field_0;
    tagSYMBOL *label;
};
struct _eh_try_info {
    _eh_try_info *next;
    int field_4;
    _eh_info *info;
    char field_c[8];
    int catchState, endState;
    unsigned count;
    _catch_info *first, *last;
    int field_28;
    char field_2c[0x14];
    FinallyInfo *finallyInfo;
};
struct ExceptData {
    _catch_info *handler;
    _eh_info *info;
    int field_8, field_c;
    _eh_try_info *tryInfo;
    int field_14;
    unsigned char flags;
};
inline ExceptData *exceptData(Tuple *t) { return (ExceptData *)t->field_3c; }
char *getmem(unsigned, unsigned);
_eh_info *new_ehinfo(unsigned, unsigned, unsigned);
_eh_info *ehstate_pop();
void ehstate_push(_eh_info *);
