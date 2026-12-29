#ifndef DMSHIDENAMEDLG_H
#define DMSHIDENAMEDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmscolors.h"
#include "dmsnames.h"
#include "nmqdialog.h"
#include <qcanvas.h>
#include <qstring.h>
#include <qvaluelist.h>

class QCanvasItem;
class QCanvasItemList;
class QCheckBox;
class QGroupBox;
class QCheckListItem;
class QListView;
class QPushButton;
class QWidget;

class DMSHideNameDlg : public NMQDialog
{
    Q_OBJECT
public:
    DMSHideNameDlg(QCanvasItemList, int, QWidget *parent = 0, const char *name = 0);
    virtual ~DMSHideNameDlg();
    void initUI(QCanvasItemList);
    int InsertItemObj(int, int, bool);
    void SetTitleClicked(int, QValueListIterator<QCanvasItem*>, bool);
    int GetAttrValue(QValueListIterator<QCanvasItem*>);
    QString GetAttrName(QValueListIterator<QCanvasItem*>, int);
    bool GetCheckHide(QValueListIterator<QCanvasItem*>, int);

public slots:
    void enterBtnClicked();
    void SetAllClicked();

public:
    int                     m_212;    // not seen in use
    QValueListIterator<QCanvasItem *> m_216;
    QGroupBox *             m_220;
    QListView *             m_224;
    QPushButton *           m_228;
    QPushButton *           m_232;
    QCheckBox *             m_236;
    bool                    m_240;    // only written
    int                     m_244;
    int                     m_248;
    int                     m_252;
    int                     m_256;
    int                     m_260;
    QCanvasItemList         m_264;
    QValueList<QCheckListItem *> m_268;
    QValueListIterator<QCheckListItem *> m_272;
};

#endif
