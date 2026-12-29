#ifndef DMSSTATQUESTIONDLG_H
#define DMSSTATQUESTIONDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmscolortable.h"
#include "dmsnames.h"
#include "dmstypes.h"
#include "nmqdialog.h"
#include <qstring.h>

class QCloseEvent;
class QEvent;
class QGridLayout;
class QMultiLineEdit;
class QObject;
class QWidget;

class DMSStatQuestiondlg : public NMQDialog
{
    Q_OBJECT
public:
    DMSStatQuestiondlg(QWidget *parent = 0, const char *name = 0);
    virtual ~DMSStatQuestiondlg();
    virtual QImage GetButtonImage(WindowDecorationInterface::Button, int) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button);
    virtual QString GetButtonTip(WindowDecorationInterface::Button);
    virtual bool eventFilter(QObject *, QEvent *);
    virtual void closeEvent(QCloseEvent *);
    void Help();
    void FileSave();
    void Refresh();
    void initUI();

public:
    QGridLayout *           m_212;
    QMultiLineEdit *        m_216;
    tag_StatShow            m_220;
    bool                    m_272;
};

#endif
