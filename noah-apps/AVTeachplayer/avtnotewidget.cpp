#include <qsignal.h>                  // not needed
#include "avtnotewidget.h"
#include <qapplication.h>
#include <qiconset.h>
#include <qlayout.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qpopupmenu.h>
#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include "captureword.h"
#include "dictquery.h"

static const QString s_picPath = QString(getenv("OPIEDIR")) + "/pics/np1000/AVTeach/";
static const QColor s_colors[] = { Qt::red, Qt::green, Qt::blue, Qt::darkRed, Qt::gray };

static inline QPixmap loadPic(const QString &name)
{
    return QPixmap(s_picPath + name + ".png");
}

AVTTextView::AVTTextView(QWidget *parent, const char *name)
    : MyQTextView(parent, name)
{
    moving = FALSE;
}

void AVTTextView::viewportMousePressEvent(QMouseEvent *e)
{
    MyQTextView::viewportMousePressEvent(e);
    moving = FALSE;
    if (widget->state == AVTNoteWidget::Mark) {
        QPoint p;
        p.rx() = e->x() + contentsX();
        p.ry() = e->y() + contentsY();
        if (widget->tool == TOOL_ERASER) {
            emit deleteMark(p);
        } else if (widget->tool != 0) {
            note.tool = widget->tool;
            note.points.resize(1);
            note.points.setPoint(0, p);
        }
    }
}

void AVTTextView::viewportMouseReleaseEvent(QMouseEvent *e)
{
    MyQTextView::viewportMouseReleaseEvent(e);
    moving = FALSE;
    if (widget->state == AVTNoteWidget::Mark) {
        if (widget->tool != TOOL_ERASER && widget->tool != 0) {
            emit marked();
            repaintLast();
        }
    } else if (hasSelectedText()) {
        emit selected(e->pos());
    }
}

void AVTTextView::viewportMouseMoveEvent(QMouseEvent *e)
{
    MyQTextView::viewportMouseMoveEvent(e);
    moving = TRUE;
    if (widget->state == AVTNoteWidget::Mark) {
        if (widget->tool != TOOL_ERASER && widget->tool != 0) {
            int n = note.points.size();
            if (note.points.resize(n + 1)) {
                note.points.setPoint(n, e->x() + contentsX(), e->y() + contentsY());
                repaintLast();
            }
        }
    }
}

void AVTTextView::repaintLast()
{
    QRect r = note.lastRect();
    r.moveTopLeft(contentsToViewport(r.topLeft()));
    viewport()->update(r);
}

void AVTTextView::reshow(const QRect &rect)
{
    if (rect.isNull()) {
        viewport()->update();
    } else {
        QRect r = rect;
        r.moveTopLeft(contentsToViewport(r.topLeft()));
        viewport()->update(r);
    }
}

void AVTTextView::drawContentsOffset(QPainter *p, int ox, int oy, int cx, int cy, int cw, int ch)
{
    MyQTextView::drawContentsOffset(p, ox, oy, cx, cy, cw, ch);
    drawMark(p, ox, oy, cw, ch);
}

void AVTTextView::drawMark(QPainter *p, int ox, int oy, int, int)
{
    if (widget->state == AVTNoteWidget::ReadOnly)
        return;
    p->save();
    p->translate(-ox, -oy);
    for (int i = 0; i < (int)notes->count(); i++)
        drawAMark(p, notes->at(i));
    if (moving)
        drawAMark(p, &note);
    p->restore();
}

void AVTTextView::drawAMark(QPainter *p, AVTNote *note)
{
    int tool = note->tool;
    QPointArray points = note->points;
    int n = points.size();
    int color;
    if (tool == TOOL_PEN) {
        p->setRasterOp(Qt::OrROP);
        color = 0;
    } else {
        p->setRasterOp(Qt::XorROP);
        color = 2;
    }
    if (n >= 2) {
        p->setPen(QPen(s_colors[color], note->penWidth()));
        p->drawPolyline(points);
    } else if (n == 1) {
        p->setBrush(s_colors[color]);
        p->setPen(QPen(s_colors[color], 1));
        p->drawEllipse(note->boundingRect());
    }
}

void AVTTextView::keyPressEvent(QKeyEvent *e)
{
    if (!e)
        return;
    QScrollBar *bar = verticalScrollBar();
    switch (e->key()) {
    case Qt::Key_Up:
        bar->subtractLine();
        break;
    case Qt::Key_Down:
        bar->addLine();
        break;
    case Qt::Key_Prior:
    case Qt::Key_F9:
        bar->subtractPage();
        break;
    case Qt::Key_Next:
    case Qt::Key_F10:
        bar->addPage();
        break;
    }
    QWidget::keyPressEvent(e);
}

AVTNoteWidget::AVTNoteWidget(QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f)
{
    tool = TOOL_PEN;
    state = Mark;
    driver = new AVTNoteDriver;
    note = 0;
    initUI();
}

AVTNoteWidget::~AVTNoteWidget()
{
    if (driver) {
        driver->saveNoteList();
        delete driver;
    }
    delete note;
}

void AVTNoteWidget::initUI()
{
    view = new AVTTextView(this);
#ifdef NOAH_HOST_RESIZE         // the text's margin depends on it
    view->resize(320, view->height());
#else
    view->setFixedWidth(320);
#endif
    view->setTextFormat(Qt::RichText);
    view->setLineWidth(1);
    view->setPaper(QBrush(Qt::white));
    view->setEnabled(TRUE);
    view->notes = driver->noteList();
    view->widget = this;
    QFont font("noah", 16);
    view->setFont(font);
    view->setCanDoSelection(FALSE);
    connect(view, SIGNAL(marked()), this, SLOT(addMark()));
    connect(view, SIGNAL(deleteMark(const QPoint &)), this, SLOT(deleteMark(const QPoint &)));
    connect(view, SIGNAL(selected(const QPoint &)), this, SLOT(procSelectedText(const QPoint &)));

    toolFrame = new QFrame(this);
    toolFrame->setMargin(2);
    toolFrame->setLineWidth(2);
    QFont f(this->font());
    f.setPointSize(16);
    setFont(f);
    actionBtn = new QPushButton(loadPic("ReadeHide"), tr("隐藏笔记"), toolFrame);
    actionBtn->setFixedSize(90, 30);
    connect(actionBtn, SIGNAL(clicked()), this, SLOT(actActionBtn()));
    penBtn = new QPushButton(loadPic("PenR"), tr("画笔"), toolFrame);
    penBtn->setFixedSize(75, 30);
    connect(penBtn, SIGNAL(clicked()), this, SLOT(actPenBtn()));
    fluBtn = new QPushButton(loadPic("LightPen"), tr("荧光笔"), toolFrame);
    fluBtn->setFixedSize(75, 30);
    connect(fluBtn, SIGNAL(clicked()), this, SLOT(actFluBtn()));
    eraserBtn = new QPushButton(loadPic("Eraser"), tr("橡皮擦"), toolFrame);
    eraserBtn->setFixedSize(75, 30);
    connect(eraserBtn, SIGNAL(clicked()), this, SLOT(actEraserBtn()));
    videoBtn = 0;

    QHBoxLayout *hbox = new QHBoxLayout(toolFrame);
    hbox->addWidget(actionBtn);
    hbox->addWidget(penBtn);
    hbox->addWidget(fluBtn);
    hbox->addWidget(eraserBtn);
    hbox->addStretch();
    QVBoxLayout *vbox = new QVBoxLayout(this);
    vbox->addWidget(view);
    vbox->addWidget(toolFrame);
    changeToolBtnState();
    setFocusProxy(view);
    view->setFocus();
}

void AVTNoteWidget::changeToolBtnState()
{
    penBtn->setDown(tool == TOOL_PEN);
    fluBtn->setDown(tool == TOOL_FLU);
    eraserBtn->setDown(tool == TOOL_ERASER);
    if (state == Mark) {
        penBtn->show();
        fluBtn->show();
        eraserBtn->show();
    } else {
        penBtn->hide();
        fluBtn->hide();
        eraserBtn->hide();
    }
}

void AVTNoteWidget::actActionBtn()
{
    if (state == Mark) {
        state = ReadOnly;
        actionBtn->setIconSet(loadPic("ReadeOnly"));
        actionBtn->setText(tr("显示笔记"));
        view->setCanDoSelection(TRUE);
    } else {
        state = Mark;
        actionBtn->setIconSet(loadPic("ReadeHide"));
        actionBtn->setText(tr("隐藏笔记"));
        view->setCanDoSelection(FALSE);
    }
    changeToolBtnState();
    view->reshow();
}

void AVTNoteWidget::actPenBtn()
{
    if (tool != TOOL_PEN)
        tool = TOOL_PEN;
    changeToolBtnState();
}

void AVTNoteWidget::actFluBtn()
{
    if (tool != TOOL_FLU)
        tool = TOOL_FLU;
    changeToolBtnState();
}

void AVTNoteWidget::actEraserBtn()
{
    if (tool != TOOL_ERASER)
        tool = TOOL_ERASER;
    changeToolBtnState();
}

void AVTNoteWidget::addMark()
{
    AVTNote *n = new AVTNote;
    n->tool = tool;
    n->points = view->note.points.copy();
    n->optimize();
    driver->addNote(n);
}

void AVTNoteWidget::deleteMark(const QPoint &p)
{
    QList<AVTNote> *list = driver->noteList();
    AVTNote *n = list->first();
    while (n) {
        if (n->contains(p))
            break;
        n = list->next();
    }
    if (n) {
        QRect r = n->boundingRect();
        driver->delNote(n);
        view->reshow(r);
    }
}

void AVTNoteWidget::setText(const QString &text)
{
    if (text.length() < 80)
        view->setText(QString("<center>") + text + QString("</center>"));
    else
        view->setText(text);
}

QString AVTNoteWidget::text()
{
    return view->text();
}

void AVTNoteWidget::loadNotes(const QString &fileName, const QString &flag)
{
#ifdef NOAH_HOST_RESIZE         // the strokes are places in the text: its lines must not change
    view->setFixedWidth(320);
#endif
    driver->setDataFileName(fileName);
    driver->loadNoteList(flag);
    view->reshow(QRect());
}

void AVTNoteWidget::hideVideoButton()
{
}

void AVTNoteWidget::hideControlButtons()
{
    toolFrame->hide();
    if (state == Mark)
        actActionBtn();
}

void AVTNoteWidget::procSelectedText(const QPoint &p)
{
    QString text = view->selectedText().stripWhiteSpace();
    if (text == "" || text == QString::null)
        return;
    QRect r(0, 0, 80, 16);
    QPoint pos = p;
    QPopupMenu menu(this);
    menu.insertItem(tr("屏幕取词"), 101, 0);
    menu.insertItem(tr("双向翻译"), 102, 1);
    int ret = menu.exec(pos);
    if (ret == 101)
        procCaptureWord(text, r, pos);
    else if (ret == 102)
        procTranslate(text);
    else
        printf(">>>>>>>>>ret:%d<<<<<<<<<<<<\n", ret);
}

void AVTNoteWidget::procCaptureWord(const QString &word, const QRect &rect, const QPoint &pos)
{
    CaptureWord dlg(word, rect, pos, this, "CaptureWord", TRUE);
    dlg.exec(false);
}

void AVTNoteWidget::procTranslate(const QString &str)
{
    QString text = str.stripWhiteSpace();
    if (text == "" || text == QString::null)
        return;
    DictQueryClient::Query(text, (E_NM_DICTNAME)59);
}
