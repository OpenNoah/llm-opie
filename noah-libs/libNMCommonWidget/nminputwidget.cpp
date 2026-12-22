/*
 * nminputwidget.cpp: NMInputWidget. The text typed in any input widget is
 * kept in commonText (resetCommonText puts it back). FuzzyKeyEater keeps
 * the fuzzy-search characters '?' and '*' out of an empty line.
 */
#include "nminputwidget.h"
#include "nmlineedit.h"
#include "nmcommondefs.h"

#include <qpixmap.h>
#include <qpainter.h>
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahresize.h>
#endif

/* Eats '?' and '*' key presses while the line is empty. All inline: the
   vendor emits its vtable and functions as weak symbols here. */
class FuzzyKeyEater : public QObject
{
public:
    FuzzyKeyEater(NMLineEdit *edit, QObject *parent = 0, const char *name = 0)
        : QObject(parent, name), m_edit(edit) {}

protected:
    bool eventFilter(QObject *, QEvent *e)
    {
        if (e->type() == QEvent::KeyPress) {
            if (m_edit->text().isEmpty()) {
                QKeyEvent *k = (QKeyEvent *)e;
                if (k->ascii() == '?')
                    return TRUE;
                return k->ascii() == '*';
            }
        }
        return FALSE;
    }

private:
    NMLineEdit *m_edit;
};

struct NMInputWidgetPrivate
{
#ifdef NOAH_HOST_RESIZE
    NMInputWidgetPrivate() : keyEater(0), stretch(0) {}
    ~NMInputWidgetPrivate() { delete stretch; }
#else
    NMInputWidgetPrivate() : keyEater(0) {}
#endif
    FuzzyKeyEater *keyEater;
#ifdef NOAH_HOST_RESIZE
    NoahStretch *stretch;
#endif
};

/* Initialised from a null char pointer: the vendor's static initialiser calls
   QString(const char *) with 0 (not the inline default constructor). */
QString NMInputWidget::commonText = 0;

void NMInputWidget::setText(const QString &text)
{
    m_edit->setText(text);
}

void NMInputWidget::setMaxLength(int len)
{
    m_edit->setMaxLength(len);
}

void NMInputWidget::setLabelText(const QString &text)
{
    setCaption(text);
}

QString NMInputWidget::text()
{
    return m_edit->text();
}

NMInputWidget::~NMInputWidget()
{
    if (m_edit) {
        delete m_edit;
        m_edit = 0;
    }
    if (d) {
        delete d;
        d = 0;
    }
}

void NMInputWidget::clear()
{
    m_edit->clear();
}

void NMInputWidget::resetCommonText()
{
    if (commonText != 0)
        m_edit->setText(commonText);
}

void NMInputWidget::drawBackground(QPainter &p)
{
    QFontMetrics fm(p.font());
    p.drawText(4, (fm.height() + 30) / 2, caption());
}

NMInputWidget::NMInputWidget(QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f), m_edit(0), d(0)
{
    setFixedSize(320, 30);
    setBackgroundPixmap(QPixmap(Dict_qembed_findData("/pics/np1000/dict/DICT_INPUT_BG.png")));
    setCaption(tr("input:"));
    m_edit = new NMLineEdit(this);
    m_edit->setFrame(FALSE);
    m_edit->setGeometry(56, 5, 248, 19);
    m_edit->setMaxLength(30);
    setFocusProxy(m_edit);
    connect(m_edit, SIGNAL(textChanged ( const QString & )), this, SLOT(setCommonText()));
    connect(m_edit, SIGNAL(textChanged ( const QString & )), this, SIGNAL(textChanged ( const QString & )));
    connect(m_edit, SIGNAL(pressFunKey(int )), this, SIGNAL(pressFunKey(int )));
    d = new NMInputWidgetPrivate;
    d->keyEater = new FuzzyKeyEater(m_edit, this);
    m_edit->installEventFilter(d->keyEater);
}

void NMInputWidget::paintEvent(QPaintEvent *e)
{
    QRect r = e->rect();
    QPixmap pix(r.size());
    pix.fill(this, r.topLeft());
    QPainter p(&pix, this);
    p.translate(-r.x(), -r.y());
    drawBackground(p);
    p.end();
    bitBlt(this, r.x(), r.y(), &pix);
}

void NMInputWidget::setCommonText()
{
    commonText = m_edit->text();
}

void NMInputWidget::setDefInputMethods(unsigned short methods, unsigned short current)
{
    if (m_edit)
        m_edit->setDefInputMethods(methods, current);
}

unsigned short NMInputWidget::getCurrentInputMethod()
{
    if (m_edit)
        return m_edit->getCurrentInputMethod();
    return 0;
}

unsigned short NMInputWidget::getCursorPosition()
{
    return m_edit->cursorPosition();
}

#ifdef NOAH_HOST_RESIZE
/* The input field grows. */
void NMInputWidget::resizeEvent(QResizeEvent *)
{
    if (!d)
        return;
    if (!d->stretch) {
        d->stretch = new NoahStretch(this, QSize(320, 30));
        d->stretch->repeatColumn(0, 30, 180);
        d->stretch->stretch(m_edit);
    }
    d->stretch->apply();
}
#endif
