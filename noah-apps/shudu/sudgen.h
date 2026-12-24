/* Sudoku generator of shudu. The functions have their names in the vendor's program; whether the vendor wrote it or took it from somewhere is
 * not known. The names of the fields are ours. */
#ifndef SUDGEN_H
#define SUDGEN_H

/* what is known about a number in a cell */
enum { SUD_IS = 0, SUD_NOT = 1, SUD_MAYBE = 2 };

typedef struct {
    int cell[9][9];         /* 1 to 9, 0 = empty */
    int num[9][9][9];       /* SUD_... of number + 1 */
    int count;              /* cells that are filled */
} sud_struct;

#ifdef __cplusplus
extern "C" {
#endif

extern int Solutions;       /* found by solve(), which stops at 2 */

int set_cell(sud_struct *s, int row, int col, int num);
int find_cells(sud_struct *s);
int find_grids(sud_struct *s);
int find_columns(sud_struct *s);
int find_rows(sud_struct *s);
int add_cells(sud_struct *s);
void find_assume(sud_struct *s, int *row, int *col, int *num);
int solve(sud_struct *s);
void sud_struct_zero(sud_struct *s);
void fill(sud_struct *s);
void thin(sud_struct *s);
void init(sud_struct *s);
void sudgen(sud_struct *s);     /* a new puzzle with one solution */

#ifdef __cplusplus
}
#endif

#endif
