/*
 * udadd.h: UDAdd, the window of userdic to add or change a word: word,
 * phonetics (with an on-screen keyboard) and explanation.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 264); names are ours.
 */
#ifndef UDADD_H
#define UDADD_H

#include <nmqwidget.h>

class QLabel;
class QLineEdit;
class QPushButton;
class QScrollView;
class QVBoxLayout;
class QMultiLineEdit;
class NMPhoneDsp;
class NMPhoneticInput;
struct UsrWord;

class UDAdd : public NMQWidget
{
    Q_OBJECT
public:
    UDAdd(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~UDAdd();

    void setDefInputMethods(unsigned short methods, unsigned short current);
    void proSave();
    void proClearAllText();
    void proPageUp();
    void proPageDown();
    QString proChangePhonetic(const char *phonetics);

    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);
    virtual void ButtonClicked(WindowDecorationInterface::Button b);

signals:
    void setRefershMsg();               /* the vendor's spelling */

protected:
    bool event(QEvent *e);
    void showEvent(QShowEvent *e);
    void closeEvent(QCloseEvent *e);
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *e);
#endif

public:
    int m_edit;                         /* +0xc8 1: change word g_UD_dwWordIndex, 0: add */
private:
    QLabel *m_pWordLabel;               /* +0xcc */
    QLabel *m_pPhoneticLabel;           /* +0xd0 */
    QLabel *m_pTextLabel;               /* +0xd4 */
    QLineEdit *m_pWord;                 /* +0xd8 */
    NMPhoneticInput *m_pPhonetic;       /* +0xdc */
    NMPhoneDsp *m_pKeyboard;            /* +0xe0 */
    QMultiLineEdit *m_pText;            /* +0xe4 */
    QScrollView *m_pScroll;             /* +0xe8 */
    QWidget *m_pBox;                    /* +0xec */
    QPushButton *m_pUnused[3];          /* +0xf0 always 0; their type is not known */
    QVBoxLayout *m_pLayout;             /* +0xfc */
    UsrWord *m_pUsrWord;                /* +0x100 */
    bool m_bReady;                      /* +0x104 the constructor is done */
    bool m_bSaving;                     /* +0x105 in proSave: closeEvent doesn't ask */
#ifdef NOAH_HOST_PORT
    int modify(unsigned short *index);
    char m_oldWord[128];                /* the word that is changed */
#endif
#ifdef NOAH_HOST_RESIZE
    class NoahPage *m_pPage;
#endif
};

#endif
