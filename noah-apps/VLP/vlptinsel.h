#ifndef VLPTINSEL_H
#define VLPTINSEL_H

/* VLPTinsel: 锡箔, a tinfoil, crumpled or pressed flat (vendor
 * 0x523B10..0x524FD8). 64 bytes. */

#include "vlputensil.h"

class VLPTinsel : public VLPUtensil
{
public:
    enum TINSEL_STATUS { TS_ROUND = 0, TS_FLAT };       /* names ours */

    VLPTinsel(int x, int y);
    virtual ~VLPTinsel();

    virtual double weight() { return m_dbWeight; }
    virtual double volume();
    virtual void saveDataToStringList(QStringList& list);
    virtual void readDataFromStringList(QStringList& list, int& n);
    virtual void readDataOK();

    void setWeight(double w);
    void setStatus(TINSEL_STATUS status);

    TINSEL_STATUS getStatus() const { return m_status; }    /* name ours */

    static int s_iNum;

protected:
    TINSEL_STATUS m_status;     /* +48 */
    double        m_dbWeight;   /* +56 in grams */
};

#endif /* VLPTINSEL_H */
