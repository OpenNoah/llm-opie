// NK2_ExamListWindow (see nk2examlistwindow.h).

#include "nk2examlistwindow.h"
#include <qaccel.h>
#include <qheader.h>
#include <qlayout.h>
#include <qtextcodec.h>
#include <dlfcn.h>
#include <stdio.h>
#include <string.h>
#include "askpublic.h"
#include "nk2playwindow.h"

static QString s_trial("(体验)");

NK2_ExamListItem::NK2_ExamListItem(const char *name, long offset, long size, QListView *parent)
    : QListViewItem(parent)
{
    m_exam.name = QTextCodec::codecForName("GBK")->toUnicode(name);
    m_exam.offset = offset;
    m_exam.size = size;
    setText(0, m_exam.name);
}

NK2_ExamListWindow::NK2_ExamListWindow(const char *path, std::vector<tagFolderItem> *files, QWidget *parent,
                                       const char *name)
    : EKQDialog(parent, name)
{
    m_path = path;
    m_files = files;
    m_registered = false;
    initUI();
    typedef int (*IsRegister)(QString path);
    IsRegister f = (IsRegister)dlsym(qview_handle, "NK2_IsRegister");
    if (!f)
        return;
    if (f(m_path) != 0) {
        m_registered = false;
        if (m_list->childCount() > 0) {
            QListViewItem *first = m_list->firstChild();
            m_list->setSelected(first, true);
            m_list->setCurrentItem(first);
            QString text = tr(s_trial) + first->text(0);
            first->setText(0, text);
        }
    } else {
        m_registered = true;
        if (m_list->childCount() > 0) {
            QListViewItem *first = m_list->firstChild();
            m_list->setSelected(first, true);
            m_list->setCurrentItem(first);
        }
    }
}

void NK2_ExamListWindow::initUI()
{
    setCaption(tr("经典试卷"));
    m_list = new QListView(this);
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(m_list);
    m_list->setSorting(-1);
    connect(m_list, SIGNAL(clicked( QListViewItem *)), this, SLOT(procItemClicked(QListViewItem *)));
    m_list->header()->hide();
    m_list->addColumn(tr("试卷名称"));
    QAccel *accel = new QAccel(this);
    accel->connectItem(accel->insertItem(Key_Escape), this, SLOT(close()));
    accel = new QAccel(this);
    accel->connectItem(accel->insertItem(Key_Enter), this, SLOT(procItemClicked()));
    loadData();
}

/* The entries are the names of the files without folder and ending */
void NK2_ExamListWindow::loadData()
{
    for (int i = m_files->size() - 1; i >= 0; i--) {
        tagFolderItem file = m_files->at(i);
        uint length = strlen(file.name);
        int start = 0;
        int end = length - 1;
        for (int j = end; j >= 0; j--) {
            if (file.name[j] == '/') {
                start = j + 1;
                break;
            }
            if (file.name[j] == '.' && end == length - 1)
                end = j - 1;
        }
        char name[256] = "";
        if (end >= 0)
            strncpy(name, &file.name[start], end - start + 1);
        new NK2_ExamListItem(name, file.offset, file.size, m_list);
    }
}

void NK2_ExamListWindow::procItemClicked(QListViewItem *item)
{
    if (!item) {
        puts("item is NULL");
        return;
    }
    procItemClicked();
}

void NK2_ExamListWindow::procItemClicked()
{
    if (!m_list->currentItem())
        return;
    if (!m_registered) {
        if (m_list->currentItem() != m_list->firstChild()) {
            typedef int (*DoRegister)(QString path, QWidget *parent);
            DoRegister f = (DoRegister)dlsym(qview_handle, "NK2_DoRegister");
            if (!f)
                return;
            if (f(m_path, this) != 0)
                return;
            m_registered = true;
            QListViewItem *first = m_list->firstChild();
            QString text = first->text(0);
            if (text.left(tr(s_trial).length()) == tr(s_trial))
                text = text.right(text.length() - tr(s_trial).length());
            first->setText(0, text);
        }
    }
    openExam(&((NK2_ExamListItem *)m_list->currentItem())->m_exam);
}

void NK2_ExamListWindow::openExam(tagExam *exam)
{
    NK2_PlayWindow::play(m_path.latin1(), exam->offset, exam->size, this);
}
