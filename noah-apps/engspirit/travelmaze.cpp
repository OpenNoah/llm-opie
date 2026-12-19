/*
 * travelmaze.cpp: the breadth-first maze path search (vendor 0x4843d0..
 * 0x485760, with the std::vector<MazePos0> instances to 0x486f40).
 *
 * These functions are the second half of the maze TU that starts in unit
 * u02 (GetFrontElem 0x483bc0 .. init_Maze, then its static-init functions
 * at 0x48422c..0x4843d0, placed mid-TU by the compiler's call-graph
 * ordering). They belong in the same source file: TravelMazeEx and init_Maze
 * both address the maze array as a file-local object (GOT page + offset).
 * Merge this file into the maze TU; until then it defines its own copy of
 * the static array.
 *
 * Coordinates: TravelMazeEx takes 0-based positions; the maze has a border
 * of one cell, so TravelMaze works on 1-based ones.
 *
 * Vendor quirks kept:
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

#include "prov_u03.h"

/* The maze (vendor .bss 0x727c1c, 60 x 80 cells); file-local in the maze
 * TU. */
static maze0 Maze[60][80];

bool TravelMaze(maze0 (*maze)[80], int x, int y, int ex, int ey);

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

queue *InitQueue()
{
    queue *q = NULL;

    if ((q = (queue *)malloc(sizeof(queue))) == NULL)
        return NULL;
    q->front = q->rear = NULL;
    return q;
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
