#include "fleet/p2dpc_s016.h"

class HLSLEmitter : public DPCCodeEmitter {
    void GenDisabledRules();
};

// The disabled-rule vector uses pool 8, whose allocator is mangled $07.
struct DisabledRuleState {
    char pad[0x7c];
    std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > *disabledRules;
};

// @ 0x1022f730 forced frame align pad
void HLSLEmitter::GenDisabledRules()
{
    text.Append(g_10021e10);
    ((DisabledRuleState *)state)->disabledRules->push_back(current);
    text.NewLine();
}
