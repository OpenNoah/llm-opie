/*
 * maze.h: the breadth-first path search over the walking map (maze.cpp,
 * vendor TU 0x483bc0..0x486f40). Used by QScreenWindows.
 */
#ifndef MAZE_H
#define MAZE_H

#include <vector>

/* A maze position (8 bytes). */
struct MazePos0
{
    int x;
    int y;
};

/* One maze cell (16 bytes); the maze is maze0[60][80], indexed [x][y]
 * ([row][col] of the walking map, plus a border of one cell). */
struct maze0
{
    int pass;                       /* +0x0 1 = walkable */
    int prev_x;                     /* +0x4 where the search came from */
    int prev_y;                     /* +0x8 */
    bool visited;                   /* +0xc */
};

/* A queue node (12 bytes, malloc'ed); the struct's name is unknown. */
struct QueueNode
{
    MazePos0 pos;                   /* +0x0 */
    QueueNode *next;                /* +0x8 */
};

/* The breadth-first search queue (8 bytes, malloc'ed). */
struct queue
{
    QueueNode *front;               /* +0x0 */
    QueueNode *rear;                /* +0x4 */
};

MazePos0 GetFrontElem(queue *q);
bool QueueEmpty(queue *q);
int QueueLength(queue *q);          /* never called; name guessed */
void InitMaze2(maze0 (*maze)[80]);
void init_Maze(void *map, int rows, int cols);
void printpass(maze0 (*maze)[80], int sx, int sy, int ex, int ey);
void printmaze(maze0 (*maze)[80]);    /* never called; name a guess */
void DeQueueAll(queue *q);
bool DeQueue(queue *q, MazePos0 *pos);
bool EnQueue(queue *q, MazePos0 pos);
queue *InitQueue();
bool TravelMaze(maze0 (*maze)[80], int x, int y, int ex, int ey);
bool TravelMazeEx(int sx, int sy, int ex, int ey);

/* The path found by the last TravelMaze, start first, in 0-based
 * coordinates (vendor .bss 0x727c10). */
extern std::vector<MazePos0> valibTrailPtList;

#endif
