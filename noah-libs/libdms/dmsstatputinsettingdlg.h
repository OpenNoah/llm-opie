#ifndef DMSSTATPUTINSETTINGDLG_H
#define DMSSTATPUTINSETTINGDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmstypes.h"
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
    // inline in the vendor's header, names ours
    tag_ComputeRect computeType() { return m_52; }
    void setComputeType(tag_ComputeRect type) { m_52 = type; }

public:
    tag_ComputeRect         m_52;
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
    char                    m_210;    // only written
};

#endif
