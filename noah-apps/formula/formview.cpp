// The formulas (formula). Reconstructed from the vendor's binary.
#include <qpe/noahstage.h>       // NOAH_STAGE: host builds
#include <iostream>
#include <qapplication.h>
#include <qimage.h>
#include <qlayout.h>
#include <qtextbrowser.h>
#include <qpe/qpeapplication.h>
#include "formview.h"
#include "dir.h"
#include "driver.h"
#include "formulaedit.h"

NK2FormView::NK2FormView(NK2Driver *driver, NK2Dir *dir, QWidget *parent, char *name, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, name, modal, f | WRepaintNoErase, hasTaskBar)
{
    NOAH_VIEW_SCALED(this)
    m_driver = driver;
    m_dir = dir;
    setCaption(tr("公式学习"));
    clearWFlags(WStyle_Minimize);
    qApp->installEventFilter(this);
    SetCustomButtons(3);
    initUI();
    qt_vendor_reserved = true;
    m_editOpen = false;
}

NK2FormView::~NK2FormView()
{
    delete m_constVal;
    m_constVal = 0;
    delete m_constExp;
    m_constExp = 0;
    delete m_browser;
    m_browser = 0;
    delete m_layout;
    m_layout = 0;
}

void NK2FormView::initUI()
{
    m_text = 0;
    m_info = m_driver->getFirstFormcal();
    m_constVal = new std::map<QString, QString>;
    m_constExp = new std::map<QString, QString>;
    m_browser = new QTextBrowser(this, "QTextBrowser");
    m_browser->setHScrollBarMode(QScrollView::AlwaysOff);
    m_text = m_info->at(0);
    addAutoChangeLine(m_text);
    m_browser->setText(*m_text);
    QPalette pal(m_browser->palette());         // not used
    pal.setColor(QColorGroup::Highlight, m_browser->backgroundColor());
    m_edit = 0;
    m_layout = new QVBoxLayout(this);
    m_layout->addWidget(m_browser);
    m_current = m_driver->m_current;
    m_sum = m_driver->m_sum;
    getConstExpMap(m_constExp);
}

void NK2FormView::acceptEditClose()
{
    m_editOpen = false;
}

void NK2FormView::dispFormulaCalc()
{
    if (m_edit) {
        delete m_edit;
        m_edit = 0;
    }
    getConstValMap(m_constVal);
    getConstExpMap(m_constExp);
    if (m_constExp->size() == 0)
        return;
    m_edit = new NK2FormulaEdit(m_constVal, m_constExp, this);
    m_editOpen = true;
    connect(m_edit, SIGNAL(closeEventAppend()), this, SLOT(acceptEditClose()));
    if (m_constExp->size() > 4)
        m_browser->setMaximumSize(320, 80);
    m_layout->addWidget(m_edit);
    m_edit->show();
}

void NK2FormView::dispCurrFormula(bool next)
{
    if (m_edit) {
        delete m_edit;
        m_edit = 0;
        delete m_browser;
        m_browser = 0;
        delete m_layout;
        m_layout = 0;
        m_browser = new QTextBrowser(this, "QTextBrowser");
        m_layout = new QVBoxLayout(this);
        m_layout->addWidget(m_browser);
        m_browser->show();
    }
    if (next)
        m_info = m_driver->getNextFormcal();
    else
        m_info = m_driver->getPreviousFormcal();
    m_text = m_info->at(0);
    addAutoChangeLine(m_text);
    m_browser->setText(*m_text);
    setButtonEnable();
    // the title bar with its buttons
    QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), false));
}

// For the text browser: \r to \n.
void NK2FormView::addAutoChangeLine(QString *text)
{
    QString line;
    char s[2];
    s[0] = 10;
    s[1] = 0;
    line = s;
    int pos;
    while ((pos = text->find('\r')) >= 0)
        text->replace(pos, 1, line);
}

void NK2FormView::setButtonEnable()
{
    m_text = m_info->at(2);
    m_text->ascii();
}

// The constants of a formula: one, NAME=VALUE.
void NK2FormView::getConstValMap(std::map<QString, QString> *map)
{
    m_text = m_info->at(1);
    map->clear();
    int pos = m_text->find('=');
    if (pos > 0) {
        QString name = m_text->left(pos);
        QString value = m_text->right(m_text->length() - pos - 1);
        map->insert(std::pair<QString, QString>(name, value));
    }
}

// The equations of a formula: VARIABLE=EXPRESSION, one in a line.
void NK2FormView::getConstExpMap(std::map<QString, QString> *map)
{
    char *name = new char[128];
    char *exp = new char[128];
    m_text = m_info->at(2);
    map->clear();
    const char *p = m_text->ascii();
    m_canCalc = false;
    if (*p) {
        int i = 0;
        while (p[i]) {
            int k = i;
            if (p[i] == '=') {
                k++;
                while (p[k] && p[k] != '\r')
                    k++;
                if (k - i == 1)
                    return; // nothing behind the =; the buffers are never deleted
                if (p[k] == 0)
                    break;
            }
            i = k + 1;
        }
        m_canCalc = true;
        bool isName = true;
        int n = 0;
        int m = 0;
        while (true) {
            if (*p == '\r') {
                name[n] = 0;
                exp[m] = 0;
                QString nameStr(name); // not used
                QString expStr(exp);
                map->insert(std::pair<QString, QString>(name, exp));
                isName = true;
                n = 0;
                m = 0;
                p++;
            } else if (*p == 0) {
                name[n] = 0;
                exp[m] = 0;
                QString nameStr(name); // not used
                QString expStr(exp);
                map->insert(std::pair<QString, QString>(name, exp));
                break;
            } else if (isName) {
                if (*p == '=') {
                    isName = false;
                    m = 0;
                } else
                    name[n++] = *p;
                p++;
            } else
                exp[m++] = *p++;
        }
    }
    delete name;
    delete exp;
}

bool NK2FormView::eventFilter(QObject *o, QEvent *e)
{
    if (e->type() == QEvent::KeyPress) {
        if (m_editOpen)
            return QObject::eventFilter(o, e);
        QKeyEvent *key = (QKeyEvent *)e;
        if (key->key() == Key_Up) {
            if (m_sum > 1 && m_current > 0) {
                dispCurrFormula(false);
                m_current = m_driver->m_current;
                getConstValMap(m_constVal);
                getConstExpMap(m_constExp);
                return true;
            }
        } else if (key->key() == Key_Down) {
            if (m_sum > 1 && m_current < m_sum - 1) {
                dispCurrFormula(true);
                m_current = m_driver->m_current;
                getConstValMap(m_constVal);
                getConstExpMap(m_constExp);
                return true;
            }
        }
    }
    return QObject::eventFilter(o, e);
}

void NK2FormView::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        if (m_sum > 1 && m_current < m_sum - 1) {
            dispCurrFormula(true);
            m_current = m_driver->m_current;
            getConstValMap(m_constVal);
            getConstExpMap(m_constExp);
        }
        break;
    case WindowDecorationInterface::ExtraB:
        if (m_sum > 1 && m_current > 0) {
            dispCurrFormula(false);
            m_current = m_driver->m_current;
            getConstValMap(m_constVal);
            getConstExpMap(m_constExp);
        }
        break;
    case WindowDecorationInterface::ExtraC:
        if (m_canCalc)
            dispFormulaCalc();
        break;
    default:
        break;
    }
}

int NK2FormView::GetButtonWidth(WindowDecorationInterface::Button b)
{
    if (b == WindowDecorationInterface::ExtraC)
        return 38;
    return 20;
}

int NK2FormView::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 2;
}

QImage NK2FormView::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString name;
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        if (m_sum > 1 && m_current < m_sum - 1) {
            name += QString((state & 1) && (state & 2) ? "next_clk.png" : "next.png");
        } else
            name += QString("next_gry.png");
        break;
    case WindowDecorationInterface::ExtraB:
        if (m_sum > 1 && m_current > 0) {
            name += QString((state & 1) && (state & 2) ? "previous_clk.png" : "previous.png");
        } else
            name += QString("previous_gry.png");
        break;
    case WindowDecorationInterface::ExtraC:
        if (m_canCalc) {
            name += QString((state & 1) && (state & 2) ? "calculate_clk.png" : "calculate.png");
        } else
            name += QString("calculate_gry.png");
        break;
    default:
        break;
    }
    return QImage(QPEApplication::qpeDir() + "/pics/np1000/formu/" + name);
}
