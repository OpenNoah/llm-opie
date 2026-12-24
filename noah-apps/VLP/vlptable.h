#ifndef VLPTABLE_H
#define VLPTABLE_H

/* VLPTable: 小桌, a small table that stands on a foam; upright it presses with
 * its feet, upended with its top (vendor 0x521A10..0x523B10). 84 bytes. */

#include "vlputensil.h"
#include <qlist.h>

/* Its feet in the picture and its width, in pixels, and its weight in
 * grams. */
extern const int    TABLE_FOOT1_STARTX;
extern const int    TABLE_FOOT1_ENDX;
extern const int    TABLE_FOOT2_STARTX;
extern const int    TABLE_FOOT2_ENDX;
extern const int    TABLE_WIDTH;
extern const double TABLE_NET_WEIGHT;

class VLPTable : public VLPUtensil
{
public:
    enum TABLE_STATUS { TS_UPRIGHT = 0, TS_UPEND };     /* names ours */

    VLPTable(int x, int y);
    virtual ~VLPTable();

    virtual void someUtensilWillBeRemoved(VLPUtensil* u);
    virtual long tryToLinkSomeUtensil(VLPUtensil* u);
    virtual void linkUtensilChanged();
    virtual double weight();
    virtual void saveDataToStringList(QStringList& list);
    virtual void readDataFromStringList(QStringList& list, int& n);
    virtual void resetLinkPointer(long clear);
    virtual void readDataOK();
    virtual void positionChanged(int dx, int dy);

    void setStatus(TABLE_STATUS status);
    void resetLinkPosition(VLPUtensil* u);

    TABLE_STATUS getStatus() const { return m_status; }     /* name ours */

    static int s_iNum;

protected:
    TABLE_STATUS      m_status;     /* +48 */
    QList<VLPUtensil> m_poiseList;  /* +52 the weights on it (ids while loading) */
};

#endif /* VLPTABLE_H */
