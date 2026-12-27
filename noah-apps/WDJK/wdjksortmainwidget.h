// The sorting exercise: the words in the lower box go into the upper one.

#ifndef WDJKSORTMAINWIDGET_H
#define WDJKSORTMAINWIDGET_H

#include <nmqdialog.h>
#include <qlist.h>
#include <qstring.h>
#include "wdjkitem.h"
#include "wdjkanswerresult.h"
#include "wdjkfilldisplay.h"

class WDJKWidget;
class WDJKSortEngine;
class WDJKFillGrade;

class WDJKSortMainWidget : public NMQDialog
{
    Q_OBJECT
public:
    // sentences: "sentence\ttranslation<br>" each
    WDJKSortMainWidget(QString sentences, QWidget *parent = 0, const char *name = 0);
    ~WDJKSortMainWidget();
    QImage GetButtonImage(WindowDecorationInterface::Button button, int state) const;
    void ButtonClicked(WindowDecorationInterface::Button button);
    QString GetButtonTip(WindowDecorationInterface::Button button);
protected:
    void paintEvent(QPaintEvent *e);
    void keyPressEvent(QKeyEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
    void closeEvent(QCloseEvent *e);
protected slots:
    void changeLabelParent();
    void getCurItem(WDJKItem *item);
    void closeSortMainWidget();
    WDJKItem *getPriorSelectItem();
    WDJKItem *getNextSelectItem();
    WDJKItem *getCurSelectItem();
    WDJKItem *getPriorSelectedItem();
    WDJKItem *getNextSelectedItem();
    WDJKItem *getCurSelectedItem();
private:
    void createSelectWidget();
    void createItemsWidget();
    void clearItemsWidget();
    void layoutSelectItems();
    void layoutSelectedItems();
    void getNextSheme();
    void promptAndJudge();              // not used (vendor)
    void recallOperation();
    void recallAllOperation();
    QString getSelectedItemDataString();
    void JugdeAnswer(const QString &answer);
    void showImageDlg(T_INFO_Type type);
    void showDisplayDlg(DY_TYPE type);
    void showGradeDlg();

    QList<WDJKItem>   m_select;         // the words of the lower box
    QList<WDJKItem>   m_selected;       // the words of the upper box
    QWidget          *m_unused[8];      // left over from the vendor's game zjgs, like the next two
    WDJKWidget       *m_pUp;
    WDJKWidget       *m_pDown;
    WDJKSortEngine   *m_pEngine;
    WDJKFillDisplay  *m_pDisplay;
    WDJKAnswerResult *m_pResult;
    WDJKFillGrade    *m_pGrade;
    int               m_unused2;
    WDJKItem         *m_pCurItem;
    int               m_unused3[2];
    bool              m_inSelect;       // the keys work in the lower box
    QString           m_eng;
    QString           m_chs;
    QString           m_sentence;       // the sentences to come
    int               m_all;            // answered
    int               m_right;
    int               m_count;          // sentences at the start
    bool              m_canUndo;
    bool              m_empty;          // no word in the upper box
    int               m_closed;         // an answer has been given
};

#endif // WDJKSORTMAINWIDGET_H
