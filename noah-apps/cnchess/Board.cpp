/*
	VSCCPW - Very Simple Chinese Chess Program for Windows
	Source code for MS Visual C++ 6.0
	Written by Pham Hong Nguyen
	Faculty of Information Technology - Vietnam National University, Hanoi
	Home page: http://www.Geocities.com/SiliconValley/Grid/6544/
	Email    : phhnguyen@yahoo.com

	np1501: changed by the vendor for Qt, see Board.h
*/


//////////////////////////////////////////////////////////////////////
//
// Board.cpp: implementation of the CBoard class.
//
//////////////////////////////////////////////////////////////////////

#include <stdio.h>	// np1501: not needed, but the compiled code is then the vendor's
#include "Board.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CBoard m_Board;

CBoard::CBoard()
{
	InitData();		// np1501
}

CBoard::~CBoard()
{
}


void CBoard::SetMaterial()
{
	int i;

	for (i=0; i<7; i++) {
		m_materialnumber[0][i] = 0;
		m_materialnumber[1][i] = 0;
	}

	for (i=0; i<90; i++)
		if (m_piece[i] != EMPTY) 
			m_materialnumber[m_color[i]][m_piece[i]]++;
}

void CBoard::InitData()
{
	static unsigned char color[BOARD_SIZE]= {
		0, 0, 0, 0, 0, 0, 0, 0, 0,
		7, 7, 7, 7, 7, 7, 7, 7, 7,
		7, 0, 7, 7, 7, 7, 7, 0, 7,
		0, 7, 0, 7, 0, 7, 0, 7, 0,
		7, 7, 7, 7, 7, 7, 7, 7, 7,
		7, 7, 7, 7, 7, 7, 7, 7, 7,
		1, 7, 1, 7, 1, 7, 1, 7, 1,
		7, 1, 7, 7, 7, 7, 7, 1, 7,
		7, 7, 7, 7, 7, 7, 7, 7, 7,
		1, 1, 1, 1, 1, 1, 1, 1, 1},

	piece[BOARD_SIZE]= {
		5, 3, 2, 1, 6, 1, 2, 3, 5,
		7, 7, 7, 7, 7, 7, 7, 7, 7,
		7, 4, 7, 7, 7, 7, 7, 4, 7,
		0, 7, 0, 7, 0, 7, 0, 7, 0,
		7, 7, 7, 7, 7, 7, 7, 7, 7,
		7, 7, 7, 7, 7, 7, 7, 7, 7,
		0, 7, 0, 7, 0, 7, 0, 7, 0,
		7, 4, 7, 7, 7, 7, 7, 4, 7,
		7, 7, 7, 7, 7, 7, 7, 7, 7,
		5, 3, 2, 1, 6, 1, 2, 3, 5};

	for (int i=0; i<BOARD_SIZE; i++) {
		m_piece_interface[i] = piece[i];
		m_color_interface[i] = color[i];
	}
	m_side_interface = LIGHT; m_xside_interface = DARK;
	m_hdp_interface = 0;
	m_redo = 0;
	m_gameState = HUMANTHINKING;
	InitOpeningBook();
}

void CBoard::PreCalculate()
{
	for (int i=0; i<90; i++) {
		m_piece[i] = m_piece_interface[i];
		m_color[i] = m_color_interface[i];
	}

	m_hdp = m_hdp_interface;
	m_side = m_side_interface;
	m_xside = m_xside_interface;
}

void CBoard::ChangeSide()
{
	short t = m_side_interface;
	m_side_interface = m_xside_interface; m_xside_interface = t;
}

short CBoard::UpdateNewMove(short from, short dest)
{
	if (from==NOMOVE || dest==NOMOVE) return true;
#ifndef __mips__
	// np1501: a game of 1000 moves writes behind m_hist_dat; it ends here before
	if (m_hdp_interface >= HIST_STACK-100) return true;
#endif

	m_hist_dat[m_hdp_interface].m.from = from;
	m_hist_dat[m_hdp_interface].m.dest = dest;

	unsigned char p = m_piece_interface[dest];
	m_hist_dat[m_hdp_interface].capture = p;

	m_piece_interface[dest] = m_piece_interface[from];
	m_piece_interface[from] = EMPTY;
	m_color_interface[dest] = m_color_interface[from];
	m_color_interface[from] = EMPTY;

	m_hdp_interface++;

	UpdateNewMoveForFollowOpeningBook(from, dest);
#ifdef NOAH_HOST_PORT
	m_redo = 0;		// the moves taken back before do not belong to this game
#endif
	return p == KING;
}

bool CBoard::UndoMove(short& from, short& dest)
{
	if (!m_hdp_interface) return false;
	m_hdp_interface--;
	m_redo++;

	from = m_hist_dat[m_hdp_interface].m.from;
	dest = m_hist_dat[m_hdp_interface].m.dest;
	unsigned char p = m_hist_dat[m_hdp_interface].capture;

	m_piece_interface[from] = m_piece_interface[dest];
	m_piece_interface[dest] = p;
	m_color_interface[from] = m_color_interface[dest];
	if (p==EMPTY)
		m_color_interface[dest] = EMPTY;
	else
		m_color_interface[dest] = (unsigned char)m_side_interface;

	ChangeSide();
	// np1501: the computer's turn is only shown, it does not start to think
	if (m_hdp_interface%2 == 1)
		m_Board.m_gameState = COMPUTERTHINKING;
	else
		m_Board.m_gameState = HUMANTHINKING;
	return true;
}

// np1501, vendor bug: a new move after an undo does not clear m_redo, a redo then
// repeats old moves with whatever is on their fields
bool CBoard::RedoMove(short& from, short& dest)
{
	if (!m_redo) return false;
	m_redo--;

	from = m_hist_dat[m_hdp_interface].m.from;
	dest = m_hist_dat[m_hdp_interface].m.dest;

	m_piece_interface[dest] = m_piece_interface[from];
	m_piece_interface[from] = EMPTY;
	m_color_interface[dest] = m_color_interface[from];
	m_color_interface[from] = EMPTY;

	m_hdp_interface++;

	ChangeSide();
	if (m_hdp_interface%2 == 1)
		m_Board.m_gameState = COMPUTERTHINKING;
	else
		m_Board.m_gameState = HUMANTHINKING;
	return true;
}

bool CBoard::CanUndoMove()
{
	return m_hdp_interface;
}

bool CBoard::IsThereLegalMove()
{
	PreCalculate();
	return Gen();
}

bool CBoard::CheckLegalMove(short from, short dest)
{
	PreCalculate();
	InitGen();
	Gen();
	for (int i=m_gen_begin[0]; i<m_gen_end[0]; i++)
		if (m_gen_dat[i].m.from==from && m_gen_dat[i].m.dest==dest)
			return true;

	return false;
}
