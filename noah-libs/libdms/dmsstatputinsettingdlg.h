#ifndef DMSSTATPUTINSETTINGDLG_H
#define DMSSTATPUTINSETTINGDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "myqtable.h"
#include "nmqdialog.h"
#include <qpixmap.h>
#include <qrect.h>
#include <qstring.h>

class QColorGroup;
class QPainter;
class QWidget;

class DMSNumTableItem : public MyQTableItem
{
public:
    DMSNumTableItem(MyQTable *, MyQTableItem::EditType, const QString &, const QPixmap &);
    DMSNumTableItem(MyQTable *, MyQTableItem::EditType, const QString &);
    virtual ~DMSNumTableItem();
    virtual void paint(QPainter *, const QColorGroup &, const QRect &, bool);
    virtual QWidget *createEditor() const;

public:
    char                    m_52;
    bool                    m_53;    // only written
    int                     m_56;
    int                     m_60;
};

class DMSStatPutinSettingDlg : public NMQDialog
{
    Q_OBJECT
public:
    DMSStatPutinSettingDlg(QWidget *, const char *, bool, WFlags f = 0);
    virtual ~DMSStatPutinSettingDlg();
    void initUI();

private slots:
    void groupClicked(int);

public:
    bool                    m_210;    // only written
};

#endif
