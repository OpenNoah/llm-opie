// Chess.h: interface for the CChess class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_CHESS_H__E7E3D081_56C5_11D4_BF28_0000E88303D2__INCLUDED_)
#define AFX_CHESS_H__E7E3D081_56C5_11D4_BF28_0000E88303D2__INCLUDED_

class CChess  
{
public:
	CChess();
	virtual ~CChess();

	unsigned char piece[90], color[90];

};

#endif // !defined(AFX_CHESS_H__E7E3D081_56C5_11D4_BF28_0000E88303D2__INCLUDED_)
