#include <qcheckbox.h>
#include <qlayout.h>
#include <qobjectlist.h>
#include <qpalette.h>
#include <qpushbutton.h>
#include <qtextcodec.h>
#include "answerpanel.h"
#include "avtglobal.h"
#include "nk2pub.h"

/* answer: the user's, if the question was shown before */
AnswerPanel::AnswerPanel(int type, QString answer, QWidget *parent, const char *name)
    : QWidget(parent, name)
{
    m_answer = QString::null;
    m_type = type;
    QPalette pal(palette());
    pal.setColor(QPalette::Disabled, QColorGroup::Text, Qt::gray);
    QHBoxLayout *layout = new QHBoxLayout(this);
    if (m_type == Single) {
        QPushButton *a = new QPushButton("A", this, "A");
        QPushButton *b = new QPushButton("B", this, "B");
        QPushButton *c = new QPushButton("C", this, "C");
        QPushButton *d = new QPushButton("D", this, "D");
        a->setPalette(pal);
        b->setPalette(pal);
        c->setPalette(pal);
        d->setPalette(pal);
        a->setFixedSize(24, 24);
        b->setFixedSize(24, 24);
        c->setFixedSize(24, 24);
        d->setFixedSize(24, 24);
        a->setToggleButton(true);
        b->setToggleButton(true);
        c->setToggleButton(true);
        d->setToggleButton(true);
        layout->addWidget(a);
        layout->addWidget(b);
        layout->addWidget(c);
        layout->addWidget(d);
        connect(a, SIGNAL(clicked()), this, SLOT(choiceclicked()));
        connect(b, SIGNAL(clicked()), this, SLOT(choiceclicked()));
        connect(c, SIGNAL(clicked()), this, SLOT(choiceclicked()));
        connect(d, SIGNAL(clicked()), this, SLOT(choiceclicked()));
        if (answer != QString::null && answer != "") {
            QPushButton *button = (QPushButton *)child(QTextCodec::codecForName("GBK")->fromUnicode(answer));
            if (button)
                button->setOn(true);
        }
    } else if (m_type == Judge) {
        QPushButton *right = new QPushButton(tr("正确"), this, QTextCodec::codecForName("GBK")->fromUnicode(tr("正确")));
        QPushButton *wrong = new QPushButton(tr("错误"), this, QTextCodec::codecForName("GBK")->fromUnicode(tr("错误")));
        right->setPalette(pal);
        wrong->setPalette(pal);
        right->setFixedSize(48, 26);
        wrong->setFixedSize(48, 26);
        right->setToggleButton(true);
        wrong->setToggleButton(true);
        layout->addWidget(right);
        layout->addWidget(wrong);
        connect(right, SIGNAL(clicked()), this, SLOT(choiceclicked()));
        connect(wrong, SIGNAL(clicked()), this, SLOT(choiceclicked()));
        if (answer != QString::null && answer != "") {
            QPushButton *button = (QPushButton *)child(QTextCodec::codecForName("GBK")->fromUnicode(answer));
            if (button)
                button->setOn(true);
        }
    } else if (m_type == Multi) {
        QCheckBox *a = new QCheckBox("A", this, "A");
        QCheckBox *b = new QCheckBox("B", this, "B");
        QCheckBox *c = new QCheckBox("C", this, "C");
        QCheckBox *d = new QCheckBox("D", this, "D");
        a->setText("A");
        b->setText("B");
        c->setText("C");
        d->setText("D");
        a->setPalette(pal);
        b->setPalette(pal);
        c->setPalette(pal);
        d->setPalette(pal);
        a->setFixedSize(32, 24);
        b->setFixedSize(32, 24);
        c->setFixedSize(32, 24);
        d->setFixedSize(32, 24);
        layout->addWidget(a);
        layout->addWidget(b);
        layout->addWidget(c);
        layout->addWidget(d);
        connect(a, SIGNAL(clicked()), this, SLOT(choiceclicked()));
        connect(b, SIGNAL(clicked()), this, SLOT(choiceclicked()));
        connect(c, SIGNAL(clicked()), this, SLOT(choiceclicked()));
        connect(d, SIGNAL(clicked()), this, SLOT(choiceclicked()));
        if (answer != QString::null && answer != "") {
            for (int i = 0; i < answer.length(); i++) {
                QString s(answer.at(i));
                QCheckBox *box = (QCheckBox *)child(QTextCodec::codecForName("GBK")->fromUnicode(s));
                if (box)
                    box->setChecked(true);
            }
        }
    }
}

AnswerPanel::~AnswerPanel()
{
}

void AnswerPanel::setBackgroundPixmap(const QPixmap &pixmap)
{
    QWidget::setBackgroundPixmap(pixmap);
    QObjectList *list = queryList("QWidget", 0, true, true);        // Vendor bug: never deleted
    for (QObject *o = list->first(); o; o = list->next()) {
        if (o->isWidgetType()) {
            ((QWidget *)o)->setBackgroundPixmap(*backgroundPixmap());
            ((QWidget *)o)->setBackgroundOrigin(QWidget::ParentOrigin);
        }
    }
#ifndef __mips__
    delete list;
#endif
}

void AnswerPanel::choiceclicked()
{
    if (m_type == Single || m_type == Judge) {
        m_answer = QTextCodec::codecForName("GBK")->toUnicode(sender()->name());
        emit answer(m_answer);
    } else if (m_type == Multi) {
        m_answer = "";
        QCheckBox *box;
        box = (QCheckBox *)child("A");
        if (box && box->isChecked())
            m_answer += "A";
        box = (QCheckBox *)child("B");
        if (box && box->isChecked())
            m_answer += "B";
        box = (QCheckBox *)child("C");
        if (box && box->isChecked())
            m_answer += "C";
        box = (QCheckBox *)child("D");
        if (box && box->isChecked())
            m_answer += "D";
        emit multiselected(m_answer);
    }
}
