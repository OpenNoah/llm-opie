#ifndef VLONOTE_H
#define VLONOTE_H

/* VLONote: the 注释 (note) utensil (vendor TU 0x4EE080..0x4F1020). Lines
 * of text centred on m_point1; selected, it shows a red frame.
 *
 * Object layout (136 B; VLOUtensil ends at +132):
 *   +132 QStringList m_textList */

#include "vloutensil.h"
#include <qstringlist.h>

class VLONote : public VLOUtensil
{
public:
    VLONote(int x, int y);
    ~VLONote();

    void drawControlPoints(QPainter& p);
    void setTextList(const QStringList& list);
    QStringList getTextList() const { return m_textList; }     /* by value; name ours */
    void redraw();
    void saveDataToStringList(QStringList& list);
    void readDataFromStringList(QStringList& list, int& n);

    static int s_iNum;

    QStringList m_textList;     /* +132 */
};

#endif /* VLONOTE_H */
