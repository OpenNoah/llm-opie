// YccAnswerEnding (see yccanswerending.h).

#include "yccanswerending.h"
#include <qlabel.h>
#include <qtimer.h>
#include "yccpublic.h"
#include "yccfileread.h"
#include "yccbutton.h"
#include "yccendinglookqustion.h"

using namespace std;

extern int costTime;

YccAnswerEnding::YccAnswerEnding(QWidget *parent, QString title, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, title, modal, f, hasTaskBar)
{
    QString text;
    int num = 0;
    int row = 0;
    text = "答题结果";
    if (defaultType == YCC_MNKS)
        text += "共用时" + QString::number(costTime) + "分钟";
    setCaption(YCC_GBK(text));
    for (unsigned int i = 0; i < tId.num; i++) {
        for (int j = 0; j < 32; j++)
            tId.fdr[i].state[j] = -1;
    }
    if (defaultType == YCC_MNKS) {
        for (unsigned int i = 0; i < tId.num; i++)
            addButOneFile(i, &num, &row);
    } else {
        addButOneFile(tId.theFileNum, &num, &row);
    }
    connect(&m_group, SIGNAL(pressed (int )), this, SLOT(selectOne(int)));
    showMaximized();
}

YccAnswerEnding::~YccAnswerEnding()
{
}

// Adds a number and a button for each question of a text, five in a row.
void YccAnswerEnding::addButOneFile(int file, int *num, int *row)
{
    QString text;
    for (unsigned int i = 0; i < tId.fdr[file].num; i++) {
        if (tId.fdr[file].AT[i] == tId.fdr[file].AD[i] && tId.fdr[file].AT[i] != 0) {
            YCC_LOAD(m_normal, "RIGHT.png");
            YCC_LOAD(m_pressed, "RIGHT.png");
        } else {
            YCC_LOAD(m_normal, "WRONG.png");
            YCC_LOAD(m_pressed, "WRONG.png");
        }
        tId.fdr[file].state[i] = *num;
        text = QString::number(file + 1) + "." + QString::number(i + 1);
        m_labels[*num] = new QLabel(this);
        m_labels[*num]->setGeometry(*num % 5 * 64, *row * 22, 30, m_normal.height());
        m_labels[*num]->setText(text);
        m_buts[*num] = new yccButton(m_normal, m_pressed, "", this);
        m_buts[*num]->setGeometry(*num % 5 * 64 + m_labels[*num]->width() + 4, *row * 22, m_normal.width(), m_normal.height());
        m_group.insert(m_buts[*num]);
        (*num)++;
        if (*num % 5 == 0)
            (*row)++;
    }
}

// Shows a question again; its button is the number of the question.
void YccAnswerEnding::selectOne(int question)
{
    for (unsigned int i = 0; i < tId.num; i++) {
        for (unsigned int j = 0; j < tId.fdr[i].num; j++) {
            if (tId.fdr[i].state[j] == question) {
                tId.theFileNum = i;
                tId.fdr[i].theNum = j;
                cout << "tId.theFileNum==" << tId.theFileNum << endl;
                cout << "tId.fdr[i].theNum==" << tId.fdr[i].theNum << endl;
                YccEndingLookQustion form(this, QString::null, FALSE, WType_TopLevel, FALSE);
                form.setName("lookQuestion");
                form.exec(FALSE);
                if (form.getReturn() == 1)
                    afreshAnswerEndFun();
                return;
            }
        }
    }
}

// The question was answered again: a new button for it.
void YccAnswerEnding::afreshAnswerEndFun()
{
    int i = tId.fdr[tId.theFileNum].theNum;
    int butIndex = tId.fdr[tId.theFileNum].state[i];
    cout << "*******i==" << i << endl;
    cout << "*******butIndex == " << butIndex << endl;
    cout << "tId.theFileNum==" << QString::number(tId.theFileNum).latin1() << endl;
    cout << "tId.fdr[tId.theFileNum].AT[i] == " << QString::number(tId.fdr[tId.theFileNum].AT[i]).latin1() << endl;
    cout << "tId.fdr[tId.theFileNum].AD[i] == " << QString::number(tId.fdr[tId.theFileNum].AD[i]).latin1() << endl;
    if (tId.fdr[tId.theFileNum].AT[i] == tId.fdr[tId.theFileNum].AD[i]) {
        YCC_LOAD(m_normal, "RIGHT.png");
        YCC_LOAD(m_pressed, "RIGHT.png");
    } else {
        YCC_LOAD(m_normal, "WRONG.png");
        YCC_LOAD(m_pressed, "WRONG.png");
    }
    m_group.remove(m_buts[butIndex]);
    if (m_buts[butIndex])
        delete m_buts[butIndex];
    m_buts[butIndex] = NULL;
    m_buts[butIndex] = new yccButton(m_normal, m_pressed, "", this);
    m_buts[butIndex]->setGeometry(butIndex % 5 * 64 + m_labels[butIndex]->width() + 4, butIndex / 5 * 22, m_normal.width(),
                                  m_normal.height());
    m_group.insert(m_buts[butIndex], butIndex);
    m_buts[butIndex]->show();
}
