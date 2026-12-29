// The sentences found, ten to a page: tick them, hear them, make exercises of them, put them into a favourite.

#ifndef WDJKTEXTVIEW_H
#define WDJKTEXTVIEW_H

#include <nmqdialog.h>
#include <qcheckbox.h>
#include <qframe.h>
#include <qlabel.h>
#include <qscrollview.h>
#include "tts.h"
#include "mytextview.h"

class NK2SkinButton;
class CListMainView;

#define ROWS 10                         // sentences on a page

class WDJKTextView : public NMQDialog
{
    Q_OBJECT
public:
    WDJKTextView(const char *keyword, QWidget *parent = 0, const char *name = 0);
    ~WDJKTextView();
    QImage GetButtonImage(WindowDecorationInterface::Button button, int state) const;
    void ButtonClicked(WindowDecorationInterface::Button button);
    QString GetButtonTip(WindowDecorationInterface::Button button);
    void setKeyWord(const char *keyword);
    void getShowText();
    void getFreshHeight();
    void getResetStatusButton();
    void stopTTSthread();
    void TTSSentence(const char *text);

    unsigned long  m_page;
    CListMainView *m_listMainView;
    QCheckBox     *m_check[ROWS];
    myTextView    *m_view[ROWS];
    QScrollView   *m_scroll;
    QWidget       *m_unused1;
    QLabel        *m_label;             // "n sentences, page/pages"
    QWidget       *m_unused2;
    NK2SkinButton *m_prev;
    NK2SkinButton *m_next;
    int            m_unused3[3];
    QFrame        *m_statusBar;
    QString        m_keyword;
    unsigned char  m_font;              // 0: 12, 1: 16, 2: 24 points
    bool           m_allSelected;
    bool           m_anySelected;
    int            m_checked[ROWS];
    unsigned int   m_size;              // bytes needed for the text of the page
    TTSParam       m_param;
    bool           m_playing;
    bool           m_stop;
    char          *m_text;              // the sentences ticked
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
    void showText();
    void setTextviewFont();
    void setTTSConfig();
    void CreateTTSHandle();
    void CreateTTSThread();
    char *JustText(const char *text);
    QString makeupText(unsigned long number, const QString &text, const char *keyword);
    QString makeupFonttext(const QString &text, const char *keyword);
    QString markupOneWord(const QString &text, char *word);
};

#endif // WDJKTEXTVIEW_H
