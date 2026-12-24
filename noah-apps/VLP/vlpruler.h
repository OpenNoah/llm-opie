#ifndef VLPRULER_H
#define VLPRULER_H

/* VLPRuler: 刻度尺, a ruler, level or upright (vendor 0x4D4890..0x4D56FC). */

#include "vlputensil.h"

class VLPRuler : public VLPUtensil
{
public:
    enum RULER_STATUS { RS_LEVEL = 0, RS_UPRIGHT };     /* names ours */

    RULER_STATUS getStatus() const { return m_status; }     /* name ours */

    VLPRuler(int x, int y);
    virtual ~VLPRuler();

    virtual void saveDataToStringList(QStringList& list);
    virtual void readDataFromStringList(QStringList& list, int& n);
    virtual void readDataOK();

    void setStatus(RULER_STATUS status);
    void changeStatus();

    static int s_iNum;

protected:
    RULER_STATUS m_status;      /* +48 */
};

#endif /* VLPRULER_H */
