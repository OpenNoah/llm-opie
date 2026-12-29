// The sentences of a favourite: tick them, hear them, make exercises of them, delete them.

#ifndef CLISTVIEWOPEN_H
#define CLISTVIEWOPEN_H

#include <nmqdialog.h>
#include <qcheckbox.h>
#include <qframe.h>
#include <qlabel.h>
#include <qscrollview.h>
#include "tts.h"
#include "mytextview.h"

class NK2SkinButton;
class CListView;

#define ROWS 10                         // sentences on a page

class CListViewOpen : public NMQDialog
{
    Q_OBJECT
public:
    CListViewOpen(char *keyword, CListView *list, QWidget *parent = 0, const char *name = 0);
    ~CListViewOpen();
    QImage GetButtonImage(WindowDecorationInterface::Button button, int state) const;
    void ButtonClicked(WindowDecorationInterface::Button button);
    QString GetButtonTip(WindowDecorationInterface::Button button);
    void stopTTSthread();
    void TTSSentence(const char *text);

    QCheckBox     *m_check[ROWS];
    myTextView    *m_view[ROWS];
    QScrollView   *m_scroll;
    QWidget       *m_unused1;
    CListView     *m_list;              // the current item is the favourite
    QLabel        *m_label;             // "n sentences, page/pages"
    QWidget       *m_unused2;
    NK2SkinButton *m_prev;
    NK2SkinButton *m_next;
    int            m_unused3[3];
    QFrame        *m_statusBar;
    char          *m_keyword;           // always ""
    unsigned char  m_font;              // 0: 12, 1: 16, 2: 24 points
    unsigned long  m_page;
    bool           m_allSelected;
    bool           m_anySelected;
    int            m_checked[ROWS];
    unsigned int   m_size;              // bytes needed for the text of the page
    TTSParam       m_param;
    bool           m_playing;
    bool           m_stop;
    char          *m_text;              // the sentences ticked
signals:
    void ChildDlgClose();
protected:
    void keyPressEvent(QKeyEvent *e);
    void resizeEvent(QResizeEvent *e);
    void closeEvent(QCloseEvent *e);
    void showEvent(QShowEvent *e);
private slots:
    void handleTextSelected(const QString &, const QRect &, const QPoint &);
    void WillPageUP();
    void WillPageDown();
    void stopTTS();
    void freshHeight();
    void status();
private:
    void initUI();
    void initStatusBar();
    void resetStatusButton();
    void parse(QString &sentences);
    void updateSentence();
    void showText();
    void setTextviewFont();
    void setTTSConfig();
    void CreateTTSHandle();
    void CreateTTSThread();
    char *JustText(const char *text);
    QString makeupText(unsigned long number, const QString &text, char *keyword);
    QString makeupFonttext(const QString &text, char *keyword);
    QString markupOneWord(const QString &text, char *word);
};

#endif // CLISTVIEWOPEN_H
