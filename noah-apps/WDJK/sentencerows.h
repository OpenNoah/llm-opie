// What WDJKTextView and CListViewOpen have in common: the vendor wrote it out in both.

#ifndef SENTENCEROWS_H
#define SENTENCEROWS_H

// The heights of the rows above one row
#define H(i)     m_view[i]->contentsHeight()
#define ABOVE1   H(0)
#define ABOVE2   H(0) + H(1)
#define ABOVE3   ABOVE2 + H(2)
#define ABOVE4   ABOVE3 + H(3)
#define ABOVE5   ABOVE4 + H(4)
#define ABOVE6   ABOVE5 + H(5)
#define ABOVE7   ABOVE6 + H(6)
#define ABOVE8   ABOVE7 + H(7)
#define ABOVE9   ABOVE8 + H(8)

// Vendor bug: clears ten bytes, not ten numbers.
#ifdef __mips__
#define CLEAR_ROWS(array) memset(array, 0, ROWS)
#else
#define CLEAR_ROWS(array) memset(array, 0, sizeof(array))
#endif

// Puts the check box of a row beside its first line
#define PLACE0(size) \
    if (size == 12) \
        m_check[0]->move(QPoint(5, 3)); \
    else if (size == 16) \
        m_check[0]->move(QPoint(5, 5)); \
    else if (size == 24) \
        m_check[0]->move(QPoint(5, 8));
#define PLACE(row, above, size) \
    if (size == 12) \
        m_check[row]->move(QPoint(5, above + 3)); \
    else if (size == 16) \
        m_check[row]->move(QPoint(5, above + 5)); \
    else if (size == 24) \
        m_check[row]->move(QPoint(5, above + 8));

#ifdef NOAH_HOST_RESIZE
// The rows as wide as the window
#define FIT_ROWS() \
    { \
        /* the views, for their layouts set the sizes of the widgets around */ \
        QWidget *right = m_view[0]->parentWidget(); \
        QWidget *all = right->parentWidget(); \
        for (int i = 0; i < ROWS; i++) \
            m_view[i]->setFixedWidth(width() - 39); \
        right->layout()->activate(); \
        all->setFixedWidth(width() - 20); \
        all->layout()->activate(); \
        setTextviewFont(); \
    }
#endif

// Puts the text of a row into its view
#define SHOW_ROW(row, place, text, hide_row) \
    if (text == "") { \
        hide_row \
    } else { \
        QFont font(m_view[row]->font()); \
        int size = font.pointSize(); \
        m_view[row]->setText(text); \
        place \
        m_check[row]->show(); \
        m_check[row]->setChecked(FALSE); \
    }

// The title bar is drawn again.
#define REPAINT_TITLE() \
    QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), FALSE))

// Collects the sentences ticked in m_text: "sentence\ttranslation<br>" each.
#define NEW_TEXT() \
    if (m_text) { \
        delete[] m_text; \
        m_text = 0; \
    } \
    m_text = new char[m_size + 1]; \
    memset(m_text, 0, m_size + 1);
#define COLLECT_TICKED(pages) \
    NEW_TEXT() \
    pthread_mutex_lock(&recmutex); \
    VTSentence *page = pages[m_page]; \
    for (unsigned long i = 0; i < page->size(); i++) { \
        char *translation = (*page)[i].translation; \
        char *sentence = (*page)[i].sentence; \
        if (m_check[i]->isChecked()) { \
            strcat(m_text, sentence); \
            strcat(m_text, "\t"); \
            strcat(m_text, translation); \
            strcat(m_text, "<br>"); \
        } \
    } \
    pthread_mutex_unlock(&recmutex);

#endif // SENTENCEROWS_H
