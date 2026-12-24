/*
	VSCCPW - Very Simple Chinese Chess Program for Windows
	Source code for MS Visual C++ 6.0
	Written by Pham Hong Nguyen
	Faculty of Information Technology - Vietnam National University, Hanoi
	Home page: http://www.Geocities.com/SiliconValley/Grid/6544/
	Email    : phhnguyen@yahoo.com

	np1501: changed by the vendor for Qt, see Board.h
*/

#include "Board.h"


/***** MOVE *****/
bool CBoard::MakeMove(MOVE m)
{
	short	p, from, dest, t;

	from = m.from; dest = m.dest; 
	p = m_piece[dest];
	if (p!= EMPTY) m_materialnumber[m_xside][p]--;
	m_hist_dat[m_hdp].m = m; m_hist_dat[m_hdp].capture = p;
	m_piece[dest] = m_piece[from]; m_piece[from] = EMPTY;
	m_color[dest] = m_color[from]; m_color[from] = EMPTY;
	m_hdp++; m_ply++;
	t = m_side; m_side = m_xside; m_xside = t;
	return p == KING;
}


void CBoard::UnMakeMove()
{
	short from, dest, t;
	unsigned char p;

	m_hdp--; m_ply--; t = m_side; m_side = m_xside; m_xside = t;
	from = m_hist_dat[m_hdp].m.from; dest = m_hist_dat[m_hdp].m.dest;
	p = m_hist_dat[m_hdp].capture;
	m_piece[from] = m_piece[dest]; m_piece[dest] = p;
	m_color[from] = m_color[dest]; m_color[dest] = EMPTY;
	if (p != EMPTY) {
		m_color[dest] = (unsigned char)m_xside;
		m_materialnumber[m_xside][p]++;
	}
}
