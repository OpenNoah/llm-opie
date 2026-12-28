// ArbitraryAsk (see arbitraryask.h).

#include "arbitraryask.h"
#include <qapplication.h>
#include <qdir.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qpixmap.h>
#include <qstringlist.h>
#include <qvbox.h>
#include <qpe/global.h>
#include "askbutton.h"
#include "ekqskinbutton.h"
#include "libs.h"
#include "texteditor.h"

ArbitraryAsk::ArbitraryAsk(QWidget *parent, char *name)
    : QFrame(parent, name)
{
    QPixmap background(320, 100);
    background.fill(parentWidget(), 0, 114);
    setBackgroundPixmap(background);
    m_frame = new QFrame(this);
    m_frame->setFixedWidth(320);
    m_frame->setBackgroundOrigin(ParentOrigin);
    m_frame->setBackgroundPixmap(background);
    QPixmap normal(nk2_qembed_findData("ErrView_NOR.png"));
    QPixmap pressed(nk2_qembed_findData("ErrView_CLK.png"));
    QPixmap disabled;
    m_errView = new AskButton(tr("err view"), m_frame, normal, pressed, disabled);
    normal = QPixmap(nk2_qembed_findData("STUDY_TXT_NOR.png"));
    pressed = QPixmap(nk2_qembed_findData("STUDY_TXT_CLK.png"));
    m_study = new AskButton(tr("kp study"), m_frame, normal, pressed, disabled);
    normal = QPixmap(nk2_qembed_findData("Exam_TXT_NOR.png"));
    pressed = QPixmap(nk2_qembed_findData("Exam_TXT_CLK.png"));
    m_exam = new AskButton(tr("exam"), m_frame, normal, pressed, disabled);
    m_unused = 0;
    normal = QPixmap(nk2_qembed_findData("EEdit_NOR.png"));
    pressed = QPixmap(nk2_qembed_findData("EEdit_CLK.png"));
    m_edit = new AskButton(tr("edit"), m_frame, normal, pressed, disabled);
    normal = QPixmap(nk2_qembed_findData("Favorite_NOR_TXT.png"));
    pressed = QPixmap(nk2_qembed_findData("Favorite_CLK_TXT.png"));
    m_favorite = new AskButton(tr("favorite"), m_frame, normal, pressed, disabled);
    QVBox *buttons = new QVBox(this);
    buttons->setFixedWidth(50);
    buttons->setBackgroundOrigin(ParentOrigin);
    buttons->setBackgroundPixmap(background);
    normal = QPixmap(nk2_qembed_findData("SEARCH_BTN_NOR.png"));
    pressed = QPixmap(nk2_qembed_findData("SEARCH_BTN_CLK.png"));
    disabled = QPixmap(nk2_qembed_findData("SEARCH_BTN_GRY.png"));
    m_search = new EKQSkinButton(tr("search"), buttons, normal, pressed, disabled);
    normal = QPixmap(nk2_qembed_findData("DEL_BTN_NOR.png"));
    pressed = QPixmap(nk2_qembed_findData("DEL_BTN_CLK.png"));
    disabled = QPixmap(nk2_qembed_findData("DEL_BTN_GRY.png"));
    m_delete = new EKQSkinButton(tr("delete"), buttons, normal, pressed, disabled);
    m_text = new TextEdit(this);
    m_text->setFixedHeight(55);
    m_buttonBox = new QHBoxLayout(m_frame);
    m_buttonBox->setAlignment(AlignLeft);
    m_buttonBox->addSpacing(2);
    m_buttonBox->addWidget(m_study);
    m_buttonBox->addWidget(m_exam);
    m_buttonBox->addWidget(m_errView);
    m_buttonBox->addWidget(m_favorite);
    m_buttonBox->addWidget(m_edit);
    m_textBox = new QHBoxLayout();
    m_textBox->addSpacing(10);
    m_textBox->addWidget(m_text);
    m_textBox->addSpacing(6);
    m_textBox->addWidget(buttons);
    m_textBox->addSpacing(10);
    QLabel *line = new QLabel(this);
    line->setFixedHeight(1);
    line->setBackgroundColor(blue);
    m_box = new QVBoxLayout(this);
    m_box->setAlignment(AlignTop);
    m_box->addWidget(m_frame);
    m_box->addWidget(line);
    m_box->addSpacing(6);
    m_box->addLayout(m_textBox);
    m_box->addStretch(10);
    connect(m_delete, SIGNAL(clicked()), this, SLOT(backspace_clk()));
    connect(this, SIGNAL(Clear()), m_text, SLOT(clear()));
    connect(m_edit, SIGNAL(clicked()), this, SLOT(EditExpress()));
    connect(m_errView, SIGNAL(clicked()), this, SIGNAL(ErrViewClicked()));
    connect(m_study, SIGNAL(clicked()), this, SIGNAL(PkgSelectClicked()));
    connect(m_exam, SIGNAL(clicked()), this, SIGNAL(ExamClicked()));
    connect(m_favorite, SIGNAL(clicked()), this, SIGNAL(SavePkgClicked()));
    connect(m_search, SIGNAL(clicked()), this, SLOT(StartSearch()));
    setFixedHeight(m_text->height() + 40);
}

ArbitraryAsk::~ArbitraryAsk()
{
    if (m_favorite) {
        delete m_favorite;
        m_favorite = 0;
    }
    if (m_errView) {
        delete m_errView;
        m_errView = 0;
    }
    if (m_study) {
        delete m_study;
        m_study = 0;
    }
    if (m_edit) {
        delete m_edit;
        m_edit = 0;
    }
    if (m_unused) {
        delete m_unused;
        m_unused = 0;
    }
    if (m_search) {
        delete m_search;
        m_search = 0;
    }
    if (m_delete) {
        delete m_delete;
        m_delete = 0;
    }
    if (m_text) {
        delete m_text;
        m_text = 0;
    }
    if (m_buttonBox) {
        delete m_buttonBox;
        m_buttonBox = 0;
    }
    if (m_frame) {
        delete m_frame;
        m_frame = 0;
    }
    if (m_textBox) {
        delete m_textBox;
        m_textBox = 0;
    }
    if (m_box) {
        delete m_box;
        m_box = 0;
    }
}

void ArbitraryAsk::setFocus()
{
    if (m_text)
        m_text->setFocus();
}

/* At the beginning of the text the character behind the cursor is deleted */
void ArbitraryAsk::backspace_clk()
{
    if (m_text->atStart())
        QApplication::sendEvent(focusWidget(), new QKeyEvent(QEvent::KeyPress, Key_Delete, 0, 0));
    else
        QApplication::sendEvent(focusWidget(), new QKeyEvent(QEvent::KeyPress, Key_Backspace, 0, 0));
}

void ArbitraryAsk::clear()
{
    m_text->clear();
}

void ArbitraryAsk::selectAll()
{
    m_text->selectAll();
}

QString ArbitraryAsk::getText()
{
    return m_text->text();
}

void ArbitraryAsk::InitText(const QString &text)
{
    m_text->setText(text);
}

void ArbitraryAsk::setHint(QString text)
{
    m_text->setHint(text);
}

void ArbitraryAsk::drawContents(QPainter *p)
{
    QFrame::drawContents(p);
}

void ArbitraryAsk::StartSearch()
{
    QString text = m_text->text();
    emit StartAskSignal(!text.isEmpty(), text);
}

/* Opens the editor for expressions; it gives the expression and the file with its picture */
void ArbitraryAsk::EditExpress()
{
    Global::hideInputMethod();
    waitThread();
    if (!askedit_handle)
        askedit_handle = dlopen("libAskEdit.so", RTLD_LAZY);
    if (!askedit_handle) {
        qDebug("open libAskEdit.so failed: %s", dlerror());
        return;
    }
    typedef QStringList (*ShowAskEdit)(const QString &path, QWidget *parent);
    ShowAskEdit f = (ShowAskEdit)dlsym(askedit_handle, "NK2_ShowAskEdit");
    if (!f) {
        qDebug("load NK2_ShowAskEdit from libAskEdit.so failed: %s", dlerror());
        return;
    }
#ifdef NOAH_HOST_PORT           // the pictures stay while the text has them
    QString path = noahUnpackBase("/tmp/noahask/");
    noahMakeDirs(path);
#else
    QDir dir("/");
    dir.mkdir("tmp");
    dir.cd("tmp");
    QString path = dir.absPath();
#endif
    QStringList result = f(path, parentWidget());
    QString text = result.first();
    path = result[1];
    if (!text.isEmpty())
        m_text->insertPixmap(text, path);
}
