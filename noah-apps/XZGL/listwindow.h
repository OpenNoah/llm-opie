/*
 * listwindow.h: CListWindow, a window of 写作攻略: a catalogue, an article or a
 * picture, whichever stands at the offset in the data file.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 252); member names are ours.
 */
#ifndef LISTWINDOW_H
#define LISTWINDOW_H

#include <stdio.h>
#include <qlistview.h>
#include <nmqdialog.h>
#include "nmqtextview.h"
#include "autoscreen.h"

class QVBoxLayout;
class CListView;
class CReadBin;
class XZGLTextBrowser;

/* An entry of a catalogue in the data file. */
struct ECatalog
{
    int title;                      /* offset of the title */
    int data;                       /* offset of the catalogue or article */
};

class CCatalogListItem : public QListViewItem
{
public:
    CCatalogListItem(CReadBin *bin, int offset, QString title, QListView *parent);

    int offset() const { return m_offset; }

private:
    int m_offset;                   /* +36 */
    CReadBin *m_bin;                /* +40 */
};

class CListWindow : public NMQDialog, public TTSPlayer
{
    Q_OBJECT
public:
    CListWindow(CReadBin *bin, int offset, QWidget *parent = 0, const char *name = 0,
                bool main = FALSE, WFlags f = 0);
    ~CListWindow();

    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);
    virtual void playTTS(QString text, bool b);

public slots:
    void slot_open(QListViewItem *item);

signals:
    void WillClose();

protected:
    void showEvent(QShowEvent *e);
    void closeEvent(QCloseEvent *e);
    void keyPressEvent(QKeyEvent *e);

private slots:
    void ChildClose();

private:
    void initUI();
    void loadData();
    void readData(FILE *fp, int offset, char **text, int *len);
    void JustText(char **text, int len);
    void setTextviewFont();
    void CreateTTSHandle();
    void soundTTS(QString text, bool b);
    void procTTS();
    void tts(const char *text);

    char *m_plainText;              /* +216 the article without its tags; never read (vendor) */
    unsigned char m_fontSize;       /* +220 0: small, 1: medium, 2: large */
    XZGLTextBrowser *m_view;        /* +224 */
    QVBoxLayout *m_layout;          /* +228 */
    CListView *m_list;              /* +232 */
    CReadBin *m_bin;                /* +236 */
    int m_offset;                   /* +240 */
    bool m_main;                    /* +244 never read (vendor) */
    bool m_busy;                    /* +245 in ButtonClicked */
    AutoScreen *m_autoScreen;       /* +248 */
};

#endif
