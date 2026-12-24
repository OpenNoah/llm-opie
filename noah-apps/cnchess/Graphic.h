// Graphic.h: interface for the CGraphic class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_GRAPHIC_H__E1C15405_7C39_11D3_AD7D_86423DEC8E76__INCLUDED_)
#define AFX_GRAPHIC_H__E1C15405_7C39_11D3_AD7D_86423DEC8E76__INCLUDED_


#include <qimage.h>
#include <qpainter.h>
#include <qrect.h>

#define XMARGIN		3
#define YMARGIN		3

class CGraphic  
{
private:
	QImage		m_image[15];
	short		m_xcell, m_ycell;
	QRect		rectBoard;

public:
	QRect GetPieceRect(short pos);
	short GetPiecePos(QPoint pt);
	bool IsPtInBoard(QPoint pt);
	CGraphic();
	virtual ~CGraphic();

	void InitGraphic();
	void DrawMark(QPainter *pDC, int x, int y, int mode);
	void DrawGrid(QPainter *pDC);
	void DrawPiece(QPainter *pDC, unsigned char piece, unsigned char color, short pos, bool selecting);
	void DrawAllPieces(QPainter *pDC, unsigned char* piece, unsigned char* color, short selectingPos);
	void DrawBoard(QPainter *pDC, unsigned char* piece, unsigned char* color, short selectingPos);
};


extern CGraphic graphic;

#endif // !defined(AFX_GRAPHIC_H__E1C15405_7C39_11D3_AD7D_86423DEC8E76__INCLUDED_)
