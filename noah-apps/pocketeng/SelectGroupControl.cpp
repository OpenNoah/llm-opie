#include "SelectGroupControl.h"

#include <qmessagebox.h>
#include <qtextcodec.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "ExerciseControl.h"
#include "LessonFile.h"
#include "SelectGroupUI.h"
#include "StudyControl.h"
#include "TestControl.h"
#include "TestWordSelector.h"
#include <qpe/noahrootfs.h>

SelectGroupControl::SelectGroupControl(List<Group> *groups, E_PL_FunctionMode mode)
    : m_mode(mode), m_groups(groups), m_ui(0)
{
    m_ui = new SelectGroupUI(m_groups, this, mode);
}

SelectGroupControl::~SelectGroupControl()
{
    if (m_ui)
        delete m_ui;
}

void SelectGroupControl::showView()
{
    m_ui->exec(false);
}

void SelectGroupControl::closeView()
{
    m_ui->close();
}

void SelectGroupControl::select(int index)
{
    Group *group = m_groups->list->at(index);
    if (group == 0) {
        printf("error:%s", __PRETTY_FUNCTION__);
        return;
    }
    QString package = group->ownerCategory()->ownerPackage()->getName();
    QString path = group->ownerCategory()->ownerPackage()->getPath();
    QString name = group->ownerCategory()->getName();
    if (group->ownerCategory()->ownerPackage()->getMID() != -1) {
        if (access(NOAH_PATH_C(path.local8Bit()), F_OK) != 0) {
            QMessageBox::information(0, QObject::tr("口袋英语"), QObject::tr("没有找到资源包\n请重新插入带有资源包的U盘/SD卡"));
            return;
        }
    } else {
        if (lessonMissing(name)) {
            QMessageBox::information(0, QObject::tr("口袋英语"), QObject::tr("U盘/SD卡没有找到\n请重新插入带有同步课件的U盘/SD卡"));
            return;
        }
    }
    if (m_mode == PL_Exercise) {
        ExerciseControl control(group);
        control.showView();
        if (m_ui)
            m_ui->updateView(m_groups);
    } else if (m_mode == PL_Study) {
        List<Division> *divisions = group->getDivisions();
        List<Word> *words = new List<Word>;
        for (Division *division = divisions->list->first(); division; division = divisions->list->next()) {
            List<Word> *part = division->getWords();
            List<Word> *unused = new List<Word>;
            part->list->setAutoDelete(FALSE);
            for (Word *word = part->list->first(); word; word = part->list->next())
                words->list->append(word);
            delete part;
            delete unused;
        }
        printf("word count for study:%d\n", words->list->count());
        words->list->first();
        StudyControl control(words);
        control.showView();
        delete words;
    } else if (m_mode == PL_Test) {
        List<Word> *words = new List<Word>;
        TestWordSelector selector;
        selector.select(words, group, 10);
        printf("word count for test:%d\n", words->list->count());
        if (words->list->count() == 0) {
            QMessageBox box(QObject::tr("提示"), QObject::tr("此分类的单词不适合进行测试，\n请选择单词或句子内容较短的分类。"),
                            QMessageBox::NoIcon, QMessageBox::Yes | QMessageBox::Default, 0, 0);
            box.exec();
        } else {
            words->list->first();
            printf("Test control begin\n");
            TestControl control(words);
            control.showView();
            printf("Test control end\n");
            delete words;
            if (m_ui) {
                printf("SelectGroupUI updateView begin\n");
                m_ui->updateView(m_groups);
                printf("SelectGroupUI updateView begin\n");
            }
        }
    }
}
