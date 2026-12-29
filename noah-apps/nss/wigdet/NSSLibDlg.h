#ifndef NSSLIBDLG_H
#define NSSLIBDLG_H

#include <iostream>
#include <vector>
#include <qdatetime.h>
#include <qlist.h>
#include <qstring.h>
#include "NSSChapterBtn.h"
#include "NSSQDialog.h"
#include "NSSTester.h"

class NSSDriver;
class QTimer;

// The table of contents of a package: chapters that open and close, with their lessons.
class NSSLibDlg : public NSSQDialog
{
    Q_OBJECT
public:
    NSSLibDlg( QString file, QWidget *parent = 0, const char *name = 0, int subject = 0 );
    ~NSSLibDlg();

protected:
    virtual bool eventFilter( QObject *o, QEvent *e );

private slots:
    void closeDlg();
    void chapterBtnClicked();
    void changeBook();
    void sectionBtnClicked();
    void JifenFun();
    void enterClicked();

private:
    void initUI();
    void initChapter();
    QString handleCaptionText( QString text, int width );
    void addCalendarContent( QString type, QString text );
    void addIntegral( int minutes, int integral );
    void interOtherUI( int sign, int reserved );
    void sectionBtnHandle( int index, NSSSectionBtn *button );
    bool chapterBtnHandle( int index, NSSChapterBtn *button );

    QWidget              *m_pContent;
    QList<NSSChapterBtn>  m_chapters;
    QList<NSSSectionBtn>  m_sections;
    QList<QString>        m_chapterNames;
    std::vector<QString>  m_sectionNames;
    std::vector<int>      m_sectionCounts;  // of each chapter
    std::vector<int>      m_opened;         // of each chapter
    bool                  m_reserved;
    NSSDriver            *m_pDriver;
    QString               m_file;
    QString               m_desktop;        // the program that was started
    QTime                 m_time;
    QTimer               *m_pTimer;
    int                   m_chapter;
    int                   m_section;
    int                   m_button;
    bool                  m_bBusy;
    int                   m_subject;
    QString               m_kind;
    QString               m_key;
    QString               m_text;
    int                   m_bookId;
    NSSExerciseResult     m_result;
    int                   m_id;             // of the subject on the main window
};

#endif
