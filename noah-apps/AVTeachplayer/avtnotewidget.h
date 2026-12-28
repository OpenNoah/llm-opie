#ifndef AVTNOTEWIDGET_H
#define AVTNOTEWIDGET_H

#include <qframe.h>
#include <qpushbutton.h>
#include <qwidget.h>
#include "avtnote.h"
#include "myqtextview.h"

class AVTTextView;

/* The text with the buttons of the notes */
class AVTNoteWidget : public QWidget
{
    Q_OBJECT
public:
    enum { Mark = 1, ReadOnly = 2 };

    AVTNoteWidget(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~AVTNoteWidget();

    void setText(const QString &text);
    QString text();
    void loadNotes(const QString &fileName, const QString &flag);
    void hideVideoButton();
    void hideControlButtons();

signals:
    void videoButtonClicked();

private slots:
    void actActionBtn();
    void actPenBtn();
    void actFluBtn();
    void actEraserBtn();
    void deleteMark(const QPoint &);
    void addMark();
    void procTranslate(const QString &);
    void procCaptureWord(const QString &, const QRect &, const QPoint &);
    void procSelectedText(const QPoint &);

private:
    void initUI();
    void changeToolBtnState();

public:
    AVTTextView *view;
    QFrame *toolFrame;
    QPushButton *actionBtn;
    QPushButton *penBtn;
    QPushButton *fluBtn;
    QPushButton *eraserBtn;
    QPushButton *videoBtn;
    AVTNoteDriver *driver;
    AVTNote *note;
    int tool;
    int state;
};

/* The text with the notes over it */
class AVTTextView : public MyQTextView
{
    Q_OBJECT
public:
    AVTTextView(QWidget *parent = 0, const char *name = 0);
    void reshow(const QRect &r = QRect());

    bool moving;
    QList<AVTNote> *notes;
    AVTNoteWidget *widget;
    AVTNote note;               // the one being drawn

signals:
    void marked();
    void deleteMark(const QPoint &);
    void selected(const QPoint &);

protected:
    void viewportMousePressEvent(QMouseEvent *);
    void viewportMouseReleaseEvent(QMouseEvent *);
    void viewportMouseMoveEvent(QMouseEvent *);
    void drawContentsOffset(QPainter *, int ox, int oy, int cx, int cy, int cw, int ch);
    void keyPressEvent(QKeyEvent *);

private:
    void repaintLast();
    void drawAMark(QPainter *p, AVTNote *note);
    void drawMark(QPainter *p, int ox, int oy, int cw, int ch);
};

#endif
