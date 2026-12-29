#ifndef NSSERRORBOOKWINDGET_H
#define NSSERRORBOOKWINDGET_H

#include <qlist.h>
#include <qvaluelist.h>
#include "NSSErrorFile.h"
#include "NSSQDialog.h"

class QComboBox;
class QLabel;
class NSSCollectionListCtrl;
class NSSPushButton;

// The questions that were answered wrongly.
class NSSErrorBookWindget : public NSSQDialog
{
    Q_OBJECT
public:
    NSSErrorBookWindget( QWidget *parent );
    ~NSSErrorBookWindget();

    void initData();
    void setSubjectId( int id );
    QList<ErrorSubject> getConquerList();
    static int getRecommend( const ErrorSubject *subject );

protected:
    virtual void keyPressEvent( QKeyEvent *e );
    virtual bool eventFilter( QObject *o, QEvent *e );

private slots:
    void clickedRight();
    void clickedLeft();
    void selectedSubject( int subject );
    void conquerQuestion();
    void deleteItem();

private:
    // A question of the chosen subject
    struct SelectItem
    {
        SelectItem() { checked = false; id = -1; subject = 0; }

        bool          checked;
        int           id;
        ErrorSubject *subject;
    };

    void readBook();
    void initUI();
    void getSelectList();
    void initItem();
    void showItem();
    void getCheckedResult();

    QValueList<SelectItem> m_items;
    NSSCollectionListCtrl *m_pList;
    QLabel                *m_pPage;
    NSSErrorFile          *m_pFile;
    QList<ErrorSubject>    m_subjects;
    int                    m_page;
    int                    m_pages;
    int                    m_rows;
    int                    m_subject;       // place in the box, 0: all
    bool                   m_bChecked;      // new entries are ticked
    NSSPushButton         *m_pLeft;
    NSSPushButton         *m_pRight;
    QComboBox             *m_pSubject;
    bool                   m_bChanged;
};

#endif
