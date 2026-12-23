// Tuple layout as used by the SSA peepholes. Offsets are read off 17.00.61030.
#pragma once

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    unsigned short type;            // 0x10
    unsigned short field_12;        // 0x12
    unsigned field_14;              // 0x14
    Tuple *prev;                    // 0x18
    void *block;                    // 0x1c
    unsigned short line;            // 0x20
    unsigned short field_22;        // 0x22
    unsigned char field_24;         // 0x24
    unsigned char secondary_opcode; // 0x25
    unsigned char field_26;         // 0x26
    unsigned char field_27;         // 0x27
    int field_28;                   // 0x28
    union { int field_2c; struct tagBLOCK *containingBlock; }; // 0x2c
    Tuple *src;                     // 0x30
    Tuple *field_34;                // 0x34

    static void __fastcall Remove(Tuple *t, int);
    static void __fastcall RemoveEx(Tuple *t);
};
