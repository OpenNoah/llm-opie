#ifndef DMSNAMEPOSDLG_H
#define DMSNAMEPOSDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "nmqdialog.h"
#include <qlist.h>

class DMSBaseAttribute;
class QCanvasItem;
class QListBox;
class QPushButton;
class QWidget;

class DMSNamePosDlg : public NMQDialog
{
    Q_OBJECT
public:
    DMSNamePosDlg(QWidget *parent = 0, const char *name = 0);
    virtual ~DMSNamePosDlg();
    void displayDLG();
    void initUI();
    void setItems(QList<QCanvasItem> items) { m_216 = items; }     // inline in the vendor's header, name ours

private slots:
    void clickedOKBt();

public:
    QListBox *              m_212;
    QList<QCanvasItem>      m_216;
    DMSBaseAttribute *      m_248;
    QPushButton *           m_252;
    QPushButton *           m_256;
};

#endif
