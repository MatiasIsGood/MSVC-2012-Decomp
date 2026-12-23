// Functions from mod.obj, dbg.obj and error.obj (batch 105).
// build: /GS /Zc:wchar_t-
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>
#include <string.h>
#pragma intrinsic(strlen)
#pragma intrinsic(wcslen)

#pragma pack(push, 1)
// The fields of a symbol that these functions touch; gaps are fields whose
// meaning is not known yet.
struct tagSYMBOL {
    char field_0[4];
    char *name;                        // 0x4
    char field_8[0x18];
    int flags;                         // 0x20
    char field_24[8];
    unsigned long field_2c;            // 0x2c
    char field_30[4];
    unsigned char kind;                // 0x34
    char field_35[6];
    unsigned int typeInfo;             // 0x3b (not aligned)
    char field_3f[2];
    unsigned char flags41;             // 0x41
    char field_42[9];
    unsigned char storageClass;        // 0x4b
    signed char typeChar;              // 0x4c
    unsigned long field_4d;            // 0x4d (not aligned)
    unsigned char field_51;
    unsigned long referenceFlags;      // 0x52 (not aligned)
};
#pragma pack(pop)
