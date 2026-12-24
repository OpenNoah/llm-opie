#ifndef NK2SHORTHANDEDIT_H
#define NK2SHORTHANDEDIT_H

#include <nmqdialog.h>

class QHBoxLayout;
class QVBoxLayout;
class NK2ColorSelector;
class NK2ShortHandInput;
class NK2ShortHandTextView;

extern QString PicPath;     // the program's pictures (nk2renfiledlg.cpp)

// The line below the text: row and column, page and number of pages.
class NK2ShortHandStatus : public QWidget
{
    Q_OBJECT
public:
    NK2ShortHandStatus(bool showRowCol, QWidget *parent = 0, const char *name = 0);
    ~NK2ShortHandStatus();

public slots:
    void setRowColInfo(char row, char col);
    void setPageInfo(char page, char pages);

protected:
    void paintEvent(QPaintEvent *e);

private:
    QString m_rowColInfo;
    QString m_pageInfo;
    bool m_showRowCol;
};

// Writes a new file or changes one.
class NK2ShortHandEdit : public NMQDialog
{
    Q_OBJECT
public:
    NK2ShortHandEdit(QString &fileName, QWidget *parent = 0, const char *name = 0);
    NK2ShortHandEdit(QWidget *parent = 0, const char *name = 0);
    ~NK2ShortHandEdit();

    QString GetButtonTip(WindowDecorationInterface::Button b);
    QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    void ButtonClicked(WindowDecorationInterface::Button b);

signals:
    void addFile(QString &fileName);

public slots:
    void setInternalTime();
    void saveFile();
    void editSaveFile();
    void setEditFlag();

protected:
    void keyPressEvent(QKeyEvent *e);
    void closeEvent(QCloseEvent *e);

private:
    void initUI();
    void initIntervalValue();
    void saveIntervalValue();

    int m_intervalTime;                     // ms without the pen until a word is finished
    NK2ShortHandTextView *m_pTextView;
    NK2ShortHandInput *m_pInput1;
    NK2ShortHandInput *m_pInput2;
    NK2ColorSelector *m_pColorSelector;
    NK2ShortHandStatus *m_pStatus;
    QString m_fileName;
    bool m_edited;
    bool m_newFile;
    QHBoxLayout *m_pTopLayout;
    QVBoxLayout *m_pInputLayout;
    QVBoxLayout *m_pMainLayout;
};

#endif
