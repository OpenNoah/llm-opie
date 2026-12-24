#ifndef NMSTORAGEINFO_H
#define NMSTORAGEINFO_H

#include "nmqwidget.h"

class QPainter;

// The page with the sizes of the disk and of the card.
class NMStorageInfo : public NMQWidget
{
    Q_OBJECT
public:
    NMStorageInfo( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~NMStorageInfo();

protected:
    void paintEvent( QPaintEvent * );

private:
    void initData();
    void paintContent( QPainter & );

    // in bytes
    double m_total;
    double m_system;
    double m_userTotal;
    double m_userFree;
    double m_cardTotal;
    double m_cardFree;
};

#endif // NMSTORAGEINFO_H
