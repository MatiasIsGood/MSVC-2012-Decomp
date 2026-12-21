// Determines dominance and post-dominance for each secondary induction variable in a loop.
// Both callees are named with class Tuple (PAVTuple in the public names), so it is a class here.
class Tuple;

struct SecondaryIv {
    Tuple *iv;          // 0x00
    int pad_04;         // 0x04
    Tuple *stride;      // 0x08
    int dominates;      // 0x0c
    int postDominates;  // 0x10
    SecondaryIv *next;  // 0x14
};

struct tagLOOP {
    char pad_00[0x44];
    SecondaryIv *secondaryIvs;
};

int __fastcall LurStridePostDominatesFullAnalysis(tagLOOP *loop, Tuple *stride, Tuple *iv);
int __fastcall LurStrideDominates(tagLOOP *loop, Tuple *stride, Tuple *iv);

// @ 0x10088800 forced 0,1,2,4,5,6,3
void __fastcall LurSecondaryIvPositions(tagLOOP *loop)
{
    for (SecondaryIv *cur = loop->secondaryIvs; cur; cur = cur->next) {
        int dom = 0;
        int postDom = LurStridePostDominatesFullAnalysis(loop, cur->stride, cur->iv);
        if (!postDom)
            dom = LurStrideDominates(loop, cur->stride, cur->iv);
        cur->dominates = dom;
        cur->postDominates = postDom;
    }
}
