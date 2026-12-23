// @ 0x10229270 open 90% inline: the 3-arg _Copy_backward forwarder is inlined here, so our call carries the dead _Nonscalar tag (7 pushes, original 6); the result copy is also ordered differently
// Library algorithm from p2dpc.obj: std::copy_backward on vector<bool> iterators.
// build: ltcg
#include <vector>
#include <algorithm>

std::vector<bool> g_vb_from, g_vb_to;

void copy_back_probe() {
    std::copy_backward(g_vb_from.begin(), g_vb_from.end(), g_vb_to.begin());
}

void (*g_copy_back_probe)() = copy_back_probe;
