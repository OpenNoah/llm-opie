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
class TimeInfoChain : public std::vector<TimeInfo>
{
public:
    TimeInfoChain(const char *file);
    ~TimeInfoChain();
};

#endif
