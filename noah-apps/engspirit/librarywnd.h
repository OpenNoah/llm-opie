/*
 * librarywnd.h: the library (图书馆): the active dictionary pack's word
 * list, a search line and the word card of the clicked word. Vendor TU
 * 0x634680..0x637e40, moc TU 0x6b5520..0x6b69b8.
 */
#ifndef LIBRARYWND_H
#define LIBRARYWND_H

#include <qwidget.h>
#include <qlineedit.h>

#include "graph.h"

/* size 204 */
class LibLineEdit : public QLineEdit
{
    Q_OBJECT
public:
    LibLineEdit(QWidget *parent, const char *name)
        : QLineEdit(parent, name)
    {
    }
};

/* The word list: fills the lines of a page when it is scrolled to.
 * size 332 */
class LibraryGraphListView : public GraphListView
{
    Q_OBJECT
public:
    LibraryGraphListView(QWidget *parent = 0, const char *name = 0, WFlags f = 0)
        : GraphListView(parent, name, f)
    {
        connect(m_vbar, SIGNAL(valueChanged(int)), this, SLOT(LibrarySetStartLine(int)));
    }
    int getCountPerPage()
    {
        return m_pageLines;
    }
    void modify(const GraphListViewItem &item, int i)
    {
        m_items[i] = item;
    }

public slots:
    void LibrarySetStartLine(int line);
};

/* size 308 */
class LibraryWnd : public QWidget
{
    Q_OBJECT
public:
    LibraryWnd(QWidget *parent, const char *name);
    ~LibraryWnd();
    int GetWordId(int index);
    void SearchWord();                  /* name ours (never called) */

protected:
    void keyReleaseEvent(QKeyEvent *e);

private slots:
    void Quit();
    void Help();
    void Search();
    void SelectedWordList(GraphListViewItem *item, int row, int column);
    void wordLineEditTextChange(const QString &text);

private:
    LibLineEdit *edit;                  /* +0x9c */
    LibraryGraphListView *list;         /* +0xa0 */
    int reserved;                       /* +0xa4 */
    int found_num;                      /* +0xa8 SearchWord() */
    int found_ids[34];                  /* +0xac */
};

#endif
