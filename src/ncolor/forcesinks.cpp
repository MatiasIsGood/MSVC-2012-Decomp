// Recursively force sink and landing pads through the hot-zone tree.
struct tagFUNC;

struct tagHOTZONE {
    tagHOTZONE *parent;                             // 0x0
    tagHOTZONE *child;                              // 0x4
    tagHOTZONE *next;                               // 0x8
};

int NColForceSinkAndLandingPads(tagHOTZONE *, tagFUNC *);
int NColForceSinkPadsAux(tagHOTZONE *, tagFUNC *);
int NColForceLandingPadsAux(tagHOTZONE *, tagFUNC *);

// @ 0x10082290 forced frame align on
int NColForceSinkAndLandingPads(tagHOTZONE *zone, tagFUNC *func)
{
    int result = 0;
    for (; zone; zone = zone->next) {
        result |= NColForceSinkAndLandingPads(zone->child, func);
        result |= NColForceSinkPadsAux(zone, func);
        result |= NColForceLandingPadsAux(zone, func);
    }
    return result;
}
