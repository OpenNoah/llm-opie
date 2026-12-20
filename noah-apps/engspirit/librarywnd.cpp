/*
 * librarywnd.cpp: LibraryWnd (vendor TU 0x634680..0x637e40). Function
 * order follows the vendor's addresses.
 *
 * Vendor quirks kept:
 * - Help() connects the help window's destroyed() to a slot HelpExit()
 *   that LibraryWnd does not have (the connect fails at run time).
 * - SelectedWordList() never deletes the WordQueue nor the WordCardWnd.
 * - The constructor fills only the first 10 lines with words; the others
 *   get the item of line 10 again (the page is refilled when scrolled).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qtextcodec.h>
#include <qpixmap.h>
#include <qcolor.h>
#include <qtimer.h>
#include <qpe/qcopenvelope_qws.h>
#include <qcopchannel_qws.h>

#include "librarywnd.h"
#include "mybutton.h"
#include "wordqueue.h"
#include "nsrfile.h"
#include "wqwindows.h"
#include "startwin.h"
#include "prov_u33to39.h"

/* Index just past the last '/' of the first len bytes of path (name
 * ours). */
static int file_name_offset(const char *path, int len)
{
    int i = 0;
    int pos = 0;
    for (i = 0; i < len; i++)
        if (path[i] == '/')
            pos = i;
    return pos + 1;
}

void LibraryWnd::Quit()
{
    delete this;
}

int LibraryWnd::GetWordId(int index)
{
    return GetAZIndexByID(index);
}

void LibraryGraphListView::LibrarySetStartLine(int line)
{
    int n = getCountPerPage();
    int start = line;
    GraphListViewItem item(1);
    QTextCodec *codec = QTextCodec::codecForName("GBK");
    for (int i = start; i < start + n; i++) {
        int id = GetAZIndexByID(i);
        char *path = GetPathNameByID(id);
        char *word = GetMainWordById(id);
        int off = file_name_offset(path, strlen(path));
        char buf[512];
        sprintf(buf, "%s: %s", word, path + off);
        item.fill(0, codec->toUnicode(buf));
        modify(item, i);
    }
    update();
    setStartLine(start);
    setFocusIndex(start);
}

void LibraryWnd::wordLineEditTextChange(const QString &text)
{
    if (!edit->text().isEmpty()) {
        QString s = text.stripWhiteSpace();
        char *key = (char *)s.ascii();
        QTextCodec *codec = QTextCodec::codecForName("GBK");
        int first = FindFirstIDOfWord(key);
        int az = GetAZIndexByID(first);
        int n = list->getCountPerPage();
        GraphListViewItem item(1);
        for (int i = first; i < first + n; i++) {
            int id = GetAZIndexByID(i);
            char *path = GetPathNameByID(id);
            if (path != NULL) {
                char *word = GetMainWordById(id);
                int off = file_name_offset(path, strlen(path));
                char buf[512];
                sprintf(buf, "%s: %s", word, path + off);
                item.fill(0, codec->toUnicode(buf));
                list->modify(item, i);
            }
        }
        list->setStartLine(first);
        list->setFocusIndex(first);
        list->update();
    }
}

void LibraryWnd::SelectedWordList(GraphListViewItem *item, int row, int column)
{
    printf("\n index %d , column  %d \n", row, column);
    WordQueue *q = new WordQueue;
    q->allocWordsMem(5);
    int id = GetWordId(row);
    q->appendId(id);
    WordCardWnd *card = new WordCardWnd(q, 0, 0, 0, 0x11);
    card->exec();
}

void LibraryWnd::Search()
{
    QCopChannel::send("QPE/TaskBar", "showInputMethod()");
}

void LibraryWnd::Help()
{
    T_help *help = help_show2("[图书馆]");
    /* Vendor quirk: LibraryWnd has no slot HelpExit() */
    connect(help, SIGNAL(destroyed()), this, SLOT(HelpExit()));
}

void LibraryWnd::SearchWord()
{
    QString s = edit->text().stripWhiteSpace();
    char *key = (char *)s.ascii();
    found_num = FindWord(key, found_ids);
    list->clear();
    QTextCodec *codec = QTextCodec::codecForName("GBK");
    GraphListViewItem item(1);
    for (int i = 0; i < found_num; i++) {
        char *path = GetPathNameByID(found_ids[i]);
        printf("\n ************* pathName %s  *****************\n", path);
        int off = file_name_offset(path, strlen(path));
        char buf[512];
        sprintf(buf, "%s: %s", key, path + off);
        item.fill(0, codec->toUnicode(buf));
        list->append(item);
        free(path);
    }
    list->update();
}

LibraryWnd::~LibraryWnd()
{
    if (list != NULL)
        delete list;
    if (edit != NULL)
        delete edit;
}

LibraryWnd::LibraryWnd(QWidget *parent, const char *name)
    : QWidget(parent, name)
{
    setCaption(tr("main window"));
    QWidget::setGeometry(0, 0, 320, 240);
    QPixmap bg(QString("/mnt/Data/pe/icons/library/lib_win_back.png"));
    QWidget::setBackgroundPixmap(bg);

    myButton *btn = new myButton(this, 0, 217, 13, 25, 25,
                                 "/mnt/Data/pe/icons/library/search_up.png",
                                 "/mnt/Data/pe/icons/library/search_down.png", 0, 64, 0, true);
    int i;
    connect(btn, SIGNAL(clicked()), this, SLOT(Search()));
    btn->setFocusPolicy(NoFocus);
    btn = new myButton(this, 0, 252, 13, 25, 25,
                       "/mnt/Data/pe/icons/library/help_up.png",
                       "/mnt/Data/pe/icons/library/help_down.png", 0, 64, 0, true);
    connect(btn, SIGNAL(clicked()), this, SLOT(Help()));
    btn->setFocusPolicy(NoFocus);
    btn = new myButton(this, 0, 283, 13, 25, 25,
                       "/mnt/Data/pe/icons/library/close_up.png",
                       "/mnt/Data/pe/icons/library/close_down.png", 0, 64, 0, true);
    connect(btn, SIGNAL(clicked()), this, SLOT(Quit()));
    btn->setFocusPolicy(NoFocus);

    edit = new LibLineEdit(this, 0);
    edit->setGeometry(15, 14, 200, 30);
    edit->setMaxLength(20);
    connect(edit, SIGNAL(textChanged ( const QString & )),
            this, SLOT(wordLineEditTextChange(const QString &)));
    edit->setDefInputMethods(17, 0);

    list = new LibraryGraphListView(this, 0, 0);
    list->setGeometry(14, 51, 293, 167);
    list->setListBackgroundPixmap(bg, 14, 51, 293, 167);
    list->setGeometry(14, 51, 293, 167);
    list->setListBackgroundPixmap(bg, 14, 51, 293, 167);
    connect(list, SIGNAL(clicked(GraphListViewItem* , int , int )),
            this, SLOT(SelectedWordList(GraphListViewItem* , int , int )));
    QPixmap slider(QString("/mnt/Data/pe/icons/library/scrollBar_slider.png"));
    list->setColumnWidth(0, 293);
    list->setVbarGeometry(273, 0, 20, 170);
    list->setVBarArrowPixmap(&bg, 287, 51, 20, 20, &bg, 287, 200, 20, 21);
    list->setVBarTrackPixmap(bg, 287, 51, 20, 167);
    list->setVBarSliderPixmap(slider, 0, 0, -1, -1);
    list->setForeColor(QColor(207, 93, 0));
    list->setHiForeColor(QColor(255, 255, 255));
    list->setHiBackColor(QColor(207, 93, 0));
    list->setLineHeight(20);
    list->setLineMargin(5, 0);
    list->setListMargin(1, 1);

    QTextCodec *codec = QTextCodec::codecForName("GBK");
    GraphListViewItem item(1);
    QWidget::show();
    NsrFile *nsr = get_nsrhandle();
    if (!nsr->activeDefaultLib(true)) {
        QWidget::hide();
        QTimer::singleShot(0, this, SLOT(Quit()));
        return;
    }
    int num = GetMainLibIndexLen();
    int first_page = 10;
    for (i = 0; i < num; i++) {
        char buf[512];
        if (i < first_page) {
            int id = GetAZIndexByID(i);
            char *path = GetPathNameByID(id);
            char *word = GetMainWordById(id);
            int off = file_name_offset(path, strlen(path));
            sprintf(buf, "%s: %s", word, path + off);
            item.fill(0, codec->toUnicode(buf));
            list->append(item);
        } else {
            strcpy(buf, " ");
            list->append(item);
        }
    }
    list->update();
    list->setFocusIndex(0);
    setFocusPolicy(StrongFocus);
    setFocus();
}

void LibraryWnd::keyReleaseEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Escape:
        QTimer::singleShot(0, this, SLOT(Quit()));
        break;
    case Key_Up:
        list->subLine();
        break;
    case Key_Down:
        list->addLine();
        break;
    }
}
