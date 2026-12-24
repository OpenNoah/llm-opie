// Board.h: interface for the CBoard class.
//
// np1501: Board, Chess, Defs, Eval, Gen, Graphic, Move, OpeningBook and Search
// are from VSCCPW, the Windows version of VSCCP (Very Simple Chinese Chess
// Program) by Pham Hong Nguyen, Hanoi, 2000: vsccpw.zip, once on nchess.com.
// Its files say "Copyright (C) 2000" and name no licence; the site had it
// under "Open source codes". Ask the author before publishing it.
// The vendor's changes: Qt instead of MFC, redo, the pictures of the board.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_BOARD_H__1002C5C5_1451_11D3_AD7C_FBFC1AB73B66__INCLUDED_)
#define AFX_BOARD_H__1002C5C5_1451_11D3_AD7C_FBFC1AB73B66__INCLUDED_

#include "Defs.h"

#include <qstringlist.h>

//////////////////////////////////////////////////
class CBoard 
{
public:
	CBoard();
	virtual ~CBoard();


public:
// For opening book 
	static		QValueList<QString>	m_openingBook;	// need only one implement
	QString		m_symmetricLine[4];
	void		InitOpeningBook();
	bool		Readbook();
	short		SymmetricConvert(short m, short k);
	MOVE		GetOpeningBook();
	bool		FollowOpeningBook();
	void		UpdateNewMoveForFollowOpeningBook(short from, short dest);

// For interface
	void		ChangeSide();
	void		PreCalculate();
	void		ComputerThink(void);
	void		InitData();
	short		UpdateNewMove(short from, short dest);
	bool		IsThereLegalMove();
	bool		CheckLegalMove(short from, short dest);
	bool		UndoMove(short& from, short& dest);
	bool		CanUndoMove();
	bool		RedoMove(short& from, short& dest);	// np1501

	/* Data for interface 
	   We need duplicate data such as m_side, m_piece and so on
	   because while computer computes its move, the data will be
	   changed, but interface still needs original data for
	   display
	*/
	short		m_side_interface, m_xside_interface, m_hdp_interface;
	short		m_redo;		// np1501: moves that can be redone
	unsigned char		m_piece_interface[BOARD_SIZE], m_color_interface[BOARD_SIZE];
	short		m_gameState;
	MOVE		m_newmove;

protected:
// For calculation of move (Computer move)
	// data
	short		m_side, m_xside, m_ply, m_depth;
	unsigned char		m_piece[BOARD_SIZE], m_color[BOARD_SIZE];

	GEN_REC		m_gen_dat[MOVE_STACK];
	short		m_gen_begin[HIST_STACK], m_gen_end[HIST_STACK];
	HIST_REC	m_hist_dat[HIST_STACK];
	short		m_hdp;
	short		m_history[BOARD_SIZE][BOARD_SIZE];
	char		m_materialnumber[2][7];
	MOVE		m_pv[HIST_STACK];
	bool		m_bFollowPV;

	// Gen functions
	void		InitGen();
	bool		Attack (short pos, short side);
	bool		IsInCheck (short side);
	bool		CheckMoveLoop(short side);
	bool		IsSafeMove (short from, short dest);
	void		Gen_push(short from, short dest);
	bool		Gen();
	bool		GenCapture();

	// Make move functions
	bool		MakeMove(MOVE m);
	void		UnMakeMove(void);

	// Eval function
	short		Bonous(void);
	short		Eval(void);

	// AlphaBeta function
	short		AlphaBeta(short alpha, short beta, short depth);
	void		SetMaterial();
	void		Check_pv (void);
	void		Quicksort(short q, short r);
	void		Sort(void);
	short		Quiescence(short alpha, short beta);
};

extern CBoard m_Board;	// np1501

#endif // !defined(AFX_BOARD_H__1002C5C5_1451_11D3_AD7C_FBFC1AB73B66__INCLUDED_)
