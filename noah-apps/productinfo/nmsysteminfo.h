#ifndef NMSYSTEMINFO_H
#define NMSYSTEMINFO_H

#include "nmqwidget.h"

class QLabel;

// The page with the model, the versions and the serial number.
class NMSystemInfo : public NMQWidget
{
    Q_OBJECT
public:
    NMSystemInfo( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~NMSystemInfo();

    QString GetButtonImageSrc( WindowDecorationInterface::Button, int state ) const;
    void ButtonClicked( WindowDecorationInterface::Button );
    int GetButtonIntervalWidth( WindowDecorationInterface::Button );
    // RE: never called and nothing says its name; only the code is known
    QString GetButtonImageSrc( WindowDecorationInterface::Button, int state );

protected:
    void keyReleaseEvent( QKeyEvent * );

private:
    void createWidget();
    void InitParam();
    void displayContext();
    void getSoftVer();
    void getDataVer();
    void getSerialNum();

    // the names in front
    QLabel *m_typeName;
    QLabel *m_dataName;
    QLabel *m_softName;
    QLabel *m_serialName;
    QLabel *m_telName;
    QLabel *m_urlName;
    // the values
    QLabel *m_type;
    QLabel *m_data;
    QLabel *m_soft;
    QLabel *m_serial;
    QLabel *m_tel;
    QLabel *m_url;

    QString m_typeText;
    QString m_softText;
    QString m_dataText;
    QString m_serialText;
};

#endif // NMSYSTEMINFO_H
