/*
 * zjgsmainwidget.h: ZJGSMainWidget, the game: the words in the lower box go into the upper one.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's; member names are ours.
 */
#ifndef ZJGSMAINWIDGET_H
#define ZJGSMAINWIDGET_H

#include <qlist.h>
#include <qstring.h>
#include <nmqwidget.h>
#include "zjgsitem.h"
#include "zjgsdisplay.h"
#include "zjgsanswerresult.h"

class QLabel;
class QButtonGroup;
class QPushButton;
class ZJGSWidget;
class ZJGSEngine;
class ZJGSGrade;

class ZJGSMainWidget : public NMQWidget
{
    Q_OBJECT
public:
    /* The sentences of a grade. */
    ZJGSMainWidget(int background, int group, int degree, QWidget *parent = 0, const char *name = 0);
    /* The sentences of the user. */
    ZJGSMainWidget(int background, int group, int groups, bool own, QWidget *parent = 0, const char *name = 0);
    ~ZJGSMainWidget();

    virtual QString GetButtonImageSrc(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    QString buttonText(WindowDecorationInterface::Button b, const QString &text);   /* not used (vendor) */

protected:
    void paintEvent(QPaintEvent *e);
    void keyPressEvent(QKeyEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);

protected slots:
    void changeLabelParent();
    void getNextGroup();
    void gradeBack();
    void getCurItem(ZJGSItem *item);
    ZJGSItem *getPriorSelectItem();
    ZJGSItem *getNextSelectItem();
    ZJGSItem *getCurSelectItem();
    ZJGSItem *getPriorSelectedItem();
    ZJGSItem *getNextSelectedItem();
    ZJGSItem *getCurSelectedItem();
private slots:
    void procBottomBarClick(int id);

private:
    void createSelectWidget();
    void createBottomBar();
    void createTopTextWidget();
    void InitTopTextWidget();
    void createItemsWidget();
    void clearItemsWidget();
    void layoutSelectItems();
    void layoutSelectedItems();
    void getNextSheme();
    void promptAndJudge();
    void query();
    void TTS();
    bool changePreScore(int points);
    QString getSelectedItemDataString();
    void JugdeAnswer(QString &answer);
    void showImageDlg(T_Dlg_Type type, int score, bool ok);
    void showDisplayDlg(bool unicode, DY_TYPE type);
    void showGradeDlg();

    QList<ZJGSItem> m_select;               /* +200 the words of the lower box */
    QList<ZJGSItem> m_selected;             /* +232 the words of the upper box */
    QWidget *m_pBottomBar;                  /* +264 */
    QButtonGroup *m_pButtons;               /* +268 */
    QPushButton *m_pChinese;                /* +272 */
    QPushButton *m_pQuery;                  /* +276 */
    QPushButton *m_pPrompt;                 /* +280 */
    QPushButton *m_pAnswer;                 /* +284 */
    QPushButton *m_pSpeak;                  /* +288 */
    QLabel *m_pTopText;                     /* +292 */
    ZJGSWidget *m_pUp;                      /* +296 */
    ZJGSWidget *m_pDown;                    /* +300 */
    ZJGSEngine *m_pEngine;                  /* +304 */
    ZJGSDisplay *m_pDisplay;                /* +308 */
    ZJGSAnswerResult *m_pResult;            /* +312 */
    ZJGSGrade *m_pGrade;                    /* +316 */
    int m_unused;                           /* +320 */
    ZJGSItem *m_pCurItem;                   /* +324 */
    int m_group;                            /* +328 */
    int m_degree;                           /* +332 */
    int m_line;                             /* +336 */
    bool m_inSelect;                        /* +340 the keys work in the lower box */
    QString m_eng;                          /* +344 */
    QString m_chs;                          /* +348 */
    QString m_sentence;                     /* +352 */
    bool m_builtIn;                         /* +356 */
    int m_score;                            /* +360 */
    int m_preScore;                         /* +364 what the sentence is still worth */
    int m_queries;                          /* +368 */
    int m_speaks;                           /* +372 */
    int m_right;                            /* +376 */
    int m_background;                       /* +380 */
    int m_count;                            /* +384 the user's sentences in the group */
    int m_groups;                           /* +388 */
#ifndef __mips__
    QList<ZJGSItem> m_old;                  /* words of the last sentence, see clearItemsWidget() */
#endif
};

#endif
