#pragma once

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind, flags;
    char field_e[10];
    Tuple *prev;
    unsigned operandFlags;
    char field_20[16];
    Tuple *src, *dst;

    unsigned IsLeaf() const { return (1u << kind) & 0xffe; }
    unsigned IsMemRef() const { return (1u << kind) & 0x60; }
    static Tuple *FindLeafPrev(Tuple *, Tuple *);
    static Tuple *UseLeaf(Tuple *);
    static void Free(Tuple *);
    static void AppendSrcMemRefRegs(Tuple *, Tuple *);
    static void RemoveMemRefRegs(Tuple *, Tuple *);
    static Tuple *AppendMemRefReg(Tuple *, Tuple *);
    static Tuple *InsertAfterLeaf(Tuple *, Tuple *, Tuple *);
    static Tuple *UnlinkDst(Tuple *, Tuple *);
    static void UnlinkMemRefRegs(Tuple *, Tuple *);
    static Tuple *UnlinkSrc(Tuple *, Tuple *);
    static void RemoveSrc(Tuple *, Tuple *);
    static void RemoveDst(Tuple *, Tuple *);
    static Tuple *PrependDst(Tuple *, Tuple *);
    static Tuple *PrependSrc(Tuple *, Tuple *);
    static Tuple *InsertSrc1(Tuple *, Tuple *);
    static Tuple *InsertBeforeSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *ReplaceAndUnlinkSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *ReplaceSrcMemOpt(Tuple *, Tuple *, Tuple *);
    static int ReadsVolatile(Tuple *);
    static Tuple *ReplaceSrcVolatile(Tuple *, Tuple *, int, Tuple *, int);
    static int HasVolatile(Tuple *);
    static Tuple *AppendDstSymSet(Tuple *, unsigned);
    static void AddVolatilePAS(Tuple *, int, Tuple *(__fastcall *)(Tuple *, unsigned));
    static void RemoveVolatilePASes(Tuple *, int);

    static Tuple *CopyOneUnique(Tuple *, Tuple *);
    static Tuple *CopyUniqueTupleList(Tuple *, Tuple **);
    static void RemoveRange(Tuple *, Tuple *);
    static void Remove(Tuple *, int);
    static void RemoveSwitch(Tuple *);
    static void RemoveLabel(Tuple *);
    static void RemoveBranch(Tuple *);
    static int IsAnnotation(Tuple *);
    static void Unlink(Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    typedef void (__fastcall *InsertFn)(Tuple *, Tuple *);
    static int TransferAnnotationsInRange(Tuple *, Tuple *, InsertFn, Tuple *);
};
