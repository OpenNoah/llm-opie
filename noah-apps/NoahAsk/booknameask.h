// BooknameAsk: search by ISBN, page and number of the question.

#ifndef BOOKNAMEASK_H
#define BOOKNAMEASK_H

#include <iostream>

#include "editbase.h"

class MyLineEdit;
class QComboBox;
class QHBoxLayout;
class QLabel;

class BooknameAsk : public EditBase
{
    Q_OBJECT
public:
    BooknameAsk(QWidget *parent = 0, char *name = 0);
    ~BooknameAsk();

    virtual void show();

public slots:
    virtual void setFocus();

private slots:
    virtual void StartSearch();

protected:
    void paintEvent(QPaintEvent *e);

private:
    bool CalcVerifyCode(QString &isbn) const;
    void SaveISBNList(const QString &isbn);
    void InitISBNList();

    QLabel *m_isbnLabel;
    QComboBox *m_isbn;
    QHBoxLayout *m_isbnBox;
    QLabel *m_pageLabel;
    MyLineEdit *m_page;
    QHBoxLayout *m_pageBox;
    QLabel *m_questionLabel;
    MyLineEdit *m_question;
    QHBoxLayout *m_questionBox;
};

#endif
