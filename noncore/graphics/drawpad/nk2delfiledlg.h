#ifndef NK2DELFILEDLG_H
#define NK2DELFILEDLG_H

// np1501: asks before a file is deleted; not used

#include <nmqdialog.h>

class QLabel;
class QPushButton;

class NK2DelFileDlg : public NMQDialog
{
    Q_OBJECT

public:
    NK2DelFileDlg(QWidget* parent = 0, const char* name = 0);
    ~NK2DelFileDlg();

    void setFileName(QString& fileName); // name ours
    void setTitle(const QString& title); // name ours

    virtual QString GetButtonImageSrc(WindowDecorationInterface::Button, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button);

private:
    void initUI();

    QPushButton* m_pYesBtn;
    QPushButton* m_pNoBtn;
    QLabel* m_pNameLabel;
};

#endif // NK2DELFILEDLG_H
