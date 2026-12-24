/*
	VSCCPW - Very Simple Chinese Chess Program for Windows
	Source code for MS Visual C++ 6.0
	Written by Pham Hong Nguyen
	Faculty of Information Technology - Vietnam National University, Hanoi
	Home page: http://www.Geocities.com/SiliconValley/Grid/6544/
	Email    : phhnguyen@yahoo.com

	np1501: changed by the vendor for Qt, see Board.h
*/
// Graphic.cpp: implementation of the CGraphic class.
//
//////////////////////////////////////////////////////////////////////

#include "Graphic.h"
#include "Defs.h"

#include <qpixmap.h>
#include <qpe/qpeapplication.h>

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CGraphic graphic;

CGraphic::CGraphic()
{
}

CGraphic::~CGraphic()
{
}

void CGraphic::InitGraphic()
{
	static bool init = false;

	if (init) return;	// one time only
	init = true;

	m_xcell = 24; m_ycell = 23;
	for (int i=1; i<16; i++)
		switch (i) {
			case 1: m_image[0].load(QPEApplication::qpeDir() + "/pics/np1000/cnchess/" + "rpawn.png"); break;
			case 2: m_image[1].load(QPEApplication::qpeDir() + "/pics/np1000/cnchess/" + "rbishop.png"); break;
			case 3: m_image[2].load(QPEApplication::qpeDir() + "/pics/np1000/cnchess/" + "rminister.png"); break;
			case 4: m_image[3].load(QPEApplication::qpeDir() + "/pics/np1000/cnchess/" + "rhorse.png"); break;
			case 5: m_image[4].load(QPEApplication::qpeDir() + "/pics/np1000/cnchess/" + "rcannon.png"); break;
			case 6: m_image[5].load(QPEApplication::qpeDir() + "/pics/np1000/cnchess/" + "rrook.png"); break;
			case 7: m_image[6].load(QPEApplication::qpeDir() + "/pics/np1000/cnchess/" + "rmarshal.png"); break;
			case 8: m_image[7].load(QPEApplication::qpeDir() + "/pics/np1000/cnchess/" + "bpawn.png"); break;
			case 9: m_image[8].load(QPEApplication::qpeDir() + "/pics/np1000/cnchess/" + "bbishop.png"); break;
			case 10: m_image[9].load(QPEApplication::qpeDir() + "/pics/np1000/cnchess/" + "bminister.png"); break;
			case 11: m_image[10].load(QPEApplication::qpeDir() + "/pics/np1000/cnchess/" + "bhorse.png"); break;
			case 12: m_image[11].load(QPEApplication::qpeDir() + "/pics/np1000/cnchess/" + "bcannon.png"); break;
			case 13: m_image[12].load(QPEApplication::qpeDir() + "/pics/np1000/cnchess/" + "brook.png"); break;
			case 14: m_image[13].load(QPEApplication::qpeDir() + "/pics/np1000/cnchess/" + "bgeneral.png"); break;
			case 15: m_image[14].load(QPEApplication::qpeDir() + "/pics/np1000/cnchess/" + "selected.png"); break;
		}

	rectBoard.setLeft(XMARGIN);
	rectBoard.setRight(XMARGIN + m_xcell*9);
	rectBoard.setTop(YMARGIN);
	rectBoard.setBottom(YMARGIN + m_ycell*10);
#ifndef __mips__
	// np1501, vendor bug: right and bottom belong to a QRect, not to a CRect; a
	// click there gives a field behind the board
	rectBoard.setRight(rectBoard.right() - 1);
	rectBoard.setBottom(rectBoard.bottom() - 1);
#endif
}

void CGraphic::DrawGrid(QPainter *pDC)
{
	pDC->drawPixmap(QPoint(0, 0), QPixmap(QPEApplication::qpeDir() + "/pics/np1000/cnchess/" + "backpixmain.png"));

	// main grid
	QPen oldPen;
	oldPen = pDC->pen();
	QPen pen(Qt::black, 0, Qt::SolidLine);
	pDC->setPen(pen);

	int i, x1, x2, y1, y2;
	x1 = rectBoard.left()+m_xcell/2;	y1 = rectBoard.top()+m_ycell/2;
	x2 = x1+m_xcell*8;				y2 = y1+m_ycell*9;

	for (i=0; i<10; i++) {
		pDC->moveTo(x1,y1+i*m_ycell);
		pDC->lineTo(x2,y1+i*m_ycell);
	}

	pDC->moveTo(x1,y1);
	pDC->lineTo(x1,y2);
	pDC->moveTo(x2,y1);
	pDC->lineTo(x2,y2);

	for (i=1; i<8; i++) {
		pDC->moveTo(x1+i*m_xcell,y1);
		pDC->lineTo(x1+i*m_xcell,y1+4*m_ycell);
		pDC->moveTo(x1+i*m_xcell,y1+5*m_ycell);
		pDC->lineTo(x1+i*m_xcell,y2);
	}

	// King palace 1
	pDC->moveTo(x1+3*m_xcell,y1);
	pDC->lineTo(x1+5*m_xcell,y1+2*m_ycell);
	pDC->moveTo(x1+5*m_xcell,y1);
	pDC->lineTo(x1+3*m_xcell,y1+2*m_ycell);

	// King palace 2
	pDC->moveTo(x1+3*m_xcell,y1+7*m_ycell);
	pDC->lineTo(x1+5*m_xcell,y1+9*m_ycell);
	pDC->moveTo(x1+5*m_xcell,y1+7*m_ycell);
	pDC->lineTo(x1+3*m_xcell,y1+9*m_ycell);

	// Pawn positions
	for (int j=3; j<=6; j+=3)
		for (i=2; i<=6; i+=2)
			DrawMark(pDC, x1+i*m_xcell,y1+j*m_ycell, 3);
	DrawMark(pDC,x1,y1+3*m_ycell, 2);
	DrawMark(pDC,x1,y1+6*m_ycell, 2);
	DrawMark(pDC,x1+8*m_xcell,y1+3*m_ycell, 1);
	DrawMark(pDC,x1+8*m_xcell,y1+6*m_ycell, 1);

	// Cannon positions
	DrawMark(pDC,x1+m_xcell,y1+2*m_ycell, 3);
	DrawMark(pDC,x1+7*m_xcell,y1+2*m_ycell, 3);
	DrawMark(pDC,x1+m_xcell,y1+7*m_ycell, 3);
	DrawMark(pDC,x1+7*m_xcell,y1+7*m_ycell, 3);

	pDC->setPen(oldPen);
}


void CGraphic::DrawMark(QPainter *pDC, int x, int y, int mode)
{
	short sx, sy;
	sx = m_xcell / 5; sy = m_ycell / 5;

	if (mode & 1) {
		pDC->moveTo(x-3-sx,y-3);
		pDC->lineTo(x-3,y-3);
		pDC->moveTo(x-3,y-3-sy);
		pDC->lineTo(x-3,y-3);

		pDC->moveTo(x-3-sx,y+3);
		pDC->lineTo(x-3,y+3);
		pDC->moveTo(x-3,y+3+sy);
		pDC->lineTo(x-3,y+3);
	}

	if (mode & 2) {
		pDC->moveTo(x+3+sx,y-3);
		pDC->lineTo(x+3,y-3);
		pDC->moveTo(x+3,y-3-sy);
		pDC->lineTo(x+3,y-3);

		pDC->moveTo(x+3+sx,y+3);
		pDC->lineTo(x+3,y+3);
		pDC->moveTo(x+3,y+3+sy);
		pDC->lineTo(x+3,y+3);
	}
}


void CGraphic::DrawPiece(QPainter *pDC, unsigned char piece, unsigned char color, short pos, bool selecting)
{
	QPoint pt;
	pt.setX((pos % 9)*m_xcell + rectBoard.left());
	pt.setY((pos / 9)*m_ycell + rectBoard.top());

	if (piece!=EMPTY) {
		int z = piece + ((color==LIGHT)? 0: 7);

		pDC->drawImage(pt, m_image[z], 0);

		if (selecting) {
			pDC->setRasterOp(Qt::XorROP);
			pDC->drawImage(pt, m_image[14], 0);
			pDC->setRasterOp(Qt::CopyROP);
		}
	}
}

void CGraphic::DrawAllPieces(QPainter *pDC, unsigned char* piece, unsigned char* color, short selectingPos)
{
	for(short i=0; i<90; i++) {
		DrawPiece(pDC, piece[i], color[i], i, i==selectingPos);
	}
}


void CGraphic::DrawBoard(QPainter *pDC, unsigned char* piece, unsigned char* color, short selectingPos)
{
	DrawGrid(pDC);
	DrawAllPieces(pDC, piece, color, selectingPos);
}

bool CGraphic::IsPtInBoard(QPoint pt)
{
	return rectBoard.contains(pt);
}


short CGraphic::GetPiecePos(QPoint pt)
{
	if (!rectBoard.contains(pt)) return -1;
	short x = (pt.x()-rectBoard.left()) / m_xcell;
	short y = (pt.y()-rectBoard.top())  / m_ycell;

	return x + y * 9;
}


QRect CGraphic::GetPieceRect(short pos)
{
	short x = XMARGIN + (pos % 9)*m_xcell;
	short y = YMARGIN + (pos / 9)*m_ycell;
	// np1501, vendor bug: a CRect takes right and bottom here, a QRect width and height
	QRect rect(x, y, x+m_xcell, y+m_ycell);
	return rect;	
}
