// The gap exercise: one word of each sentence is to be typed.

#ifndef CFILL_H
#define CFILL_H

#include <nmqdialog.h>
#include <qstringlist.h>

class WJLabel;

class CFill : public NMQDialog
{
    Q_OBJECT
public:
    // sentences: "sentence\ttranslation<br>" each
    CFill(QString sentences, QWidget *parent = 0, const char *name = 0);
    ~CFill();
    QImage GetButtonImage(WindowDecorationInterface::Button button, int state) const;
    void ButtonClicked(WindowDecorationInterface::Button button);
    QString GetButtonTip(WindowDecorationInterface::Button button);
public slots:
    void closeFill();
    void hideFill();
    void showFill();
protected:
    bool event(QEvent *e);
    void paintEvent(QPaintEvent *e);
    void keyPressEvent(QKeyEvent *e);
    void closeEvent(QCloseEvent *e);
private:
    void init();
    void createSelectWidget();
    void parseSentence(QString &sentences);
    void splitSentence(QString &sentence);
    void paintToS();
    void submitAnswer();

    WJLabel     *m_label;               // what is typed
    QString      m_rest;                // the sentences to come
    QString      m_answer;
    QString      m_english;
    QString      m_chinese;
    QStringList  m_words;               // the words and signs of the sentence
    int          m_all;
    int          m_right;
    int          m_gap;                 // the place of the gap in m_words
    int          m_length;              // of the answer
    int          m_closed;              // the grade has been shown
};

#endif // CFILL_H
