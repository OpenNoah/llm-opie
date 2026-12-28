// ArbitraryAsk: the editor for a question, with buttons for what the packages have besides.

#ifndef ARBITRARYASK_H
#define ARBITRARYASK_H

#include <qframe.h>
#include <qstring.h>

class AskButton;
class EKQSkinButton;
class QHBoxLayout;
class QVBoxLayout;
class TextEdit;

class ArbitraryAsk : public QFrame
{
    Q_OBJECT
public:
    ArbitraryAsk(QWidget *parent = 0, char *name = 0);
    ~ArbitraryAsk();

    QString getText();
    void InitText(const QString &text);
    void setHint(QString text);
    void selectAll();

public slots:
    virtual void setFocus();
    void backspace_clk();
    void clear();

signals:
    void ErrViewClicked();
    void PkgSelectClicked();        // the knowledge points
    void StartAskSignal(bool ok, QString &text);
    void SavePkgClicked();
    void ExamClicked();
    void Clear();

private slots:
    void StartSearch();
    void EditExpress();

protected:
    void drawContents(QPainter *p);

private:
    AskButton *m_unused;            // RE: always 0
    AskButton *m_study;
    AskButton *m_exam;
    AskButton *m_errView;
    AskButton *m_favorite;
    AskButton *m_edit;
    QFrame *m_frame;
    EKQSkinButton *m_search;
    EKQSkinButton *m_delete;
    TextEdit *m_text;
    QHBoxLayout *m_buttonBox;
    QHBoxLayout *m_textBox;
    QVBoxLayout *m_box;
};

#endif
