#ifndef VLPNOTE_H
#define VLPNOTE_H

/* VLPNote: 注释, some lines of text (vendor 0x516720..0x519B70). 60 bytes. */

#include "vlputensil.h"

class VLPNote : public VLPUtensil
{
public:
    VLPNote(int x, int y);
    virtual ~VLPNote();

    virtual void attrChanged();
    virtual void saveDataToStringList(QStringList& list);
    virtual void readDataFromStringList(QStringList& list, int& n);
    virtual void readDataOK();

    void setTextList(const QStringList& list);
    void setColor(const QColor& c);

    /* Inline getters (names ours). */
    QStringList getTextList() const { return m_textList; }
    QColor      getColor() const { return m_color; }

    static int s_iNum;

protected:
    QStringList m_textList; /* +48 */
    QColor      m_color;    /* +52 */
};

#endif /* VLPNOTE_H */
