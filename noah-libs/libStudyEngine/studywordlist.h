/*
 * studywordlist.h: StudyWordList, the window with the attributes of an entry of
 * the 诺亚词霸 dictionary (236 bytes); it opens the other windows. The class
 * follows the library's symbols, vtable and metaobject; the member and
 * parameter names are ours.
 *
 * Library-private: the apps use studyengine.h, which declares only the
 * constructor. The full class there changes gcc 4.1's code in newstandard and
 * lmdd_dict (notes 21, "Declaration-count effect"). The two cannot be included
 * together.
 */
#ifndef STUDYWORDLIST_H
#define STUDYWORDLIST_H

#include <nmqwidget.h>

class QLabel;
class QTextView;
class QListBoxItem;
class StudyListBox;

class StudyWordList : public NMQWidget
{
    Q_OBJECT
public:
    /* index: the entry's index in the open CB* file. hasTaskBar is not used. */
    StudyWordList(QString word, unsigned int index, QWidget *parent = 0,
                  const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~StudyWordList();

    /* Title-bar buttons 4 (next attribute) and 5 (previous attribute). */
    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);

    void getDataAndDsp(const QString &word);
    void displayWordList();
    void displayWordContent(unsigned int index);
    QString parseString(const QString s, const QChar mark);
    QString parseExamString(QString s);
    void nextWord();
    void prevWord();

public slots:
    void CurrentIndexChanged();
    void procSelected(int index);
    void procSelectionChanged();
    void procPressed(QListBoxItem *item);
    bool isFisrtAttrFlag() const;
    bool isLastAttrFlag() const;

protected:
    virtual void keyPressEvent(QKeyEvent *e);

private:
    QLabel *m_label;                /* +0xc8 */
    StudyListBox *m_list;           /* +0xcc */
    QTextView *m_view;              /* +0xd0 */
    QString m_content;              /* +0xd4 */
    QString m_title;                /* +0xd8 */
    int m_count;                    /* +0xdc number of attributes the entry has */
    QKeyEvent *m_downEvent;         /* +0xe0 never used or freed */
    QKeyEvent *m_upEvent;           /* +0xe4 */
    int m_current;                  /* +0xe8 row in m_list */
};

#endif
