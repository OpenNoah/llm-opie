// NK2InputDialog (see nk2inputdialog.h): GDK's version, close to that of VLE.
#include "nk2inputdialog.h"
#include <qframe.h>
#include "nk2skinbutton.h"
#include <qlabel.h>
#include <qwidgetstack.h>
#include <qspinbox.h>
#include <qcombobox.h>
#include <qpushbutton.h>
#include <qlayout.h>
#include <qvalidator.h>
#include <qpe/qpeapplication.h>   /* QPEApplication::setInputMethodHint (8at pattern) */
#include <stdlib.h>

#define GBK_OK      "\xc8\xb7\xb6\xa8"
#define GBK_CANCEL  "\xb3\xb7\xcf\xfa"

QPixmap* NK2InputDialog::s_pPixmap;

NK2InputDialog::NK2InputDialog(const QString& caption, QWidget* parent,
                                const char* name, bool modal, Type type)
    : NK2Dialog(parent, name, 0, modal, 0)   /* (parent, name, flags 0, modal, f 0) */
{

    clearWFlags(WStyle_ContextHelp);

    if (parent && parent->icon() && !parent->icon()->isNull())
        setIcon(*parent->icon());
    else if (qApp->mainWidget() && qApp->mainWidget()->icon() && !qApp->mainWidget()->icon()->isNull())
        setIcon(*qApp->mainWidget()->icon());

    m_hub = new Hub;
    m_hub->lineEdit = 0;                   /* only +4/+8/+12 are zeroed */
    m_hub->spinBox = 0;                    /* as in Qt's QInputDialog */
    m_hub->comboBox = 0;

    m_hub->frame = new QFrame(this, 0, 0, TRUE);
    setCentralWidget(m_hub->frame);                      /* NK2Dialog::setCentralWidget */
    QFrame* frame = m_hub->frame;

    QVBoxLayout* layout = new QVBoxLayout(frame, 15, 10, 0);
    QLabel* label = new QLabel(caption, frame, 0, 0);
    label->setAutoMask(TRUE);
    layout->addWidget(label, 0, 0);

    m_hub->stack = new QWidgetStack(frame, 0);
    layout->addWidget(m_hub->stack, 0, 0);

    if (s_pPixmap) {

        frame->setBackgroundPixmap(*s_pPixmap);
        m_hub->stack->setBackgroundOrigin((QWidget::BackgroundOrigin)1);
        m_hub->stack->setBackgroundPixmap(*s_pPixmap);
    }

    m_hub->lineEdit = new QLineEdit(frame, 0);
    m_hub->lineEdit->setDefInputMethods(0x381f, 8);
    QPEApplication::setInputMethodHint(this,
                                       (QPEApplication::InputMethodHint)0);

    QFont f(m_hub->lineEdit->font());
    f.setPointSize(16);
    m_hub->lineEdit->setFont(f);
    m_hub->lineEdit->setFrame(FALSE);
    m_hub->lineEdit->setGeometry(18, 42, 218, 25);

    m_hub->spinBox = new QSpinBox(m_hub->stack, 0);
    m_hub->comboBox = new QComboBox(FALSE, m_hub->stack, 0);
    m_hub->editableComboBox = new QComboBox(TRUE, m_hub->stack, 0);

    QHBoxLayout* hbox = new QHBoxLayout(6, 0);
    layout->addLayout(hbox, 2);

    m_hub->okButton = new QPushButton(tr(GBK_OK), frame, 0);
    m_hub->okButton->setDefault(TRUE);
    QPushButton* cancel = new QPushButton(tr(GBK_CANCEL), frame, 0);

    QSize bs(m_hub->okButton->sizeHint());
    if (cancel->sizeHint().width() > bs.width())
        bs.setWidth(cancel->sizeHint().width());             /* sizeHint called again, as in Qt */
    m_hub->okButton->setFixedSize(bs);
    cancel->setFixedSize(bs);
    m_hub->okButton->move(246, 42);         /* QWidget::move(int,int) */
    cancel->hide();                         /* the literal quirk (hidden — the reject connect stays dead) */
    hbox->addStretch(1);
    layout->addStretch(1);

    connect(m_hub->lineEdit, SIGNAL(returnPressed()), this, SLOT(tryAccept()));
    connect(m_hub->lineEdit, SIGNAL(textChanged(const QString&)),
            this, SLOT(textChanged(const QString&)));
    connect(m_hub->okButton, SIGNAL(clicked()), this, SLOT(accept()));
    connect(cancel, SIGNAL(clicked()), this, SLOT(reject()));

    resize(QMAX(sizeHint().width(), 400), sizeHint().height());

    setType(type);
}

void NK2InputDialog::setType(Type type)
{

    switch (type) {
    case Line:
        m_hub->stack->raiseWidget(m_hub->lineEdit);
        m_hub->lineEdit->setFocus();
        break;
    case Spin:
        m_hub->stack->raiseWidget(m_hub->spinBox);
        m_hub->spinBox->setFocus();
        break;
    case Combo:
        m_hub->stack->raiseWidget(m_hub->comboBox);
        m_hub->comboBox->setFocus();
        break;
    case EditCombo:
        m_hub->stack->raiseWidget(m_hub->editableComboBox);
        m_hub->editableComboBox->setFocus();
        break;
    }
    m_hub->type = type;
}

void NK2InputDialog::textChanged(const QString& text)
{

    /* Qt 2's QInputDialog::textChanged form (validator() is called twice;
     * the temp dies before setEnabled), without Qt's type != LineEdit
     * test on the else arm. */
    bool on;
    if (m_hub->lineEdit->validator()) {
        QString str = m_hub->lineEdit->text();
        int index = m_hub->lineEdit->cursorPosition();
        on = (m_hub->lineEdit->validator()->validate(str, index) == QValidator::Acceptable);
    } else {
        on = !text.isEmpty();
    }
    m_hub->okButton->setEnabled(on);
}

void NK2InputDialog::tryAccept()
{
    if (!m_hub->lineEdit->text().isEmpty())
        accept();
}

/* uncalled; Qt's forwarder. */
QString NK2InputDialog::getText(const QString& caption, const QString& label,
                                const QString& text, bool* ok,
                                QWidget* parent, const char* name)
{
    return getText(caption, label, QLineEdit::Normal, text, ok, parent,
                   name);
}

QString NK2InputDialog::getText(const QString& caption, const QString& text,
                                QLineEdit::EchoMode echoMode,
                                const QString& prefill, bool* ok,
                                QWidget* parent, const char* name)
{

    NK2InputDialog *dlg = new NK2InputDialog(text, parent, name, TRUE, Line);
    dlg->setCaption(caption);
    dlg->lineEdit()->setText(prefill);
    dlg->lineEdit()->setEchoMode(echoMode);
    if (!prefill.isEmpty())
        dlg->lineEdit()->selectAll();

    bool ok_ = FALSE;
    QString result;
    ok_ = dlg->exec(TRUE) == QDialog::Accepted;
    if (ok)
        *ok = ok_;
    if (ok_)
        result = dlg->lineEdit()->text();

    delete dlg;
    return result;
}

/* getInteger, getDouble, getItem: uncalled. Qt 2.3's bodies with NK2Dialog::exec(TRUE), as in
 * getText above. */
int NK2InputDialog::getInteger(const QString& caption, const QString& label,
                               int num, int from, int to, int step,
                               bool* ok, QWidget* parent, const char* name)
{
    NK2InputDialog *dlg = new NK2InputDialog(label, parent, name, TRUE, Spin);
    dlg->setCaption(caption);
    dlg->spinBox()->setRange(from, to);
    dlg->spinBox()->setSteps(step, 0);
    dlg->spinBox()->setValue(num);
    bool ok_ = FALSE;
    int result;
    ok_ = dlg->exec(TRUE) == QDialog::Accepted;
    if (ok)
        *ok = ok_;
    result = dlg->spinBox()->value();
    delete dlg;
    return result;
}

double NK2InputDialog::getDouble(const QString& caption, const QString& label,
                                 double num, double from, double to,
                                 int decimals, bool* ok, QWidget* parent,
                                 const char* name)
{
    NK2InputDialog *dlg = new NK2InputDialog(label, parent, name, TRUE, Line);
    dlg->setCaption(caption);
    dlg->lineEdit()->setValidator(new QDoubleValidator(from, to, decimals,
                                                       dlg->lineEdit()));
    dlg->lineEdit()->setText(QString::number(num, 'f', decimals));
    dlg->lineEdit()->selectAll();
    bool accepted = (dlg->exec(TRUE) == QDialog::Accepted);
    if (ok)
        *ok = accepted;
    double result = dlg->lineEdit()->text().toDouble();
    delete dlg;
    return result;
}

QString NK2InputDialog::getItem(const QString& caption, const QString& label,
                                const QStringList& list, int current,
                                bool editable, bool* ok, QWidget* parent,
                                const char* name)
{
    NK2InputDialog *dlg = new NK2InputDialog(label, parent, name, TRUE,
                                             editable ? EditCombo : Combo);
    dlg->setCaption(caption);
    if (editable) {
        dlg->editableComboBox()->insertStringList(list);
        dlg->editableComboBox()->setCurrentItem(current);
    } else {
        dlg->comboBox()->insertStringList(list);
        dlg->comboBox()->setCurrentItem(current);
    }
    bool ok_ = FALSE;
    QString result;
    ok_ = dlg->exec(TRUE) == QDialog::Accepted;
    if (ok)
        *ok = ok_;
    if (editable)
        result = dlg->editableComboBox()->currentText();
    else
        result = dlg->comboBox()->currentText();
    delete dlg;
    return result;
}

QLineEdit* NK2InputDialog::lineEdit() const
{
    return m_hub->lineEdit;
}

QSpinBox* NK2InputDialog::spinBox() const
{
    return m_hub->spinBox;
}

QComboBox* NK2InputDialog::comboBox() const
{
    return m_hub->comboBox;
}

QComboBox* NK2InputDialog::editableComboBox() const
{
    return m_hub->editableComboBox;
}

NK2InputDialog::Type NK2InputDialog::type() const
{
    return (Type)m_hub->type;
}

NK2InputDialog::~NK2InputDialog()
{

    delete m_hub;
}

void NK2InputDialog::setPixmap(const QPixmap& pm)
{
    if (s_pPixmap) {
        delete s_pPixmap;
        s_pPixmap = 0;
    }
    s_pPixmap = new QPixmap(pm);
}

