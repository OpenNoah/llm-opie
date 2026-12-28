// BooknameAsk (see booknameask.h). The numbers typed are kept in a table of qpkg.db.

#include "booknameask.h"
#include <qcombobox.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qlineedit.h>
#include <qpixmap.h>
#include <qregexp.h>
#include <qvalidator.h>
#include "askpublic.h"
#include "ekqskinbutton.h"
#include "isbnvalidator.h"
#include "mylineedit.h"
#include "sqlitedecl.h"

BooknameAsk::BooknameAsk(QWidget *parent, char *name)
    : EditBase(parent, name)
{
    QFontMetrics fm(fontMetrics());
    int w = fm.maxWidth();
    QVBoxLayout *layout = new QVBoxLayout(this);
    m_isbnLabel = new QLabel(tr("enter name:"), this);
    m_isbnLabel->setAlignment(AlignRight);
    m_isbnLabel->setFixedWidth(w * 5 + 20);
    m_isbn = new QComboBox(this);
    ISBNValidator *validator = new ISBNValidator(this);
    m_isbn->setEditable(true);
    m_isbn->setValidator(validator);
    m_isbn->lineEdit()->setMaxLength(13);
    m_isbn->setEditText("0-0000-0000-0");
    m_isbn->setAutoCompletion(true);
    m_isbn->setFixedWidth(fm.width("0-0000-0000-0") + 30);
    m_isbnBox = new QHBoxLayout();
    m_isbnBox->setAlignment(AlignLeft);
    m_isbnBox->addSpacing(45);
    m_isbnBox->addWidget(m_isbnLabel);
    m_isbnBox->addWidget(m_isbn);
    m_isbnBox->addStretch(45);
    m_pageLabel = new QLabel(tr("enter page:"), this);
    m_pageLabel->setAlignment(AlignRight);
    m_pageLabel->setFixedWidth(w * 5 + 20);
    m_page = new MyLineEdit(tr("page number"), this);
    m_page->setDefInputMethods(2, 0);
    m_page->setFixedWidth(m_isbn->width());
    m_page->setEdited(true);
    m_page->setValidator(new QIntValidator(this));
    m_pageBox = new QHBoxLayout();
    m_pageBox->setAlignment(AlignLeft);
    m_pageBox->addSpacing(45);
    m_pageBox->addWidget(m_pageLabel);
    m_pageBox->addWidget(m_page);
    m_pageBox->addStretch(45);
    m_questionLabel = new QLabel(tr("enter quest:"), this);
    m_questionLabel->setAlignment(AlignRight);
    m_questionLabel->setFixedWidth(w * 5 + 20);
    m_question = new MyLineEdit(tr("quest number"), this);
    m_question->setDefInputMethods(2, 0);
    m_question->setFixedWidth(m_isbn->width());
    m_question->setEdited(true);
    m_question->setValidator(new QIntValidator(this));
    m_questionBox = new QHBoxLayout();
    m_questionBox->setAlignment(AlignLeft);
    m_questionBox->addSpacing(45);
    m_questionBox->addWidget(m_questionLabel);
    m_questionBox->addWidget(m_question);
    m_questionBox->addStretch(45);
    m_delete->hide();
    layout->setSpacing(6);
    layout->addSpacing(5);
    layout->addLayout(m_isbnBox);
    layout->addLayout(m_pageBox);
    layout->addLayout(m_questionBox);
    layout->addStretch(10);
    InitISBNList();
}

BooknameAsk::~BooknameAsk()
{
    if (m_isbnLabel) {
        delete m_isbnLabel;
        m_isbnLabel = 0;
    }
    if (m_isbn) {
        delete m_isbn;
        m_isbn = 0;
    }
    if (m_isbnBox) {
        delete m_isbnBox;
        m_isbnBox = 0;
    }
    if (m_pageLabel) {
        delete m_pageLabel;
        m_pageLabel = 0;
    }
    if (m_page) {
        delete m_page;
        m_page = 0;
    }
    if (m_pageBox) {
        delete m_pageBox;
        m_pageBox = 0;
    }
    if (m_questionLabel) {
        delete m_questionLabel;
        m_questionLabel = 0;
    }
    if (m_question) {
        delete m_question;
        m_question = 0;
    }
    if (m_questionBox) {
        delete m_questionBox;
        m_questionBox = 0;
    }
}

void BooknameAsk::setFocus()
{
    if (m_page)
        m_page->setFocus();
}

void BooknameAsk::InitISBNList()
{
    sqlite3 *db;
    if (sqlite3_open(PACKAGE_DB, &db) == 0) {
        char **table;
        int rows, columns;
        sqlite3_exec(db, "create table if not exists ISBN( isbn_no text );", 0, 0, 0);
        if (sqlite3_get_table(db, "select isbn_no from ISBN", &table, &rows, &columns, 0) == 0) {
            for (int i = 0; i < rows; i++)
                m_isbn->insertItem(QString::fromUtf8(table[columns + columns * i]));
        }
        sqlite3_free_table(table);
        sqlite3_close(db);
    }
}

void BooknameAsk::SaveISBNList(const QString &isbn)
{
    for (int i = 0; i < m_isbn->count(); i++)
        if (isbn == m_isbn->text(i))
            return;
    m_isbn->insertItem(isbn);
    sqlite3 *db;
    if (sqlite3_open(PACKAGE_DB, &db) == 0) {
        char *sql = sqlite3_mprintf("insert into ISBN values('%q');", (const char *)isbn.utf8());
        sqlite3_exec(db, sql, 0, 0, 0);
        sqlite3_free(sql);
        sqlite3_close(db);
    }
}

/* Is the last digit the one the others give? */
bool BooknameAsk::CalcVerifyCode(QString &isbn) const
{
    isbn.replace(QRegExp("-"), "");
    if (isbn.length() != 10)
        return false;
    int x = isbn.find("X");
    if (x >= 0) {
        if (x < 9)
            return false;
    }
    int sum = 0;
    for (int i = 0; i < 9; i++) {
        char c = (char)((const QString &)isbn).at(i);
        c -= '0';
        if (c >= 0 && c <= 9)
            sum += c * (10 - i);
    }
    int code = sum % 11;
    code = 11 - code;
    char c;
    if (code == 11)
        c = '0';
    else if (code == 10)
        c = 'X';
    else
        c = code + '0';
    return c == (char)((const QString &)isbn).at(9);
}

void BooknameAsk::StartSearch()
{
    QString isbn = m_isbn->currentText();
    QString page = m_page->text();
    QString question = m_question->text();
    bool ok = CalcVerifyCode(isbn);
    if (ok) {
        SaveISBNList(isbn);
        isbn += " ";
        isbn += page;
        page.toUInt(&ok);
        if (ok) {
            isbn += " ";
            isbn += question;
            question.toUInt(&ok);
        }
    }
    emit StartAskSignal(ok, isbn);
}

void BooknameAsk::show()
{
    m_page->setText(tr("page number"));
    m_question->setText(tr("quest number"));
    QWidget::show();
}

void BooknameAsk::paintEvent(QPaintEvent *e)
{
    QPixmap isbn(m_isbnLabel->size());
    isbn.fill(this, m_isbnLabel->x(), m_isbnLabel->y());
    m_isbnLabel->setBackgroundPixmap(isbn);
    QPixmap page(m_pageLabel->size());
    page.fill(this, m_pageLabel->x(), m_pageLabel->y());
    m_pageLabel->setBackgroundPixmap(page);
    QPixmap question(m_questionLabel->size());
    question.fill(this, m_questionLabel->x(), m_questionLabel->y());
    m_questionLabel->setBackgroundPixmap(question);
    QWidget::paintEvent(e);
}
