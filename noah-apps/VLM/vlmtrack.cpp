/* find_ct: a unit of its own in the vendor binary, after the interpreter (the file name is ours). */
#include <math.h>
#include "vlmkernel.h"
#include "vlmath.h"
#include "nk2pub.h"

/* Is the point (x, y) of the screen on the arc track no? 1 within 10
 * pixels of the circle and between the two end angles, else 0. */
int find_ct(int no, int x, int y)
{
    double e = ENLARGE;
    int cx = CENTRX;
    int cy = CENTRY;
    double px = cx + CT[no][0] / e;
    double py = cy - CT[no][1] / e;
    px = x - px;
    py = y - py;
    double r = sqrt(vlpow(px, 2) + vlpow(py, 2));
    if (fabs(r - CT[no][4] / ENLARGE) > 10)
        return 0;
    double dx = (x - cx) * e - CT[no][0];
    double dy = (cy - y) * e - CT[no][1];
    double l = sqrt(vlpow(dx, 2) + vlpow(dy, 2));
    if (l < LITTLE_D)
        return 0;
    double a = asin(dy / l);
    if (dx < 0)
        a = M_PI - a;
    if (a < 0)
        a += 2 * M_PI;
    if (a >= CT[no][2] && a <= CT[no][3])
        return 1;
    if (a >= CT[no][2] + 2 * M_PI && a <= CT[no][3] + 2 * M_PI)
        return 1;
    return 0;
}
