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
#include "CCnchessView.h"

#include <qapplication.h>
#include <qcursor.h>
#include <string.h>


/***** SEARCH *****/
void CBoard::Check_pv (void)
{
	short i;
	for (m_bFollowPV=false, i=m_gen_begin[m_ply]; i<m_gen_end[m_ply]; i++)
		if (m_gen_dat[i].m.from==m_pv[m_ply].from && m_gen_dat[i].m.dest==m_pv[m_ply].dest) {
			m_bFollowPV = true; m_gen_dat[i].prior += 1000; return;
		}
}


void CBoard::Quicksort(short q, short r)
{
	short 	i, j, x;
	GEN_REC g;

	i = q; j = r; x = m_gen_dat[(q+r)/2].prior;

	do {
		while (m_gen_dat[i].prior > x) i++;
		while (m_gen_dat[j].prior < x) j--;
		if (i <= j) {
			g = m_gen_dat[i]; m_gen_dat[i] = m_gen_dat[j];
			m_gen_dat[j] = g; i++; j--;
		}
	} while (i<=j);

	if (q < j) Quicksort(q, j); if (i < r) Quicksort(i, r);
}


void CBoard::Sort(void)
{
	Quicksort(m_gen_begin[m_ply], m_gen_end[m_ply]-1);
}

short CBoard::Quiescence(short alpha, short beta)
{
	short i, value, best;

	value = Eval();
	if (value >= beta) return value;
	if (value > alpha) alpha = value;

	GenCapture();
	if (m_gen_begin[m_ply] >= m_gen_end[m_ply]) return value;
	if (m_bFollowPV) Check_pv(); Sort(); best = -INFINITY;

	for (i = m_gen_begin[m_ply];i<m_gen_end[m_ply] && best<beta; i++) {
		if (best > alpha) alpha = best;

		if (MakeMove(m_gen_dat[i].m)) value = 1000-m_ply;
		else value = -Quiescence(-beta, -alpha);
		UnMakeMove();

		if (value > best) {
			best = value; m_pv[m_ply] = m_gen_dat[i].m;
		}
	}

	return best;
}

/* Search game tree by alpha-beta algorith */
short CBoard::AlphaBeta(short alpha, short beta, short depth)
{
	short i, value, best;

	if (!depth) return Quiescence(alpha, beta);

	Gen();
	best = -INFINITY;

	for (i=m_gen_begin[m_ply]; i<m_gen_end[m_ply] && best<beta; i++) {
		if (best > alpha) alpha = best;

		if (MakeMove(m_gen_dat[i].m)) value = 1000-m_ply;
		else value = -AlphaBeta(-beta, -alpha, depth-1);
		UnMakeMove();

		if (value > best) {
			best = value; if (!m_ply) m_newmove = m_gen_dat[i].m;
		}
	}

	return best;
}


void CBoard::ComputerThink(void)
{
	PreCalculate();

	if (FollowOpeningBook()) return;

	QCursor wait(WaitCursor);
	m_cnchessview->setCursor(wait);

	InitGen();
	SetMaterial();

	m_pv[0].from = NOMOVE;
	memset(&m_history, 0, sizeof(m_history));

	m_newmove.from = NOMOVE;

	for (short depth=1; depth<=MAX_PLY; depth++) {
		m_bFollowPV = true;
		short best = AlphaBeta(-INFINITY, INFINITY, depth);
		if (m_newmove.from==NOMOVE) break;
	}

	QCursor arrow(ArrowCursor);
	m_cnchessview->setCursor(arrow);
}
