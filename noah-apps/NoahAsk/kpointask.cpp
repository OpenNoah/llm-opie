// KPointAsk (see kpointask.h).

#include "kpointask.h"
#include <qapplication.h>
#include <qcombobox.h>
#include <qhbox.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qpixmap.h>
#include <qvbox.h>
#include "askpublic.h"
#include "mylineedit.h"

KPointAsk::KPointAsk(QWidget *parent, char *name)
    : EditBase(parent, name)
{
    QPixmap background(320, 100);
    background.fill(parentWidget(), 0, 114);
    setBackgroundPixmap(background);
    QFontMetrics fm(fontMetrics());
    int w = fm.maxWidth();
    QHBoxLayout *layout = new QHBoxLayout(this);
    QVBox *box = new QVBox(this);
    box->setBackgroundOrigin(ParentOrigin);
    box->setBackgroundPixmap(background);
    box->setSpacing(5);
    layout->addWidget(box);
    m_buttons->setFixedWidth(80);
    layout->addWidget(m_buttons);
    QHBox *wordBox = new QHBox(box);
    wordBox->setBackgroundOrigin(ParentOrigin);
    wordBox->setBackgroundPixmap(background);
    m_wordLabel = new QLabel(tr("key word"), wordBox);
    m_wordLabel->setBackgroundOrigin(ParentOrigin);
    m_wordLabel->setBackgroundPixmap(background);
    m_wordLabel->setAlignment(AlignCenter);
    m_wordLabel->setFixedWidth(w * 3 + 20);
    m_word = new MyLineEdit(wordBox);
    m_word->setFixedSize(160, 24);
    m_word->setDefInputMethods(29, 0);
    QHBox *hardBox = new QHBox(box);
    hardBox->setBackgroundOrigin(ParentOrigin);
    hardBox->setBackgroundPixmap(background);
    m_hardLabel = new QLabel(tr("hard"), hardBox);
    m_hardLabel->setBackgroundOrigin(ParentOrigin);
    m_hardLabel->setBackgroundPixmap(background);
    m_hardLabel->setAlignment(AlignCenter);
    m_hardLabel->setFixedWidth(w * 3 + 20);
    m_hard = new QComboBox(hardBox);
    m_hard->insertItem(tr("all"));
    m_hard->insertItem(tr("easy"));
    m_hard->insertItem(tr("easier"));
    m_hard->insertItem(tr("harder"));
    m_hard->insertItem(tr("middle"));
    m_hard->insertItem(tr("hardest"));
    m_hard->setFixedWidth(160);
}

KPointAsk::~KPointAsk()
{
    if (m_wordLabel) {
        delete m_wordLabel;
        m_wordLabel = 0;
    }
    if (m_word) {
        delete m_word;
        m_word = 0;
    }
    if (m_hardLabel) {
        delete m_hardLabel;
        m_hardLabel = 0;
    }
    if (m_hard) {
        delete m_hard;
        m_hard = 0;
    }
}

void KPointAsk::setFocus()
{
    if (m_word)
        m_word->setFocus();
}

void KPointAsk::paintEvent(QPaintEvent *e)
{
    QWidget::paintEvent(e);
}

int KPointAsk::HardNum()
{
    return m_hard->currentItem();
}

void KPointAsk::clear()
{
    m_word->clear();
    m_word->setFocus();
}

void KPointAsk::delete_clk()
{
    if (m_word->cursorPosition() == 0)
        QApplication::sendEvent(m_word, new QKeyEvent(QEvent::KeyPress, Key_Delete, 0, 0));
    else
        QApplication::sendEvent(m_word, new QKeyEvent(QEvent::KeyPress, Key_Backspace, 0, 0));
}

void KPointAsk::StartSearch()
{
    QString text = m_word->text();
    emit StartAskSignal(!text.isEmpty(), text);
}
