#include <qapplication.h>
#include <qpixmap.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <qvaluelist.h>
#include <ctype.h>
#include "wdjksortmainwidget.h"
#include "wdjksortengine.h"
#include "wdjkwidget.h"
#include "wdjkfillgrade.h"
#include "wdjkglobal.h"

#define PIC(name) QImage(DATAPATH + "/pics/np1000/wdjk/" + name)
#define CHAR_AT(s, i) (s.latin1()[i])
#define POS_END 1001                    // the place of the closing sign

WDJKSortMainWidget::WDJKSortMainWidget(QString sentences, QWidget *parent, const char *name)
    : NMQDialog(parent, name, TRUE, WType_TopLevel)
{
    setCaption(QTextCodec::codecForName("gbk")->toUnicode("句子排序"));
    clearWFlags(WStyle_Minimize);
    setBackgroundPixmap(QPixmap(DATAPATH + "/pics/np1000/wdjk/" + "bg_1.png"));
    m_inSelect = TRUE;
    m_pUp = 0;
    m_pDown = 0;
    m_pEngine = 0;
    m_pDisplay = 0;
    m_pResult = 0;
    m_pGrade = 0;
    m_pCurItem = 0;
    m_eng = "";
    m_chs = "";
    m_all = 0;
    m_right = 0;
    m_canUndo = FALSE;
    m_empty = TRUE;
    m_closed = 0;
    m_select.setAutoDelete(FALSE);
    m_selected.setAutoDelete(FALSE);
    createSelectWidget();
    m_sentence = sentences;
    m_count = m_sentence.contains("<br>");
    m_pEngine = new WDJKSortEngine(m_sentence);
    getNextSheme();
    SetCustomButtons(4);
}

WDJKSortMainWidget::~WDJKSortMainWidget()
{
    m_select.setAutoDelete(TRUE);
    m_selected.setAutoDelete(TRUE);
    m_select.clear();
    m_selected.clear();
}

void WDJKSortMainWidget::createSelectWidget()
{
    m_pUp = new WDJKWidget(this, "m_pUp", WStyle_NormalBorder);
    m_pUp->setGeometry(10, 8, 300, 100);
    m_pUp->drawBackgroundPixmap();
    m_pDown = new WDJKWidget(this, "m_pDown", WStyle_NormalBorder);
    m_pDown->setGeometry(10, 112, 300, 100);
    m_pDown->drawBackgroundPixmap();
}

// The words of the next sentence go into the lower box, the closing sign into the upper one.
void WDJKSortMainWidget::createItemsWidget()
{
    if (m_pEngine) {
        clearItemsWidget();
        m_eng = "";
        m_chs = "";
        QValueList<QString> *list = m_pEngine->getEngWord();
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
            word = *it;
            ok = FALSE;
            pos = word.right(2).toInt(&ok);
            word = word.left(word.length() - 2);
            WDJKItem *item = new WDJKItem(word, m_pDown, m_pUp);
            item->show();
            bool r = connect(item, SIGNAL(my_mouseReleaseEvent()), this, SLOT(changeLabelParent()));
            if (!r)
                qDebug("connect my_mouseReleaseEvent signal isn't success!");
            r = connect(item, SIGNAL(my_mouseClick(WDJKItem *)), this, SLOT(getCurItem(WDJKItem *)));
            if (!r)
                qDebug("connect my_mouseReleaseEvent signal isn't success!");
            item->setOrderIndex(index);
            item->setPosIndex(pos);
            if (!r)
                qDebug("connect error");
            m_select.insert(index, item);
            index++;
        }
        m_eng = m_eng.stripWhiteSpace();
        word = m_eng.right(3);
        if (!ispunct(CHAR_AT(word, 2))) {
            word = word.right(2);
            if (!ispunct(CHAR_AT(word, 0)) && isalpha(CHAR_AT(word, 0)))
                word = " ";
        } else {
            word = m_eng.right(1);
        }
        WDJKItem *last = new WDJKItem(word, m_pUp, m_pDown);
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

void WDJKSortMainWidget::clearItemsWidget()
{
    int i;
    WDJKItem *item;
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
}

void WDJKSortMainWidget::layoutSelectItems()
{
    int x = 3;
    int y = 1;
    for (WDJKItem *item = m_select.first(); item; item = m_select.next()) {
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

void WDJKSortMainWidget::layoutSelectedItems()
{
    qDebug("layoutSelectItems");
    int x = 3;
    int y = 1;
    for (WDJKItem *item = m_selected.first(); item; item = m_selected.next()) {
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

void WDJKSortMainWidget::paintEvent(QPaintEvent *e)
{
    layoutSelectItems();
    layoutSelectedItems();
#ifndef NOAH_HOST_PORT
    setFixedSize(320, 222);
#endif
    QWidget::paintEvent(e);
}

void WDJKSortMainWidget::getNextSheme()
{
    if (m_sentence.length() != 0) {
        createItemsWidget();
        m_sentence = m_pEngine->getAllSentence();
    } else {
        showGradeDlg();
        close();
    }
}

void WDJKSortMainWidget::closeSortMainWidget()
{
    close();
}

void WDJKSortMainWidget::closeEvent(QCloseEvent *e)
{
    if (m_closed != 1) {
        if (m_pGrade) {
            delete m_pGrade;
            m_pGrade = 0;
        }
        m_pGrade = new WDJKFillGrade(this, "grade");
        m_pGrade->initParams(m_count, m_right);
        m_pGrade->exec(FALSE);
    }
    QDialog::closeEvent(e);
}

void WDJKSortMainWidget::showGradeDlg()
{
    if (m_pGrade) {
        delete m_pGrade;
        m_pGrade = 0;
    }
    m_pGrade = new WDJKFillGrade(this, "grade");
    m_pGrade->initParams(m_all, m_right);
    m_pGrade->exec(FALSE);
}

void WDJKSortMainWidget::showImageDlg(T_INFO_Type type)
{
    m_pResult = new WDJKAnswerResult(type, this, "answer");
    m_pResult->exec(FALSE);
}

void WDJKSortMainWidget::showDisplayDlg(DY_TYPE type)
{
    m_pDisplay = new WDJKFillDisplay(m_eng, m_chs, type, this, "answer");
    connect(m_pDisplay, SIGNAL(gradeClose()), this, SLOT(closeSortMainWidget()));
    m_pDisplay->setAllAndRight(m_count, m_right);
    m_pDisplay->exec(FALSE);
}

QString WDJKSortMainWidget::getSelectedItemDataString()
{
    QString s = "";
    for (WDJKItem *item = m_selected.first(); item; item = m_selected.next())
        s += item->getDataString();
    QString ret = s;
    return ret;
}

void WDJKSortMainWidget::JugdeAnswer(const QString &answer)
{
    QString s = answer.stripWhiteSpace();
    QString right = m_eng.stripWhiteSpace();
    right = right.replace(QRegExp(" "), "");
    right = QTextCodec::codecForName("GBK")->toUnicode(right.latin1());
    if (right.compare(s) == 0) {
        m_closed = 1;
        m_all++;
        m_right++;
        showImageDlg(INFO_RIGHT);
        getNextSheme();
    } else {
        m_closed = 1;
        m_all++;
        showImageDlg(INFO_WRONG);
        showDisplayDlg(DY_BOTH);
        getNextSheme();
    }
}

// Puts the next right word into the upper box; if there is a wrong one, takes it and
// all after it back instead.
void WDJKSortMainWidget::promptAndJudge()
{
    WDJKItem *item;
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
            bool found = FALSE;
            for (item = m_selected.first(); item; item = m_selected.next()) {
                int index = item->getOrderIndex();
                if (order == index)
                    found = TRUE;
                if (found && item->getPosIndex() != POS_END) {
                    item->reparent(m_pDown, QPoint(0, 0));
                    m_selected.removeRef(item);
                    item->show();
                    item->setSelected(false);
                    m_select.insert(index, item);
                }
            }
        }
    }
    repaint();
}

// Moves the marked words to the other box.
void WDJKSortMainWidget::changeLabelParent()
{
    WDJKItem *item;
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
    if (m_selected.count() > 1) {
        m_canUndo = TRUE;
        m_empty = FALSE;
    } else {
        m_canUndo = FALSE;
        m_empty = TRUE;
    }
    QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
    item = m_select.first();
    if (item)
        item->setFocus();
    repaint();
}

// Takes the last word back.
void WDJKSortMainWidget::recallOperation()
{
    WDJKItem *item = m_selected.at(m_selected.count() - 2);
    if (m_selected.count() != 1) {
        int order = item->getOrderIndex();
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
    item = m_select.first();
#ifndef __mips__
    if (item)                           // vendor bug: not checked
#endif
    item->setSelected(true);
    if (item)
        item->setFocus();
    repaint();
}

// Takes all words back.
void WDJKSortMainWidget::recallAllOperation()
{
    WDJKItem *item = m_selected.at(m_selected.count() - 2);
    while (m_selected.count() != 1) {
        int order = item->getOrderIndex();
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
        item = m_select.first();
        if (item)
            item->setFocus();
        repaint();
        item = m_selected.at(m_selected.count() - 2);
    }
}

void WDJKSortMainWidget::getCurItem(WDJKItem *item)
{
    m_pCurItem = item;
}

WDJKItem *WDJKSortMainWidget::getPriorSelectItem()
{
    bool found = FALSE;
    WDJKItem *item;
    for (item = m_select.last(); item; item = m_select.prev()) {
        if (found)
            break;
        found = item->getSelected();
    }
    if (!found)
        item = m_select.first();
    return item;
}

WDJKItem *WDJKSortMainWidget::getNextSelectItem()
{
    bool found = FALSE;
    WDJKItem *item;
    for (item = m_select.first(); item; item = m_select.next()) {
        if (found)
            break;
        found = item->getSelected();
    }
    if (!found)
        item = m_select.last();
    return item;
}

WDJKItem *WDJKSortMainWidget::getCurSelectItem()
{
    WDJKItem *item;
    for (item = m_select.first(); item; item = m_select.next()) {
        if (item->getSelected())
            break;
    }
    return item;
}

WDJKItem *WDJKSortMainWidget::getPriorSelectedItem()
{
    bool found = FALSE;
    WDJKItem *item;
    for (item = m_selected.last(); item; item = m_selected.prev()) {
        if (found)
            break;
        found = item->getSelected();
    }
    if (!found)
        item = m_selected.first();
    return item;
}

WDJKItem *WDJKSortMainWidget::getNextSelectedItem()
{
    bool found = FALSE;
    WDJKItem *item;
    for (item = m_selected.first(); item; item = m_selected.next()) {
        if (found)
            break;
        found = item->getSelected();
    }
    if (!found)
        item = m_selected.last();
    return item;
}

WDJKItem *WDJKSortMainWidget::getCurSelectedItem()
{
    WDJKItem *item;
    for (item = m_selected.first(); item; item = m_selected.next()) {
        if (item->getSelected())
            break;
    }
    return item;
}

void WDJKSortMainWidget::mouseReleaseEvent(QMouseEvent *)
{
    QWidget *w = focusWidget();
#ifndef __mips__
    if (!w)
        return;                 // vendor bug: not checked
#endif
    if (w->inherits("QLabel"))
        m_pCurItem = (WDJKItem *)w;
}

void WDJKSortMainWidget::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Return || e->key() == Key_Enter) {
        if (m_inSelect)
            m_pCurItem = getCurSelectItem();
        else
            m_pCurItem = getCurSelectedItem();
        if (m_pCurItem) {
            m_pCurItem->setSelected(true);
            changeLabelParent();
        } else {
            JugdeAnswer(getSelectedItemDataString());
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
    } else if (e->key() == Key_Escape) {
        close();
    } else {
        QDialog::keyPressEvent(e);
    }
}

void WDJKSortMainWidget::ButtonClicked(WindowDecorationInterface::Button button)
{
    switch (button) {
    case 4:
        JugdeAnswer(getSelectedItemDataString());
        break;
    case 5:
        recallOperation();
        if (m_selected.count() != 1) {
            m_canUndo = TRUE;
            m_empty = FALSE;
        } else {
            m_canUndo = FALSE;
            m_empty = TRUE;
        }
        break;
    case 6:
        recallAllOperation();
        m_canUndo = FALSE;
        m_empty = TRUE;
        break;
    default:
        break;
    }
    QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

QString WDJKSortMainWidget::GetButtonTip(WindowDecorationInterface::Button button)
{
    QString tip = "";
    switch (button) {
    case 4:
        tip = tr("提交答案");
        break;
    case 5:
        tip = tr("撤消");
        break;
    case 6:
        tip = tr("清空");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(button);
        break;
    }
    return tip;
}

QImage WDJKSortMainWidget::GetButtonImage(WindowDecorationInterface::Button button, int state) const
{
    bool pressed = (state & 1) && (state & 2);
    switch (button) {
    case 4:
        if (pressed)
            return PIC("submit_clk.png");
        else
            return PIC("submit.png");
    case 5:
        if (m_canUndo) {
            if (pressed)
                return PIC("undo_clk.png");
            else
                return PIC("undo.png");
        } else {
            return PIC("undo_gry.png");
        }
    case 6:
        if (m_empty)
            return PIC("clear_gry.png");
        else if (pressed)
            return PIC("clear_clk.png");
        else
            return PIC("clear.png");
    default:
        return QImage();
    }
}
