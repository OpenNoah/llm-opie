#ifndef NK2SHORTHANDBROWER_H
#define NK2SHORTHANDBROWER_H

#include <nmqdialog.h>

class QVBoxLayout;
class NK2ShortHandStatus;
class NK2ShortHandTextView;

extern QString PicPath;     // the program's pictures (nk2renfiledlg.cpp)

// Shows a file.
class NK2ShortHandBrower : public NMQDialog
{
    Q_OBJECT
public:
    NK2ShortHandBrower(QString &fileName, QWidget *parent = 0, const char *name = 0);
    ~NK2ShortHandBrower();

    int getCommand() const;

    QString GetButtonTip(WindowDecorationInterface::Button b);
    QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    void ButtonClicked(WindowDecorationInterface::Button b);

public slots:
    void deletefile();
    void editfile();

protected:
    void keyPressEvent(QKeyEvent *e);

private:
    void initUI();

    int m_command;              // 0: none, 1: edit, 2: delete
    QString m_fileName;
    int m_unused[2];            // never set; names not known
    NK2ShortHandTextView *m_pTextView;
    NK2ShortHandStatus *m_pStatus;
    QVBoxLayout *m_pLayout;
};

#endif
