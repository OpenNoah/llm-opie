/*
 * maze.cpp: the breadth-first maze path search used by QScreenWindows to
 * walk the pet (vendor TU 0x483bc0..0x486f40: GetFrontElem .. init_Maze, the
 * static-init functions 0x48422c..0x4843d0, printpass .. TravelMazeEx, then
 * the std::vector<MazePos0> instances).
 *
 * The maze array and its size are file-local; init_Maze copies a walking
 * map (int *map[rows], 1 = walkable) into it with a border of one blocked
 * cell, so the maze is (rows + 2) x (cols + 2) cells.
 *
 * Coordinates: TravelMazeEx takes 0-based positions; the maze has a border
 * of one cell, so TravelMaze works on 1-based ones.
 *
 * Vendor quirks kept:
 * - GetFrontElem falls off its end without a return value when q is NULL.
 * - InitMaze (the border) blocks row cols-1 instead of row rows-1, and
 *   neither it nor init_Maze checks the size against the 60 x 80 array.
 * - TravelMaze exits the program if the queue cannot be allocated, and
 *   leaks the queue header (and, when no path is found, never frees it:
 *   DeQueueAll is only called on success, and frees the nodes, not the
 *   queue).
 * - TravelMaze neither checks bounds nor resets the "visited" flags (the
 *   caller must call init_Maze/InitMaze2 first).
 * - DeQueueAll frees the nodes but leaves front/rear pointing at them.
 * - TravelMazeEx prints the 1-based coordinates in its error message.
 */
#include <stdio.h>
#include <stdlib.h>

#include "maze.h"

/* .bss: valibTrailPtList 0x727c10, Maze 0x727c1c (60 x 80 cells), s_rows
 * 0x73a81c, s_cols 0x73a820; names of the file-local ones guessed.
 * g++ 4.1 lays out globals in definition order, then the file statics: each
 * function (in source order) moves the statics it references, in reference
 * order, to the front. Hence init_Maze (s_rows, s_cols, Maze) is defined after
 * printmaze and before TravelMazeEx (Maze); emission order is unaffected. */
static int s_rows;
static int s_cols;
static maze0 Maze[60][80];
std::vector<MazePos0> valibTrailPtList;

MazePos0 GetFrontElem(queue *q)
{
    if (q != NULL)
        return q->front->pos;
    /* Vendor quirk: no return value when q is NULL. */
#if __GNUC__ > 4 || defined(__clang__)
    return MazePos0();  /* newer g++ emits no return at all here */
#endif
}

bool QueueEmpty(queue *q)
{
    if (q->front == NULL)
        return true;
    return false;
}

/* never called; name guessed */
int QueueLength(queue *q)
{
    int n = 0;
    QueueNode *node = q->front;

    while (node != NULL) {
        n++;
        node = node->next;
    }
    return n;
}

/* Copies the walking map into the maze, inside a border of blocked cells.
 * File-local; name guessed. */
static void InitMaze(maze0 (*maze)[80], void *map)
{
    int i = 0;
    int j = 0;
    int **p = NULL;

    for (j = 0; j < s_cols; j++)
        maze[0][j].pass = 0;
    for (i = 1; i < s_rows; i++)
        maze[i][0].pass = 0;
    /* Vendor quirk: the last row is rows - 1, not cols - 1. */
#ifdef __mips__
    for (j = 1; j < s_cols; j++)
        maze[s_cols - 1][j].pass = 0;
#else
    for (j = 1; j < s_cols && s_cols <= 60; j++)
        maze[s_cols - 1][j].pass = 0;
    for (j = 1; j < s_cols; j++)
        maze[s_rows - 1][j].pass = 0;
#endif
    for (i = 1; i < s_rows - 1; i++)
        maze[i][s_cols - 1].pass = 0;
    p = (int **)map;
    for (i = 0; i < s_rows - 2; i++)
        for (j = 0; j < s_cols - 2; j++)
            maze[i + 1][j + 1].pass = p[i][j];
}

void InitMaze2(maze0 (*maze)[80])
{
    int i;
    int j;

    for (i = 0; i < s_rows; i++) {
        for (j = 0; j < s_cols; j++) {
            maze[i][j].visited = false;
            maze[i][j].prev_x = 0;
            maze[i][j].prev_y = 0;
        }
    }
}

bool DeQueue(queue *q, MazePos0 *pos)
{
    QueueNode *node = NULL;

    if (q->front == NULL)
        return false;
    node = q->front;
    q->front = q->front->next;
    *pos = node->pos;
    free(node);
    return true;
}

queue *InitQueue()
{
    queue *q = NULL;

    if ((q = (queue *)malloc(sizeof(queue))) == NULL)
        return NULL;
    q->front = q->rear = NULL;
    return q;
}

bool EnQueue(queue *q, MazePos0 pos)
{
    QueueNode *node = NULL;

    if (q == NULL)
        return false;
    if ((node = (QueueNode *)malloc(sizeof(QueueNode))) == NULL)
        return false;
    node->pos = pos;
    node->next = NULL;
    if (q->rear != NULL)
        q->rear->next = node;
    q->rear = node;
    if (q->front == NULL)
        q->front = node;
    return true;
}

void DeQueueAll(queue *q)
{
    QueueNode *node = NULL;
    QueueNode *next = NULL;

    if (q->front != NULL) {
        node = q->front;
        while (node != NULL) {
            next = node->next;
            free(node);
            node = next;
        }
    }
}

/* Debug dump of the maze's "pass" flags; never called (no vendor .dynsym
 * entry), so the name is a guess. */
void printmaze(maze0 (*maze)[80])
{
    int i;
    int j;

    putchar('\n');
    for (i = 0; i < s_rows; i++) {
        for (j = 0; j < s_cols; j++)
            printf("%d ", maze[i][j].pass);
        putchar('\n');
    }
}

void init_Maze(void *map, int rows, int cols)
{
    s_rows = rows + 2;
    s_cols = cols + 2;
    InitMaze(Maze, map);
    InitMaze2(Maze);
}

void printpass(maze0 (*maze)[80], int sx, int sy, int ex, int ey)
{
    MazePos0 pos;
    std::vector<MazePos0> path;
    int px = ex;
    int py = ey;

    path.clear();
    while (ex != sx || ey != sy) {
        pos.x = ex;
        pos.y = ey;
        path.push_back(pos);
        px = maze[ex][ey].prev_x;
        py = maze[ex][ey].prev_y;
        ex = px;
        ey = py;
    }
    pos.x = ex;
    pos.y = ey;
    path.push_back(pos);
    valibTrailPtList.clear();
    for (int i = path.size() - 1; i >= 0; i--) {
        pos.x = path[i].x - 1;
        pos.y = path[i].y - 1;
        valibTrailPtList.push_back(pos);
    }
}

bool TravelMaze(maze0 (*maze)[80], int x, int y, int ex, int ey)
{
    MazePos0 pos;
    queue *q = InitQueue();
    int sx = x;
    int sy = y;
    int tx = ex;
    int ty = ey;
    int cx;
    int cy;

    if (q == NULL)
        exit(1);
    if (maze[x][y].pass == 0)
        return false;
    pos.x = x;
    pos.y = y;
    maze[x][y].prev_x = x;
    maze[x][y].prev_y = y;
    maze[x][y].visited = true;
    EnQueue(q, pos);
    while (!(QueueEmpty(q) || (x == ex && y == ey))) {
        pos = GetFrontElem(q);
        x = pos.x;
        y = pos.y;
        cx = pos.x;
        cy = pos.y;
        if (maze[x + 1][y].pass == 1 && !maze[x + 1][y].visited) {
            x++;
            pos.x = x;
            pos.y = y;
            EnQueue(q, pos);
            maze[x][y].visited = true;
            maze[x][y].prev_x = x - 1;
            maze[x][y].prev_y = y;
        }
        x = cx;
        y = cy;
        if (maze[x - 1][y].pass == 1 && !maze[x - 1][y].visited) {
            x--;
            pos.x = x;
            pos.y = y;
            EnQueue(q, pos);
            maze[x][y].visited = true;
            maze[x][y].prev_x = x + 1;
            maze[x][y].prev_y = y;
        }
        x = cx;
        y = cy;
        if (maze[x][y + 1].pass == 1 && !maze[x][y + 1].visited) {
            y++;
            pos.x = x;
            pos.y = y;
            EnQueue(q, pos);
            maze[x][y].visited = true;
            maze[x][y].prev_x = x;
            maze[x][y].prev_y = y - 1;
        }
        x = cx;
        y = cy;
        if (maze[x][y - 1].pass == 1 && !maze[x][y - 1].visited) {
            y--;
            pos.x = x;
            pos.y = y;
            EnQueue(q, pos);
            maze[x][y].visited = true;
            maze[x][y].prev_x = x;
            maze[x][y].prev_y = y + 1;
        }
        x = cx;
        y = cy;
        if (x == ex && y == ey) {
            printpass(maze, sx, sy, tx, ty);
            DeQueueAll(q);
            break;
        }
        DeQueue(q, &pos);
    }
    if (x == ex && y == ey)
        return true;
    return false;
}

bool TravelMazeEx(int sx, int sy, int ex, int ey)
{
    sx++;
    sy++;
    ex++;
    ey++;
    if (!TravelMaze(Maze, sx, sy, ex, ey)) {
        printf("\nSorry,from(%d,%d) to(%d,%d) is no path.\n", sx, sy, ex, ey);
        return false;
    }
    return true;
}
