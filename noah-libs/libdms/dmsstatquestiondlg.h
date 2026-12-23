#ifndef DMSSTATQUESTIONDLG_H
#define DMSSTATQUESTIONDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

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
    int                     m_220;
    int                     m_224;
    int                     m_228;
    int                     m_232;
    QString                 m_236;
    QString                 m_240;
    int                     m_244;
    int                     m_248;
    int                     m_252;
    int                     m_256;
    QString                 m_260;
    QString                 m_264;
    int                     m_268;
    bool                    m_272;
};

#endif
