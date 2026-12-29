/* See hwrletters.h. The letter is compared with drawn examples as a cloud of points, so neither the number of strokes nor
   their order or direction matters. */
#include "hwrletters.h"

#include <math.h>
#include <string.h>

enum { CLOUD = 48, MAX_POINTS = 1024, LETTERS = 26 };

struct Point { double x, y; int stroke; };

/* The strokes of each example, between ';', on a field of about 100 x 100 */
static const struct { char letter; const char *strokes; } examples[] = {
    { 'a', "70 30 50 12 28 25 15 55 25 85 48 95 68 75 74 45;75 10 75 78 86 95" },
    { 'a', "45 0 5 97;45 0 85 97;22 60 68 60" },
    { 'b', "20 0 20 95;20 58 40 42 65 46 75 68 63 90 40 97 20 88" },
    { 'b', "15 0 15 97;15 0 52 3 64 20 54 42 15 47;15 47 58 50 74 72 60 95 15 97" },
    { 'c', "75 20 50 5 25 15 10 48 20 82 45 95 75 84" },
    { 'd', "70 55 50 42 28 50 18 70 28 92 50 97 70 85;72 0 72 97" },
    { 'd', "15 0 15 97;15 0 48 5 74 30 74 65 50 92 15 97" },
    { 'e', "15 50 80 50 75 20 50 5 25 15 12 48 20 82 45 95 80 84" },
    { 'e', "75 2 15 2 15 97 78 97;15 50 65 50" },
    { 'f', "70 8 56 0 43 10 40 30 40 97;18 38 65 38" },
    { 'f', "75 2 15 2 15 97;15 48 62 48" },
    { 'g', "70 15 50 3 28 12 20 30 28 50 50 55 70 42;72 3 72 76 62 95 40 98 22 88" },
    { 'g', "78 18 50 2 20 15 8 50 20 85 50 97 78 82 78 55 50 55" },
    { 'h', "20 0 20 97;20 62 40 44 58 46 67 60 67 97" },
    { 'h', "12 0 12 97;75 0 75 97;12 50 75 50" },
    { 'i', "50 35 50 97;50 4 51 10" },
    { 'i', "50 0 50 97;28 0 72 0;28 97 72 97" },
    { 'j', "60 30 60 80 50 96 30 95;60 4 61 10" },
    { 'j', "62 0 62 75 48 95 25 90 14 72" },
    { 'k', "20 0 20 97;65 42 22 68 68 97" },
    { 'k', "15 0 15 97;75 0 17 55 78 97" },
    { 'l', "50 0 50 97" },
    { 'l', "15 0 15 97 75 97" },
    { 'l', "45 60 65 30 60 5 48 5 42 40 45 85 58 97 72 88" },
    { 'm', "5 25 5 85;5 45 20 25 36 27 44 45 44 85;44 45 58 25 75 27 84 45 84 85" },
    { 'm', "8 97 14 0 45 70 78 0 85 97" },
    { 'n', "15 8 15 95;15 38 35 12 58 12 72 32 72 95" },
    { 'n', "12 97 12 0 75 97 75 0" },
    { 'o', "48 3 22 15 10 48 22 83 48 96 74 83 86 48 74 15 48 3" },
    { 'p', "20 3 20 100;20 15 45 3 66 12 72 30 62 48 40 55 20 46" },
    { 'p', "15 97 15 0 52 2 70 22 56 47 15 52" },
    { 'q', "70 15 50 3 28 12 20 30 28 50 50 55 70 42;72 3 72 100" },
    { 'q', "70 15 50 3 28 12 20 30 28 50 50 55 70 42;72 3 72 98 90 84" },
    { 'q', "46 3 20 15 8 48 20 82 46 95 72 82 84 48 72 15 46 3;52 68 90 100" },
    { 'r', "25 5 25 95;25 45 42 18 68 10" },
    { 'r', "15 97 15 0 52 2 70 22 56 45 15 50;38 50 78 97" },
    { 's', "75 15 50 3 26 14 26 34 50 48 75 64 75 84 50 97 20 87" },
    { 't', "45 0 45 80 58 97 76 90;20 28 75 28" },
    { 't', "45 0 45 97;20 28 72 28" },
    { 't', "5 3 85 3;45 3 45 97" },
    { 'u', "15 5 15 65 30 93 54 93 72 65;72 5 72 80 84 95" },
    { 'u', "10 0 10 65 28 95 58 95 76 65 76 0" },
    { 'v', "10 5 45 95 80 5" },
    { 'w', "5 5 26 90 48 25 70 90 92 5" },
    { 'w', "5 5 10 65 25 90 42 75 48 25;48 25 55 75 70 90 86 65 92 5" },
    { 'x', "12 5 80 95;80 5 12 95" },
    { 'x', "8 12 30 12 45 50 60 88 82 86;80 10 60 12 45 50 28 88 8 88" },
    { 'y', "12 5 44 52;78 5 25 100" },
    { 'y', "15 3 15 34 32 52 56 48 70 34;72 3 72 74 58 96 25 92" },
    { 'y', "10 0 45 48;80 0 45 48 45 97" },
    { 'z', "10 8 80 8 12 92 82 92" }
};
enum { EXAMPLES = sizeof(examples) / sizeof(examples[0]) };

static double length(const Point &a, const Point &b)
{
    return sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y));
}

/* CLOUD points at the same distance along the strokes, the larger side 1 long, the middle at 0, 0 */
static bool makeCloud(const Point *in, int count, Point *out)
{
    double whole = 0;
    int i;
    for (i = 1; i < count; i++)
        if (in[i].stroke == in[i - 1].stroke)
            whole += length(in[i - 1], in[i]);
    if (count < 1 || whole <= 0)
        return false;

    const double step = whole / (CLOUD - 1);
    double left = 0;                            /* to the next point; the first one is in[0] */
    int n = 0;
    for (i = 1; i < count && n < CLOUD; i++) {
        if (in[i].stroke != in[i - 1].stroke)
            continue;
        const double part = length(in[i - 1], in[i]);
        double at = left;
        while (at <= part && n < CLOUD) {
            const double f = part > 0 ? at / part : 0;
            out[n].x = in[i - 1].x + f * (in[i].x - in[i - 1].x);
            out[n].y = in[i - 1].y + f * (in[i].y - in[i - 1].y);
            n++;
            at += step;
        }
        left = at - part;
    }
    while (n < CLOUD)
        out[n++] = in[count - 1];

    double x0 = in[0].x, x1 = x0, y0 = in[0].y, y1 = y0;
    for (i = 1; i < count; i++) {
        if (in[i].x < x0) x0 = in[i].x;
        if (in[i].x > x1) x1 = in[i].x;
        if (in[i].y < y0) y0 = in[i].y;
        if (in[i].y > y1) y1 = in[i].y;
    }
    const double size = x1 - x0 > y1 - y0 ? x1 - x0 : y1 - y0;
    for (i = 0; i < CLOUD; i++) {
        out[i].x = (out[i].x - (x0 + x1) / 2) / size;
        out[i].y = (out[i].y - (y0 + y1) / 2) / size;
    }
    return true;
}

/* How far the points of a are from b's, both ways */
static double distance(const Point *a, const Point *b)
{
    double sum = 0;
    for (int way = 0; way < 2; way++) {
        const Point *p = way ? b : a;
        const Point *q = way ? a : b;
        for (int i = 0; i < CLOUD; i++) {
            double best = 1e9;
            for (int j = 0; j < CLOUD; j++) {
                const double d = length(p[i], q[j]);
                if (d < best)
                    best = d;
            }
            sum += best * best;
        }
    }
    return sqrt(sum / (2 * CLOUD));
}

static int exampleStrokes(const char *s, Point *out)
{
    int n = 0;
    int stroke = 0;
    int value[2] = { 0, 0 };
    int which = 0;
    for (; ; s++) {
        if (*s >= '0' && *s <= '9') {
            value[which] = value[which] * 10 + *s - '0';
            continue;
        }
        if (which == 1) {
            out[n].x = value[0];
            out[n].y = value[1];
            out[n++].stroke = stroke;
            value[0] = value[1] = 0;
        }
        which = !which;
        if (*s == ';')
            stroke++;
        if (*s == 0)
            return n;
    }
}

int noahRecognizeLetter(const short *points, int count, char *result, int max)
{
    static Point known[EXAMPLES][CLOUD];
    static bool ready = false;
    int i;
    if (!ready) {
        for (i = 0; i < EXAMPLES; i++) {
            Point p[32];
            makeCloud(p, exampleStrokes(examples[i].strokes, p), known[i]);
        }
        ready = true;
    }
    result[0] = 0;

    Point in[MAX_POINTS];
    int n = 0;
    int stroke = 0;
    for (i = 0; i < count && n < MAX_POINTS; i++) {
        const short x = points[2 * i], y = points[2 * i + 1];
        if (x == -1 && y == -1)
            break;
        if (x == -1 && y == 0) {
            stroke++;
            continue;
        }
        /* a dot: a short line, else it has no length */
        if (n > 0 && in[n - 1].stroke != stroke && (i + 1 >= count || points[2 * i + 2] == -1)) {
            in[n].x = x;
            in[n].y = y - 1;
            in[n++].stroke = stroke;
            if (n == MAX_POINTS)
                break;
        }
        in[n].x = x;
        in[n].y = y;
        in[n++].stroke = stroke;
    }
    Point cloud[CLOUD];
    if (!makeCloud(in, n, cloud))
        return 0;

    double best[LETTERS];
    for (i = 0; i < LETTERS; i++)
        best[i] = 1e9;
    for (i = 0; i < EXAMPLES; i++) {
        const double d = distance(cloud, known[i]);
        if (d < best[examples[i].letter - 'a'])
            best[examples[i].letter - 'a'] = d;
    }
    double first = 0;
    int found = 0;
    while (found < max) {
        int l = 0;
        for (i = 1; i < LETTERS; i++)
            if (best[i] < best[l])
                l = i;
        if (found == 0)
            first = best[l];
        else if (best[l] > first * 1.4 + 0.01)  /* the others only if they are nearly as good */
            break;
        result[found++] = 'a' + l;
        best[l] = 1e9;
    }
    result[found] = 0;
    return found;
}
