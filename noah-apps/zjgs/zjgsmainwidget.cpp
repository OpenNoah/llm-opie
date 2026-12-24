/*
 * zjgsmainwidget.cpp: ZJGSMainWidget (see zjgsmainwidget.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <qpe/noahstage.h>       // NOAH_STAGE: host builds
#include <ctype.h>
#include <stdlib.h>
#include <qlabel.h>
#include <qpixmap.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <qpushbutton.h>
#include <qbuttongroup.h>
#include <qvaluelist.h>
#include <qpe/config.h>
#include "tts.h"
#include "captureword.h"
#include "zjgsglobal.h"
#include "zjgswidget.h"
#include "zjgsengine.h"
#include "zjgsgrade.h"
#include "zjgsmainwidget.h"
#include "zjgsfiles.h"

const char *selectBackgroundPic[] = {
    "mw_view_bk1.png", "mw_view_bk2.png", "mw_view_bk3.png", "mw_view_bk4.png", "mw_view_bk5.png"
};

ZJGSMainWidget::ZJGSMainWidget(int background, int group, int degree, QWidget *parent, const char *name)
    : NMQWidget(parent, name, WType_TopLevel | WStyle_Dialog)
{
    NOAH_VIEW_SCALED(this)
    setCaption(QTextCodec::codecForName("gb2312")->toUnicode("造句高手"));
    qt_vendor_reserved = FALSE;
    m_pBottomBar = 0;
    m_pButtons = 0;
    m_pChinese = 0;
    m_pQuery = 0;
    m_pPrompt = 0;
    m_pAnswer = 0;
    m_pSpeak = 0;
    m_pTopText = 0;
    m_pUp = 0;
    m_pDown = 0;
    m_pEngine = 0;
    m_pDisplay = 0;
    m_pResult = 0;
    m_pGrade = 0;
    m_pCurItem = 0;
    m_builtIn = TRUE;
    m_group = group;
    m_degree = degree;
    m_line = -1;
    m_inSelect = TRUE;
    m_score = 0;
    m_preScore = 10;
    m_eng = "";
    m_chs = "";
    m_sentence = "";
    m_queries = 0;
    m_speaks = 0;
    m_right = 0;
    m_background = background;
    QString s;
    clearWFlags(WStyle_Minimize);
    QPixmap pixmap(so_qembed_findData(selectBackgroundPic[background]));
    setBackgroundPixmap(pixmap);
    m_select.setAutoDelete(FALSE);
    m_selected.setAutoDelete(FALSE);
    createSelectWidget();
    createBottomBar();
    createTopTextWidget();
    InitTopTextWidget();
    m_pEngine = new ZJGSEngine(m_group, m_degree);
    getNextSheme();
    SetCustomButtons(1);
}

ZJGSMainWidget::ZJGSMainWidget(int background, int group, int groups, bool own, QWidget *parent, const char *name)
    : NMQWidget(parent, name, WType_TopLevel | WStyle_Dialog)
{
    NOAH_VIEW_SCALED(this)
    setCaption(QTextCodec::codecForName("gb2312")->toUnicode("造句高手"));
    qt_vendor_reserved = FALSE;
    m_builtIn = FALSE;
    m_group = group;
    m_pBottomBar = 0;
    m_pButtons = 0;
    m_pChinese = 0;
    m_pQuery = 0;
    m_pPrompt = 0;
    m_pAnswer = 0;
    m_pSpeak = 0;
    m_pTopText = 0;
    m_pUp = 0;
    m_pDown = 0;
    m_pEngine = 0;
    m_pDisplay = 0;
    m_pResult = 0;
    m_pGrade = 0;
    m_pCurItem = 0;
#ifndef __mips__
    m_degree = 0;       // vendor bug: never set here (and not used)
#endif
    m_line = -1;
    m_inSelect = TRUE;
    m_score = 0;
    m_preScore = 10;
    m_eng = "";
    m_chs = "";
    m_groups = groups;
    m_sentence = strTSentence[group];
    m_queries = 0;
    m_speaks = 0;
    m_right = 0;
    m_background = background;
    m_count = m_sentence.contains("<br>");
    QString s;
    clearWFlags(WStyle_Minimize);
    QPixmap pixmap(so_qembed_findData(selectBackgroundPic[background]));
    setBackgroundPixmap(pixmap);
    m_select.setAutoDelete(FALSE);
    m_selected.setAutoDelete(FALSE);
    createSelectWidget();
    createBottomBar();
    createTopTextWidget();
    InitTopTextWidget();
    m_pEngine = new ZJGSEngine(m_sentence);
    getNextSheme();
    SetCustomButtons(1);
}

ZJGSMainWidget::~ZJGSMainWidget()
{
#ifndef __mips__
    m_old.setAutoDelete(TRUE);
    m_old.clear();
#endif
    DELETE_PTR(m_pEngine)
    m_select.setAutoDelete(TRUE);
    m_selected.setAutoDelete(TRUE);
    m_select.clear();
    m_selected.clear();
    DELETE_PTR(m_pChinese)
    DELETE_PTR(m_pQuery)
    DELETE_PTR(m_pPrompt)
    DELETE_PTR(m_pAnswer)
    DELETE_PTR(m_pSpeak)
    DELETE_PTR(m_pTopText)
    DELETE_PTR(m_pUp)
    DELETE_PTR(m_pDown)
    DELETE_PTR(m_pEngine)
    DELETE_PTR(m_pDisplay)
    DELETE_PTR(m_pResult)
    DELETE_PTR(m_pGrade)
    DELETE_PTR(m_pButtons)
    DELETE_PTR(m_pBottomBar)
}

void ZJGSMainWidget::createSelectWidget()
{
    DELETE_PTR(m_pUp)
    m_pUp = new ZJGSWidget(this, "m_pUp", WStyle_NormalBorder);
    m_pUp->setGeometry(3, 24, 307, 80);
    m_pUp->drawBackgroundPixmap();
    DELETE_PTR(m_pDown)
    m_pDown = new ZJGSWidget(this, "m_pDown", WStyle_NormalBorder);
    m_pDown->setGeometry(3, 108, 307, 80);
    m_pDown->drawBackgroundPixmap();
}

void ZJGSMainWidget::createBottomBar()
{
    DELETE_PTR(m_pBottomBar)
    m_pBottomBar = new QWidget(this);
    m_pBottomBar->setGeometry(0, 185, 320, 30);
    m_pBottomBar->setBackgroundOrigin(ParentOrigin);
    m_pBottomBar->setBackgroundPixmap(*backgroundPixmap());

    m_pChinese = new QPushButton(tr("中文"), m_pBottomBar);
    m_pChinese->setFocusPolicy(NoFocus);
    m_pChinese->setGeometry(20, 5, 48, 24);
    QPixmap pixmap1(m_pBottomBar->size());
    pixmap1.fill(this, m_pBottomBar->x(), m_pBottomBar->y());
    m_pChinese->setBackgroundOrigin(ParentOrigin);
    m_pChinese->setBackgroundPixmap(pixmap1);
    m_pChinese->setFlat(TRUE);

    m_pQuery = new QPushButton(tr("查询"), m_pBottomBar);
    m_pQuery->setFocusPolicy(NoFocus);
    m_pQuery->setGeometry(82, 5, 48, 24);
    QPixmap pixmap2(m_pBottomBar->size());
    pixmap2.fill(this, m_pBottomBar->x(), m_pBottomBar->y());
    m_pQuery->setBackgroundOrigin(ParentOrigin);
    m_pQuery->setBackgroundPixmap(pixmap2);
    m_pQuery->setFlat(TRUE);

    m_pPrompt = new QPushButton(tr("提示"), m_pBottomBar);
    m_pPrompt->setFocusPolicy(NoFocus);
    m_pPrompt->setGeometry(144, 5, 48, 24);
    QPixmap pixmap3(m_pBottomBar->size());
    pixmap3.fill(this, m_pBottomBar->x(), m_pBottomBar->y());
    m_pPrompt->setBackgroundOrigin(ParentOrigin);
    m_pPrompt->setBackgroundPixmap(pixmap3);
    m_pPrompt->setFlat(TRUE);

    m_pSpeak = new QPushButton(tr("发音"), m_pBottomBar);
    m_pSpeak->setFocusPolicy(NoFocus);
    m_pSpeak->setGeometry(206, 5, 48, 24);
    QPixmap pixmap4(m_pBottomBar->size());
    pixmap4.fill(this, m_pBottomBar->x(), m_pBottomBar->y());
    m_pSpeak->setBackgroundOrigin(ParentOrigin);
    m_pSpeak->setBackgroundPixmap(pixmap4);
    m_pSpeak->setFlat(TRUE);

    m_pAnswer = new QPushButton(tr("答案"), m_pBottomBar);
    m_pAnswer->setFocusPolicy(NoFocus);
    m_pAnswer->setGeometry(268, 5, 48, 24);
    QPixmap pixmap5(m_pBottomBar->size());
    pixmap5.fill(this, m_pBottomBar->x(), m_pBottomBar->y());
    m_pAnswer->setBackgroundOrigin(ParentOrigin);
    m_pAnswer->setBackgroundPixmap(pixmap5);
    m_pAnswer->setFlat(TRUE);

    m_pButtons = new QButtonGroup(m_pBottomBar);
    m_pButtons->setGeometry(m_pBottomBar->x(), m_pBottomBar->y(), m_pBottomBar->width(), m_pBottomBar->height());
    m_pButtons->insert(m_pChinese);
    m_pButtons->insert(m_pQuery);
    m_pButtons->insert(m_pPrompt);
    m_pButtons->insert(m_pSpeak);
    m_pButtons->insert(m_pAnswer);
    connect(m_pButtons, SIGNAL(clicked(int)), this, SLOT(procBottomBarClick(int)));
}

void ZJGSMainWidget::createTopTextWidget()
{
    m_pTopText = new QLabel(this);
    m_pTopText->setGeometry(0, 0, 320, 19);
    m_pTopText->setBackgroundOrigin(ParentOrigin);
    m_pTopText->setBackgroundPixmap(*backgroundPixmap());
}

void ZJGSMainWidget::InitTopTextWidget()
{
    QString text = "";
    QString s = "";
    if (m_builtIn) {
        text = tr("第%1级 第%2组 第%3题   得分%4 本题加分%5");
        if (m_degree + 1 < 10)
            s = "0%d";
        else
            s = "%d";
        {
    int n = m_degree + 1;
    s.sprintf(s.latin1(), n);
    }
        text = text.arg(s);
    } else {
        text = tr("第%1组 第%2题   得分%3 本题加分%4");
    }
    s = "0%d";
    {
    int n = m_group + 1;
    s.sprintf(s.latin1(), n);
    }
    text = text.arg(s);
    if (m_line + 1 < 10)
        s = "0%d";
    else
        s = "%d";
    {
    int n = m_line + 1;
    s.sprintf(s.latin1(), n);
    }
    text = text.arg(s);
    if (m_score < 10)
        s = "0%d";
    else
        s = "%d";
    s.sprintf(s.latin1(), m_score);
    text = text.arg(s);
    s = "%d";
    s.sprintf(s.latin1(), m_preScore);
    text = text.arg(s);
    m_pTopText->setText(text);
}

/* The words of the next sentence go into the lower box, the punctuation into the upper one. */
void ZJGSMainWidget::createItemsWidget()
{
    if (m_pEngine) {
        clearItemsWidget();
        m_eng = "";
        m_chs = "";
        QValueList<QString> *list;
        if (m_builtIn) {
            m_pEngine->readLineStr(m_line);
            list = m_pEngine->getEngWord();
        } else {
            list = m_pEngine->getEngWordSentence();
        }
        if (!list) {
            qDebug("getEngWord is null");
            return;
        }
        m_eng = m_pEngine->getEngStr();
        m_chs = m_pEngine->getCHSStr();
        int index = 0;
        QString word = "";
        bool ok = FALSE;
        int pos = 0;
        QValueList<QString>::Iterator it;
        for (it = list->begin(); it != list->end(); ++it) {
            if (m_builtIn)
                word = (*it).latin1();
            else
                word = *it;
            ok = FALSE;
            pos = word.right(2).toInt(&ok);
            word = word.left(word.length() - 2);
            ZJGSItem *item = new ZJGSItem(word, m_pDown, m_pUp);
            item->show();
            bool r = connect(item, SIGNAL(my_mouseReleaseEvent()), this, SLOT(changeLabelParent()));
            if (!r)
                qDebug("connect my_mouseReleaseEvent signal isn't success!");
            r = connect(item, SIGNAL(my_mouseClick(ZJGSItem *)), this, SLOT(getCurItem(ZJGSItem *)));
            if (!r)
                qDebug("connect my_mouseReleaseEvent signal isn't success!");
            item->setOrderIndex(index);
            item->setPosIndex(pos);
            if (!r)
                qDebug("connect error");
            m_select.insert(index, item);
            index++;
        }
        if (m_builtIn) {
            word = m_eng.right(1);
        } else {
            m_eng = m_eng.stripWhiteSpace();
            word = m_eng.right(3);
            if (!ispunct(CHAR_AT(word, 2))) {
                word = word.right(2);
                if (!ispunct(CHAR_AT(word, 0)) && isalpha(CHAR_AT(word, 0)))
                    word = " ";
            } else {
                word = m_eng.right(1);
            }
        }
        ZJGSItem *last = new ZJGSItem(word, m_pUp, m_pDown);
        last->show();
        last->setPosIndex(POS_END);
        m_selected.append(last);
        m_pCurItem = 0;
        m_pCurItem = m_select.first();
        if (m_pCurItem)
            m_pCurItem->setFocus();
    }
    repaint();
}

void ZJGSMainWidget::clearItemsWidget()
{
#ifndef __mips__
    // Vendor bug: this runs inside the mouse event of the word that completed the sentence
    // and deletes it. Here the words live until the next sentence.
    m_old.setAutoDelete(TRUE);
    m_old.clear();
    m_old.setAutoDelete(FALSE);
    m_pCurItem = 0;             // vendor bug: stays if there is no next sentence
    while (!m_selected.isEmpty()) {
        m_old.append(m_selected.getFirst());
        m_selected.removeFirst();
    }
    while (!m_select.isEmpty()) {
        m_old.append(m_select.getFirst());
        m_select.removeFirst();
    }
    for (ZJGSItem *old = m_old.first(); old; old = m_old.next())
        old->hide();
#else
    int i;
    ZJGSItem *item;
    int n = m_selected.count();
    for (i = 0; i < n; i++) {
        item = m_selected.first();
        m_selected.first();
        m_selected.remove();
        if (item)
            delete item;
    }
    n = m_select.count();
    for (i = 0; i < n; i++) {
        item = m_select.first();
        m_select.first();
        m_select.remove();
        if (item)
            delete item;
    }
#endif
}

void ZJGSMainWidget::layoutSelectItems()
{
    int x = 3;
    int y = 1;
    for (ZJGSItem *item = m_select.first(); item; item = m_select.next()) {
        if (x + item->width() > m_pDown->width() - 4) {
            x = 1;
            y += 19;
            item->setGeometry(x, y, item->width(), item->height());
        } else {
            item->setGeometry(x, y, item->width(), item->height());
        }
        x += item->width() + 2;
    }
}

void ZJGSMainWidget::layoutSelectedItems()
{
    qDebug("layoutSelectItems");
    int x = 3;
    int y = 1;
    for (ZJGSItem *item = m_selected.first(); item; item = m_selected.next()) {
        if (x + item->width() > m_pUp->width() - 4) {
            x = 1;
            y += item->height() + 2;
            item->setGeometry(x, y, item->width(), item->height());
        } else {
            item->setGeometry(x, y, item->width(), item->height());
        }
        x += item->width() + 2;
    }
}

void ZJGSMainWidget::paintEvent(QPaintEvent *e)
{
    layoutSelectItems();
    layoutSelectedItems();
    setFixedSize(320, 222);
    QWidget::paintEvent(e);
}

void ZJGSMainWidget::getNextSheme()
{
    if (m_builtIn) {
        m_line++;
        if (m_line < 10) {
            createItemsWidget();
        } else {
            m_line = -1;
            showGradeDlg();
        }
    } else {
        m_line++;
        if (m_line < m_count) {
            createItemsWidget();
            m_sentence = m_pEngine->getAllSentence();
        } else {
            m_line = -1;
            showGradeDlg();
        }
    }
    InitTopTextWidget();
}

void ZJGSMainWidget::getNextGroup()
{
#ifdef __mips__
    DELETE_PTR(m_pGrade)
#else
    if (m_pGrade)
        m_pGrade->hide();       // vendor bug: deletes the dialog in its own signal; it is freed after exec()
#endif
    if (m_builtIn) {
        m_group++;
        m_line = -1;
        m_eng = "";
        m_chs = "";
        m_score = 0;
        m_preScore = 10;
        m_queries = 0;
        m_speaks = 0;
        m_right = 0;
        if (m_group >= 5) {
            m_group = 0;
            m_degree++;
        }
        if (m_degree >= 10)
            m_degree = 0;
        qDebug("getNextGroup");
        m_pEngine->setGroupAndDegree(m_group, m_degree);
        getNextSheme();
    } else {
        m_group++;
        m_line = -1;
        m_eng = "";
        m_chs = "";
        m_score = 0;
        m_queries = 0;
        m_speaks = 0;
        m_right = 0;
        if (m_group >= m_groups)
            m_group = 0;
        m_sentence = strTSentence[m_group];
        m_count = m_sentence.contains("<br>");
        m_pEngine->setSentence(m_sentence);
        getNextSheme();
    }
}

void ZJGSMainWidget::showGradeDlg()
{
    m_pGrade = new ZJGSGrade(m_background, this, "grade");
    connect(m_pGrade, SIGNAL(singal_continueClick()), this, SLOT(getNextGroup()));
    connect(m_pGrade, SIGNAL(singal_exitClick()), this, SLOT(gradeBack()));
    if (m_builtIn)
        m_pGrade->initParams(m_score, 10, m_right, m_queries);
    else
        m_pGrade->initParams(m_score, m_count, m_right, m_queries);
    m_pGrade->exec(FALSE);
    DELETE_PTR(m_pGrade)
}

void ZJGSMainWidget::gradeBack()
{
#ifdef __mips__
    DELETE_PTR(m_pGrade)
#else
    if (m_pGrade)
        m_pGrade->hide();       // vendor bug: deletes the dialog in its own signal; it is freed after exec()
#endif
    close();
}

void ZJGSMainWidget::showImageDlg(T_Dlg_Type type, int score, bool ok)
{
    DELETE_PTR(m_pResult)
    m_pResult = new ZJGSAnswerResult(type, score, ok, 0, "answer");
    m_pResult->exec(FALSE);
}

void ZJGSMainWidget::showDisplayDlg(bool unicode, DY_TYPE type)
{
    m_pDisplay = new ZJGSDisplay(m_background, unicode, m_eng, m_chs, type, this, "query");
    m_pDisplay->exec(FALSE);
    DELETE_PTR(m_pDisplay)
}

QString ZJGSMainWidget::getSelectedItemDataString()
{
    QString s = "";
    ZJGSItem *item;
    if (m_builtIn) {
        for (item = m_selected.first(); item; item = m_selected.next()) {
            s += item->getDataString();
            s += QString(" ");
        }
        QString tail = s.right(3);
        tail = tail.mid(1, 1);
        s = s.left(s.length() - 3) + tail;
        QString comma = " , ";
        int pos = s.find(comma.latin1());
        while (pos > 0) {
            s.replace(pos, 3, QString(","));
            pos = s.find(comma.latin1());
        }
        return s;
    } else {
        for (item = m_selected.first(); item; item = m_selected.next())
            s += item->getDataString();
        QString ret = s;
        return ret;
    }
}

void ZJGSMainWidget::JugdeAnswer(QString &answer)
{
    QString s = "";
    if (!m_builtIn) {
        answer = answer.stripWhiteSpace();
        s = m_eng.stripWhiteSpace();
        s = s.replace(QRegExp(" "), "");
        s = QTextCodec::codecForName("GBK")->toUnicode(s.latin1());
    }
    if (m_builtIn) {
        if (m_eng.compare(answer) == 0) {
            m_right++;
            showImageDlg(DLG_RIGHT, m_preScore, TRUE);
            m_score += m_preScore;
            m_preScore = 10;
            InitTopTextWidget();
            getNextSheme();
        } else {
            showImageDlg(DLG_ERROR, m_preScore, TRUE);
            m_preScore = 10;
            InitTopTextWidget();
            showDisplayDlg(m_builtIn, DY_BOTH);
            m_preScore = 10;
            InitTopTextWidget();
            getNextSheme();
        }
    } else {
        if (s.compare(answer) == 0) {
            m_right++;
            showImageDlg(DLG_RIGHT, m_preScore, TRUE);
            m_score += m_preScore;
            m_preScore = 10;
            InitTopTextWidget();
            getNextSheme();
        } else {
            showImageDlg(DLG_ERROR, m_preScore, TRUE);
            m_preScore = 10;
            InitTopTextWidget();
            showDisplayDlg(m_builtIn, DY_BOTH);
            m_preScore = 10;
            InitTopTextWidget();
            getNextSheme();
        }
    }
}
/* FALSE: not enough points left. */
bool ZJGSMainWidget::changePreScore(int points)
{
    if (m_preScore > points) {
        m_preScore -= points;
        InitTopTextWidget();
        return TRUE;
    }
    InitTopTextWidget();
    return FALSE;
}

void ZJGSMainWidget::procBottomBarClick(int id)
{
    bool ok;
    switch (id) {
    case 0:
        ok = changePreScore(2);
        showImageDlg(DLG_CHINESE, 2, ok);
        if (ok) {
            m_queries++;
            showDisplayDlg(m_builtIn, DY_CHS);
        }
        break;
    case 1:
        ok = changePreScore(2);
        showImageDlg(DLG_QUERY, 2, ok);
        if (ok) {
            m_queries++;
            query();
        }
        break;
    case 2:
        ok = changePreScore(2);
        showImageDlg(DLG_PROMPT, 2, ok);
        if (ok) {
            m_queries++;
            promptAndJudge();
        }
        break;
    case 3:
        ok = changePreScore(2);
        showImageDlg(DLG_QUERY, 2, ok);
        if (ok) {
            m_queries++;
            m_speaks++;
            TTS();
        }
        break;
    case 4:
        TTS_PlayStop();
        showDisplayDlg(m_builtIn, DY_BOTH);
        m_preScore = 10;
        InitTopTextWidget();
        getNextSheme();
        break;
    }
}

/* Puts the next right word into the upper box; if there is a wrong one, takes it and
   all after it back instead. */
void ZJGSMainWidget::promptAndJudge()
{
    ZJGSItem *item;
    if (m_selected.count() == 1) {
        for (item = m_select.first(); item; item = m_select.next()) {
            if (item->getPosIndex() == 0) {
                item->reparent(m_pUp, QPoint(0, 0));
                item->show();
                item->setSelected(false);
                m_select.removeRef(item);
                m_selected.insert(0, item);
                break;
            }
        }
    } else {
        int i = 0;
        int pos = 0;
        int order = 0;
        for (item = m_selected.first(); item; item = m_selected.next()) {
            pos = item->getPosIndex();
            qDebug(QString("----------------%1").arg(pos).latin1());
            if (i != pos) {
                order = item->getOrderIndex();
                break;
            }
            i++;
        }
        if (pos == POS_END) {
            for (item = m_select.first(); item; item = m_select.next()) {
                pos = item->getPosIndex();
                qDebug(QString("-----------%1").arg(pos).latin1());
                if (i == pos) {
                    item->reparent(m_pUp, QPoint(0, 0));
                    item->show();
                    item->setSelected(false);
                    m_select.removeRef(item);
                    m_selected.insert(i, item);
                    break;
                }
            }
        } else {
            QList<ZJGSItem> list;
            bool found = FALSE;
            for (item = m_selected.first(); item; item = m_selected.next()) {
                int index = item->getOrderIndex();
                if (order == index)
                    found = TRUE;
                if (found && item->getPosIndex() != POS_END) {
                    item->reparent(m_pDown, QPoint(0, 0));
                    list.append(item);
                    item->show();
                    item->setSelected(false);
                    if (index >= m_select.count())
                        m_select.append(item);
                    else
                        m_select.insert(index, item);
                }
            }
            for (item = list.first(); item; item = list.next())
                m_selected.removeRef(item);
            list.clear();
        }
    }
    repaint();
    if (m_select.count() == 0) {
        QString s = getSelectedItemDataString();
        JugdeAnswer(s);
    }
}

/* Moves the marked words to the other box. */
void ZJGSMainWidget::changeLabelParent()
{
    ZJGSItem *item;
    for (item = m_select.first(); item; item = m_select.next()) {
        if (item->getSelected()) {
            QString box = item->parent()->name();
            if (box.compare(QString("m_pUp")) == 0)
                item->reparent(m_pDown, QPoint(0, 0));
            else if (box.compare(QString("m_pDown")) == 0)
                item->reparent(m_pUp, QPoint(0, 0));
            m_select.removeRef(item);
            item->show();
            item->setSelected(false);
            m_selected.insert(m_selected.count() - 1, item);
        }
    }
    for (item = m_selected.first(); item; item = m_selected.next()) {
        int order = item->getOrderIndex();
        if (item->getSelected()) {
            QString box = item->parent()->name();
            if (box.compare(QString("m_pUp")) == 0)
                item->reparent(m_pDown, QPoint(0, 0));
            else if (box.compare(QString("m_pDown")) == 0)
                item->reparent(m_pUp, QPoint(0, 0));
            m_selected.removeRef(item);
            item->show();
            item->setSelected(false);
            if (order <= (int)m_select.count())
                m_select.insert(item->getOrderIndex(), item);
            else
                m_select.append(item);
        }
    }
    item = m_select.first();
    if (item)
        item->setFocus();
    repaint();
    if (m_select.count() == 0) {
        QString s = getSelectedItemDataString();
        JugdeAnswer(s);
    }
}

void ZJGSMainWidget::getCurItem(ZJGSItem *item)
{
    m_pCurItem = item;
}

ZJGSItem *ZJGSMainWidget::getPriorSelectItem()
{
    bool found = FALSE;
    ZJGSItem *item;
    for (item = m_select.last(); item; item = m_select.prev()) {
        if (found)
            break;
        found = item->getSelected();
    }
    if (!found)
        item = m_select.first();
    return item;
}

ZJGSItem *ZJGSMainWidget::getNextSelectItem()
{
    bool found = FALSE;
    ZJGSItem *item;
    for (item = m_select.first(); item; item = m_select.next()) {
        if (found)
            break;
        found = item->getSelected();
    }
    if (!found)
        item = m_select.last();
    return item;
}

ZJGSItem *ZJGSMainWidget::getCurSelectItem()
{
    ZJGSItem *item;
    for (item = m_select.first(); item; item = m_select.next()) {
        if (item->getSelected())
            break;
    }
    return item;
}

ZJGSItem *ZJGSMainWidget::getPriorSelectedItem()
{
    bool found = FALSE;
    ZJGSItem *item;
    for (item = m_selected.last(); item; item = m_selected.prev()) {
        if (found)
            break;
        found = item->getSelected();
    }
    if (!found)
        item = m_selected.first();
    return item;
}

ZJGSItem *ZJGSMainWidget::getNextSelectedItem()
{
    bool found = FALSE;
    ZJGSItem *item;
    for (item = m_selected.first(); item; item = m_selected.next()) {
        if (found)
            break;
        found = item->getSelected();
    }
    if (!found)
        item = m_selected.last();
    return item;
}

ZJGSItem *ZJGSMainWidget::getCurSelectedItem()
{
    ZJGSItem *item;
    for (item = m_selected.first(); item; item = m_selected.next()) {
        if (item->getSelected())
            break;
    }
    return item;
}

/* The dictionary window for the current word. */
void ZJGSMainWidget::query()
{
    if (!m_pCurItem)
        return;
    QPoint pos = m_pCurItem->mapToGlobal(QPoint(m_pCurItem->x(), m_pCurItem->y()));
    QRect rect(pos.x(), pos.y(), pos.x() + m_pCurItem->width(), pos.y() + m_pCurItem->height());
    QString word = QTextCodec::codecForName("GBK")->toUnicode(m_pCurItem->text().latin1());
    CaptureWord w(word, rect, pos, this, "CaptureWord", TRUE);
    w.exec(FALSE);
}

void ZJGSMainWidget::TTS()
{
    if (!g_bCanTTSSpeak)
        return;
    TTSParam *param = (TTSParam *)malloc(sizeof(TTSParam));
    if (param == 0)
        return;
    param->volume = 0;
    param->speed = 0;
    param->tone = 0;
    param->language = 0;
    param->role = 0;
    Config cfg("tts");
    cfg.setGroup("config");
    param->volume = cfg.readNumEntry("Volume", 0);
    param->speed = cfg.readNumEntry("VoiceSpeed", 0);
    param->tone = cfg.readNumEntry("VoiceTone", 0);
    param->language = cfg.readNumEntry("Language", 2);
    param->role = cfg.readNumEntry("Role", 19);
    TTS_PlayStop();
    QString s = QTextCodec::codecForName("gbk")->toUnicode(m_eng.latin1());
    s = QTextCodec::codecForName("gbk")->fromUnicode(s);
    TTS_PlaySound(param, s.latin1());
    free(param);
}

void ZJGSMainWidget::mouseReleaseEvent(QMouseEvent *)
{
    QWidget *w = focusWidget();
#ifndef __mips__
    if (!w)
        return;                 // vendor bug: not checked
#endif
    if (w->inherits("QLabel"))
        m_pCurItem = (ZJGSItem *)w;
}

void ZJGSMainWidget::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Return || e->key() == Key_Enter) {
        if (m_inSelect)
            m_pCurItem = getCurSelectItem();
        else
            m_pCurItem = getCurSelectedItem();
        if (m_pCurItem && m_pCurItem->getPosIndex() != POS_END) {
            m_pCurItem->setSelected(true);
            changeLabelParent();
        }
    } else if (e->key() == Key_Left) {
        if (m_inSelect)
            m_pCurItem = getPriorSelectItem();
        else
            m_pCurItem = getPriorSelectedItem();
        if (m_pCurItem)
            m_pCurItem->setFocus();
    } else if (e->key() == Key_Right) {
        if (m_inSelect)
            m_pCurItem = getNextSelectItem();
        else
            m_pCurItem = getNextSelectedItem();
        if (m_pCurItem)
            m_pCurItem->setFocus();
    } else if (e->key() == Key_Up) {
        m_inSelect = FALSE;
        if (m_selected.count() != 0)
            m_pCurItem = m_selected.first();
        if (m_pCurItem)
            m_pCurItem->setFocus();
    } else if (e->key() == Key_Down) {
        m_inSelect = TRUE;
        if (m_select.count() != 0)
            m_pCurItem = m_select.first();
        if (m_pCurItem)
            m_pCurItem->setFocus();
    } else {
        if (e->key() == Key_F31)
            procBottomBarClick(3);
        if (e->key() == Key_Escape) {
            TTS_PlayStop();
            m_pGrade = new ZJGSGrade(m_background, this, "grade");
            connect(m_pGrade, SIGNAL(singal_continueClick()), this, SLOT(getNextGroup()));
            connect(m_pGrade, SIGNAL(singal_exitClick()), this, SLOT(gradeBack()));
            if (m_builtIn)
                m_pGrade->initParams(m_score, 10, m_right, m_queries);
            else
                m_pGrade->initParams(m_score, m_count, m_right, m_queries);
            m_pGrade->exec(FALSE);
            DELETE_PTR(m_pGrade)
        } else {
            QWidget::keyPressEvent(e);
        }
    }
}

QString ZJGSMainWidget::GetButtonImageSrc(WindowDecorationInterface::Button, int) const
{
    return g_ZJGS_Opie_Pic_Path;
}

QString ZJGSMainWidget::buttonText(WindowDecorationInterface::Button b, const QString &text)
{
    QString s;
    if (b == WindowDecorationInterface::ExtraA)
        s = text;
    return s;
}

void ZJGSMainWidget::ButtonClicked(WindowDecorationInterface::Button)
{
}

int ZJGSMainWidget::GetButtonIntervalWidth(WindowDecorationInterface::Button b)
{
    if (b == WindowDecorationInterface::ExtraA)
        return 4;
    return 0;
}
