#include "sudgen.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int Solutions;

/* 1 if the number cannot be there, or if the grid is full: that is a solution, and the cell is emptied again */
int set_cell(sud_struct *s, int row, int col, int num)
{
    int i, j;

    if (s->num[row][col][num - 1] == SUD_NOT)
        return 1;
    s->cell[row][col] = num;
    s->count++;
    if (s->count == 81) {
        Solutions++;
        s->count--;
        s->cell[row][col] = 0;
        return 1;
    }
    s->num[row][col][num - 1] = SUD_IS;
    for (i = 0; i < 9; i++) {
        if (i != num - 1)
            s->num[row][col][i] = SUD_NOT;
        if (i != col)
            s->num[row][i][num - 1] = SUD_NOT;
        if (i != row)
            s->num[i][col][num - 1] = SUD_NOT;
    }
    for (i = row / 3 * 3; i < row / 3 * 3 + 3; i++)
        for (j = col / 3 * 3; j < col / 3 * 3 + 3; j++)
            if (row != i || col != j)
                s->num[i][j][num - 1] = SUD_NOT;
    return 0;
}

/* The find_ functions fill in what is certain: -1 = something found, 0 = nothing, 1 = contradiction or full */

/* cells with one number left */
int find_cells(sud_struct *s)
{
    int i, j, k, n, ret = 0;

    for (i = 0; i < 9; i++)
        for (j = 0; j < 9; j++) {
            if (s->cell[i][j])
                continue;
            n = 0;
            for (k = 0; k < 9; k++)
                if (s->num[i][j][k] == SUD_NOT)
                    n++;
            if (n < 8)
                continue;
            if (n != 8)
                return 1;
            for (k = 0; k < 9; k++)
                if (s->num[i][j][k] == SUD_MAYBE)
                    break;
            if (set_cell(s, i, j, k + 1))
                return 1;
            ret = -1;
        }
    return ret;
}

/* numbers with one place left in a block */
int find_grids(sud_struct *s)
{
    int num, a, b, i, j, n, ret = 0;

    for (num = 0; num < 9; num++)
        for (a = 0; a < 3; a++)
            for (b = 0; b < 3; b++) {
                n = 0;
                for (i = a * 3; i < a * 3 + 3; i++) {
                    for (j = b * 3; j < b * 3 + 3; j++) {
                        if (s->num[i][j][num] == SUD_IS) {
                            n = -1;
                            break;
                        }
                        if (s->num[i][j][num] == SUD_NOT)
                            n++;
                    }
                    if (n == -1)
                        break;
                }
                if (n < 8)
                    continue;
                if (n != 8)
                    return 1;
                for (i = a * 3; i < a * 3 + 3; i++) {
                    for (j = b * 3; j < b * 3 + 3; j++)
                        if (s->num[i][j][num] == SUD_MAYBE)
                            break;
                    if (j < b * 3 + 3)
                        break;
                }
                if (i == a * 3 + 3 || j == b * 3 + 3) {
                    printf("Internal error (find_grids)\n");
                    exit(1);
                }
                if (set_cell(s, i, j, num + 1))
                    return 1;
                ret = -1;
            }
    return ret;
}

/* numbers with one place left in a row */
int find_columns(sud_struct *s)
{
    int num, i, j, n, ret = 0;

    for (num = 0; num < 9; num++)
        for (i = 0; i < 9; i++) {
            n = 0;
            for (j = 0; j < 9; j++) {
                if (s->num[i][j][num] == SUD_IS) {
                    n = -1;
                    break;
                }
                if (s->num[i][j][num] == SUD_NOT)
                    n++;
            }
            if (n < 8)
                continue;
            if (n != 8)
                return 1;
            for (j = 0; j < 9; j++)
                if (s->num[i][j][num] == SUD_MAYBE)
                    break;
            if (j == 9) {
                printf("Internal error (find_columns)\n");
                exit(1);
            }
            if (set_cell(s, i, j, num + 1))
                return 1;
            ret = -1;
        }
    return ret;
}

/* numbers with one place left in a column */
int find_rows(sud_struct *s)
{
    int num, i, j, n, ret = 0;

    for (num = 0; num < 9; num++)
        for (j = 0; j < 9; j++) {
            n = 0;
            for (i = 0; i < 9; i++) {
                if (s->num[i][j][num] == SUD_IS) {
                    n = -1;
                    break;
                }
                if (s->num[i][j][num] == SUD_NOT)
                    n++;
            }
            if (n < 8)
                continue;
            if (n != 8)
                return 1;
            for (i = 0; i < 9; i++)
                if (s->num[i][j][num] == SUD_MAYBE)
                    break;
            if (i == 9) {
                printf("Internal error (find_rows)\n");
                exit(1);
            }
            if (set_cell(s, i, j, num + 1))
                return 1;
            ret = -1;
        }
    return ret;
}

int add_cells(sud_struct *s)
{
    int cells, rows, columns, grids;

    do {
        cells = find_cells(s);
        if (cells == 1)
            return 1;
        rows = find_rows(s);
        if (rows == 1)
            return 1;
        columns = find_columns(s);
        if (columns == 1)
            return 1;
        grids = find_grids(s);
        if (grids == 1)
            return 1;
    } while (cells | rows | columns | grids);
    return 0;
}

/* the empty cell with the fewest numbers left, and the first of them */
void find_assume(sud_struct *s, int *row, int *col, int *num)
{
    int i, j, k, n, max = -1;

    for (i = 0; i < 9; i++)
        for (j = 0; j < 9; j++) {
            if (s->cell[i][j])
                continue;
            n = 0;
            for (k = 0; k < 9; k++)
                if (s->num[i][j][k] == SUD_NOT)
                    n++;
            if (n > max) {
                *row = i;
                *col = j;
                max = n;
            }
        }
    for (k = 0; k < 9; k++)
        if (s->num[*row][*col][k] == SUD_MAYBE) {
            *num = k + 1;
            return;
        }
}

int solve(sud_struct *s)
{
    sud_struct t, u;
    int row, col, num;

    t = *s;
    if (add_cells(&t))
        return 1;
    if (Solutions == 2)
        return 0;
    *s = t;
    find_assume(&t, &row, &col, &num);
    if (!set_cell(&t, row, col, num)) {
        u = t;
        solve(&u);
        if (Solutions == 2)
            return 0;
    }
    t = *s;
    t.num[row][col][num - 1] = SUD_NOT;
    solve(&t);
    return 0;
}

void sud_struct_zero(sud_struct *s)
{
    int i, j, k;

    s->count = 0;
    for (i = 0; i < 9; i++)
        for (j = 0; j < 9; j++) {
            s->cell[i][j] = 0;
            for (k = 0; k < 9; k++)
                s->num[i][j][k] = SUD_MAYBE;
        }
}

/* numbers at random places until there is one solution only */
void fill(sud_struct *s)
{
    static sud_struct t;
    int row, col, num;

    while (1) {
        Solutions = 0;
        t = *s;
        do {
            row = random() % 9;
            col = random() % 9;
        } while (s->cell[row][col]);
        do {
            num = random() % 9;
        } while (s->num[row][col][num] != SUD_MAYBE);
        set_cell(&t, row, col, num + 1);
        solve(&t);
        if (Solutions == 1) {
            set_cell(s, row, col, num + 1);
            return;
        }
        if (Solutions == 0)
            continue;
        set_cell(s, row, col, num + 1);
    }
}

/* takes away the numbers that are not needed */
void thin(sud_struct *s)
{
    int left[9][9];
    sud_struct t, u;
    int i, j, k, l, n, c, r;

    n = s->count;
    for (i = 0; i < 9; i++)
        for (j = 0; j < 9; j++)
            left[i][j] = s->cell[i][j];
    for (; n; n--) {
        r = random() % n;
        c = -1;
        for (i = 0; i < 9; i++) {
            for (j = 0; j < 9; j++)
                if (left[i][j]) {
                    c++;
                    if (c == r)
                        break;
                }
            if (c == r)
                break;
        }
        sud_struct_zero(&t);
        for (k = 0; k < 9; k++)
            for (l = 0; l < 9; l++)
                if (s->cell[k][l] && (i != k || j != l))
                    set_cell(&t, k, l, s->cell[k][l]);
        Solutions = 0;
        memcpy(&u, &t, sizeof(sud_struct));
        solve(&u);
        if (Solutions != 2) {
            if (Solutions == 0) {
                printf("Error!\n");
                exit(1);
            }
            *s = t;
        }
        left[i][j] = 0;
    }
}

void init(sud_struct *s)
{
    sud_struct_zero(s);
    srandom(time(0));
}

void sudgen(sud_struct *s)
{
    init(s);
    fill(s);
    thin(s);
}
