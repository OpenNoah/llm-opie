/*
	VSCCPW - Very Simple Chinese Chess Program for Windows
	Source code for MS Visual C++ 6.0
	Written by Pham Hong Nguyen
	Faculty of Information Technology - Vietnam National University, Hanoi
	Home page: http://www.Geocities.com/SiliconValley/Grid/6544/
	Email    : phhnguyen@yahoo.com

	np1501: changed by the vendor for Qt, see Board.h
*/


/***** OPENING BOOK *****/
/*
	When you have a move's line, it may be not in opening book but
	one of its symmetry may be in. So, you have to convert move's line into all
	of symmetrical forms. There are 4 symmetrical forms as the following:
		(1) normal move
		(2) vertical axial symmetry
		(3) horizontal axial symmetry
		(4) central symmetry
	After finding out a symmetry in opening book, you can get a new move
	and convert it into normal move.
*/

#include "Board.h"

#include <qfile.h>
#include <qtextstream.h>
#include <qpe/qpeapplication.h>


#define		BOOKFILENAME	"BOOK.DAT"
static bool bStateBook=false;
QValueList<QString>	CBoard::m_openingBook
#ifndef __mips__
	// np1501: m_Board fills it in its constructor; without this only .ctors, which
	// runs from the last object to the first, has it ready by then
	__attribute__((init_priority(200)))
#endif
	;

void CBoard::UpdateNewMoveForFollowOpeningBook(short from, short dest)
{
#ifdef NOAH_HOST_PORT
	if (bStateBook) {
		/* the moves before this one: after an undo the lines are longer */
		uint k = (m_hdp_interface-1)*2;
		for (int i=0; i<4; i++) {
			if (k > m_symmetricLine[i].length())
				continue;
			m_symmetricLine[i].truncate(k);
			m_symmetricLine[i] += QChar(SymmetricConvert(from, i));
			m_symmetricLine[i] += QChar(SymmetricConvert(dest, i));
		}
	}
#else
	if (bStateBook)
		if (m_hdp_interface*2<=m_symmetricLine[0].length()+2) {
			/* Save 4 symmetrical forms */
			int k = m_hdp_interface*2;
			for (int i=0; i<4; i++) {
				if (k<m_symmetricLine[i].length())
					m_symmetricLine[i].left(k);
				m_symmetricLine[i] += (char)SymmetricConvert(from, i);
				m_symmetricLine[i] += (char)SymmetricConvert(dest, i);
			}
		}
#endif
}

bool CBoard::Readbook()
{
	static bool bReadBook=false;

	if (bReadBook) return bStateBook;

	bReadBook = true; // one time only
	m_openingBook.clear();

	QFile f(QPEApplication::qpeDir() + "/data/cnchess/" + BOOKFILENAME);
	if ( !f.open(IO_ReadOnly))
		return false;
	QTextStream ar(&f);

	QString s, line;
#ifdef NOAH_HOST_PORT	// a line has the fields of all moves, "H2E2 B9C7 ..."
	while (!ar.atEnd()) {
		s = ar.readLine();
		line = "";
		for (uint i=0; i+1<s.length() && s[i]!=';'; i++) {
			int x = s[i].unicode()-'A', y = s[i+1].unicode()-'0';
			if (x>=0 && x<SIZE_X && y>=0 && y<SIZE_Y) {
				line += QChar((SIZE_Y-1-y)*SIZE_X + x);
				i++;
			}
		}
#else
	while (s = ar.readLine()) {
		line = "";
		/* Convert string into position */
		for (int i=0; i<s.length() && s[i]!=';'; i++)
			if (s[i] >= 'A') {
				// np1501, vendor bug: digitValue() of a letter is -1, so no line of the book ever fits
				line += char(QChar(s[i]).digitValue()-65 + (SIZE_X-QChar(s[i+1]).digitValue()+48)*SIZE_X);
				i++;
			}
#endif

		if (!line.isEmpty()) { 	/* save in single linked list */
			m_openingBook.append(line);
			bStateBook = true;
		}
	}

	return bStateBook;
}

/* Convert a position into a symmetrical position */
short CBoard::SymmetricConvert(short m, short k)
{
	switch (k) {
		case 0: return m;
		case 1: return m+SIZE_X-1-2*(m%SIZE_X);
		case 2: return m + (SIZE_Y-1 - 2*(m/SIZE_X))*SIZE_X;
		case 3: return BOARD_SIZE-1-m;
	}
	return m;
}

/*
 Search opening book list for one of symmetrical lines. If it is found,
 get new move and convert it into normal move by the symmetrical kind.
*/
MOVE CBoard::GetOpeningBook()
{
	int		k, sk;			/* sk: symmetrical kind */
	bool	b=false;
	QString line;
	MOVE	move;

	move.from = NOMOVE;

	/* Computer go first */
	if (!m_hdp_interface) {
		if (m_side_interface==DARK) sk = 2; else sk = 0;
		k = 0; b = true;
	} else
		if (m_hdp_interface*2==m_symmetricLine[0].length()) {
			int p = m_openingBook.count();

			while (p!=0) {
#ifdef NOAH_HOST_PORT	// began behind the last line, and shorter lines fitted
				p--;
				line = m_openingBook[p];
				if ((int)line.length() < m_hdp_interface*2+2)
					continue;
#else
				line = m_openingBook[p];
				p--;
#endif
				for(sk=0; sk<4; sk++) {
					b = true;
					for (k=0; k<m_hdp_interface*2 && b; k++)
						if (m_symmetricLine[sk][k]!=line[k])
							b = false;
					if (b) break;
				}
				if (b) break;
			}
		}

	/* Convert new move into normal */
#ifdef NOAH_HOST_PORT
	if (b && (int)line.length() >= k+2) {
		move.from = SymmetricConvert(line.at(k).unicode(), sk);
		move.dest = SymmetricConvert(line.at(k+1).unicode(), sk);
		if (!CheckLegalMove(move.from, move.dest))
			move.from = NOMOVE;
	}
	return move;
#endif
	if (b) {
		move.from = SymmetricConvert(line.at(k).digitValue(), sk);
		move.dest = SymmetricConvert(line.at(k+1).digitValue(), sk);
	}

	return move;
}


bool CBoard::FollowOpeningBook()
{
	if (!bStateBook) return false;

	m_newmove = GetOpeningBook();
	return (m_newmove.from!=NOMOVE);
}

// Call this function in the begining of new game
void CBoard::InitOpeningBook()
{
	Readbook();

	for (int i=0; i<4; i++) {
		m_symmetricLine[i] = "";
	}
}
