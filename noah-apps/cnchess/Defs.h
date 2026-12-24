
#ifndef _DEFS_H_
#define _DEFS_H_


#define	MAX_PLY			4

#define	SIZE_X			9
#define	SIZE_Y			10
#define BOARD_SIZE		SIZE_X*SIZE_Y

#define MOVE_STACK		4096
#define HIST_STACK		1000

#define	DARK			0
#define	LIGHT			1

#define EMPTY			7

#define PAWN			0
#define BISHOP			1
#define ELEPHAN			2
#define KNIGHT			3
#define CANNON			4
#define ROOK			5
#define KING			6


struct MOVE { short from, dest; };
struct GEN_REC {  MOVE m; short prior; };
struct HIST_REC { MOVE m; int capture;};


#define	INFINITY		20000
#define NOMOVE				-1

#define HUMANTHINKING		0
#define COMPUTERTHINKING	1
#define GAMEOVER			2

#endif
