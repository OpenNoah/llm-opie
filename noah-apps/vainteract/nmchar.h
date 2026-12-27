#ifndef NMCHAR_H
#define NMCHAR_H

class QPainter;
class QRect;

int NM_DrawCustomChar(QPainter *dc, int x, int y, unsigned int ch, int type);
void NM_RowTextOut(QPainter *dc, const QRect &rect, const char *text);

#endif
