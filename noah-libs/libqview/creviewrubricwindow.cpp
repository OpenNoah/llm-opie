// CReviewRubricWindow: the questions of a list, one after the other (libqview.so).
#include "creviewrubricwindow.h"

#include <stdio.h>
#include <string.h>

#include <qregexp.h>
#include <qtextcodec.h>

#include "../libprecise/precise.h"
#include "../libprecise/readzip.h"
#include "../../noah-apps/nk2public/src/tqcrypt.h"
#include "qview.h"
#include "vmqskinbutton.h"

CReviewRubricWindow::~CReviewRubricWindow()
{
    if (rubric) {
        delete rubric;
        rubric = NULL;
    }
}

void CReviewRubricWindow::slot_piror()
{
    if (current != 0) {
        current--;
        load();
    }
}

void CReviewRubricWindow::slot_next()
{
    if (current != list->count() - 1) {
        current++;
        load();
    }
}

void CReviewRubricWindow::showEvent(QShowEvent *e)
{
    QWidget::showEvent(e);
    load();
}

void CReviewRubricWindow::load()
{
    CReviewItem *item = list->at(current);
    int offset, size;
    if (getRubric(item, &offset, &size)) {
        loadRubric(item->file, offset, size, rubric, true);
        loadContent(rubric->text);
    } else {
        rubric->id = QString::null;
        rubric->text = QString::null;
        rubric->answer = QString::null;
        rubric->subject = QString::null;
        rubric->grade = QString::null;
        rubric->term = QString::null;
        rubric->type = QString::null;
        rubric->answerType = 0;
        rubric->bloom = QString::null;
        rubric->difficulty = QString::null;
        rubric->importance = QString::null;
        rubric->time = QString::null;
        rubric->score = QString::null;
        rubric->cueType = 0;
        rubric->cue = QString::null;
        rubric->parseType = 0;
        rubric->parse = QString::null;
        rubric->detailType = 0;
        rubric->detail = QString::null;
        rubric->similar.clear();
        rubric->strategies.clear();
        rubric->only = QString::null;
        for (int i = 0; i < KNOWLEDGE_POINTS; i++) {
            rubric->points[i].kpid = QString::null;
            rubric->points[i].name = QString::null;
            rubric->points[i].film = QString::null;
        }
        QString text = "";
        if (!item || item->file == QString::null)
            text = tr("未发现试题包文件");
        else
            text = tr("试题包中未找到该试题");
        loadContent(text);
    }
    showButtons();
    btnKin->hide();
    showButtonBar();
    setCaption(tr("第%1题(共%2题)").arg(current + 1).arg(list->count()));
    hasNext = current + 1 < list->count();
    hasPrior = current > 0;
}

// The place of the question in its pack; the questions are in the order of their numbers
int CReviewRubricWindow::getRubric(CReviewItem *item, int *offset, int *size)
{
    if (!item || item->file == QString::null)
        return 0;
    if (!gs_loadZip(item->file.latin1()) || !gs_zipFileList)
        return 0;
    int indexOffset = 0, indexSize = 0, dataOffset = 0, dataSize = 0;
    if (gs_zipFileList->search_file("topic.math/sort_id.index", &indexOffset, &indexSize) != 0)
        return 0;
    if (gs_zipFileList->search_file("topic.math/data", &dataOffset, &dataSize) != 0)
        return 0;
    FILE *f = fopen(item->file.latin1(), "rb");
    if (!f)
        return 0;
    int found = 0;
    fseek(f, indexOffset, SEEK_SET);
    int n;
    fread(&n, 4, 1, f);
    int *offsets = new int[n];
    int *sizes = new int[n];
    for (int i = 0; i < n; i++) {
        fread(&offsets[i], 4, 1, f);
        fread(&sizes[i], 4, 1, f);
    }
    int low = 0, high = n - 1;
    while (low <= high) {
        int middle = (low + high) / 2;
        fseek(f, offsets[middle] + dataOffset, SEEK_SET);
        char *buf = new char[sizes[middle] + 1];
        memset(buf, 0, sizes[middle] + 1);
        fread(buf, 1, sizes[middle], f);
        decrypt_one_tq((unsigned char *)buf, offsets[middle], sizes[middle]);
        QString text = QTextCodec::codecForName("GBK")->toUnicode(buf, sizes[middle]);
        int from = text.find(QRegExp("qid"));
        from = text.find('"', from);
        int to = text.find('"', from + 1);
        QString id = text.mid(from + 1, to - from - 1);
        if (item->id == id) {
            // RE: vendor: buf is not freed here
            *offset = offsets[middle] + dataOffset;
            *size = sizes[middle];
            found = 1;
            break;
        }
        if (item->id < id)
            high = middle - 1;
        else
            low = middle + 1;
        delete[] buf;
    }
    delete[] offsets;
    delete[] sizes;
    fclose(f);
    return found;
}

CReviewRubricWindow::CReviewRubricWindow(QList<CReviewItem> *l, int i, bool f, QWidget *parent, const char *name)
    : CTrunkWindow(0, parent, name)
{
    current = i;
    list = l;
    favorite = f;
    rubric = new CRubric;
    initUI();
}

void CReviewRubricWindow::initUI()
{
    btnKin->hide();
    if (favorite)
        SetCustomButtons(4);
    else
        SetCustomButtons(3);
}
