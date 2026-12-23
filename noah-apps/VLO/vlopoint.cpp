/* vlopoint.cpp: comparison of points, with the dead band of vloSign. */

#include "vloutensil.h"
#include "vlokernel.h"

bool operator==(const VLOPoint& a, const VLOPoint& b)
{
    return vloSign(a.x - b.x) == 0 && vloSign(a.y - b.y) == 0;
}

bool operator!=(const VLOPoint& a, const VLOPoint& b)
{
    return !(a == b);
}
