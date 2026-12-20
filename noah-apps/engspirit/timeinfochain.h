/*
 * timeinfochain.h: the beat timing files (*.ti) of the music games (vendor TU
 * 0x59ddc0..0x59fd80).
 */
#ifndef TIMEINFOCHAIN_H
#define TIMEINFOCHAIN_H

#include <vector>

/* One line of a .ti file: time in ms and the value after the tab (the drum
 * kind / piano key). */
struct TimeInfo
{
    int time;
    int value;
};

/* The lines of a .ti file ("h:m:s.ms<TAB>value"). */
class TimeInfoChain
{
public:
    /* A member, not a base class: the vendor constructor and destructor call
     * the complete-object (C1/D1) vector ctor/dtor. The name is a guess. */
    std::vector<TimeInfo> list;
    TimeInfoChain(const char *file);
    ~TimeInfoChain();
};

#endif
