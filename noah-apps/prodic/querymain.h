/*
 * querymain.h: NETQueryMain, the query window of prodic (专业词典) for one
 * dictionary: the input line and the four main functions (word book, history,
 * settings, about). Typing (or Enter) opens the word list.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 0xdc); names are ours.
 */
#ifndef QUERYMAIN_H
#define QUERYMAIN_H

#include <qevent.h>
#include <nmqwidget.h>
#include "nmcommonwidget.h"

class NETWordList;

class NETQueryMain : public NMQWidget
{
    Q_OBJECT
public:
    NETQueryMain(QString path, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~NETQueryMain();

    void createTopBar();
    void createInputWidget();
    void setDefInput();
    void finalData();
    void showWordList(const QString &text);
    void showSetting();
    void showIntro();

    virtual QString GetButtonImageSrc(WindowDecorationInterface::Button b, int state) const;
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);

protected:
    bool event(QEvent *e);
    void closeEvent(QCloseEvent *e);

signals:
    void signal_close();

private slots:
    void procTextChanged(const QString &text);
    void prcoWordListClose();
    void procMainEntryClicked(E_MainfunFlag flag);
    void procSetting();
    void procReview();
    void procNewWord();
    void initData();

private:
    NMInputWidget *m_pInput;        /* +0xc8 */
    NMMainfunWidget *m_pMainfun;    /* +0xcc */
    NETWordList *m_pWordList;       /* +0xd0 */
    QString m_path;                 /* +0xd4 the dictionary file */
    bool m_bCE;                     /* +0xd8 its name ends in "ce"; never read (vendor) */
};

#endif
