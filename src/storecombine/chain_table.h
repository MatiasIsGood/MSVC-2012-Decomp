#pragma once
#include "tuple.h"
struct Chaintbl {
    int chains, length;
    int field_8;
    Tuple *entries[4][10];
    int minSize, elementSize;
    int field_b4[3];
    Tuple *stores[10];
};
