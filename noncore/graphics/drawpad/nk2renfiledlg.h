#ifndef NK2RENFILEDLG_H
#define NK2RENFILEDLG_H

// np1501: asks for a file name; not used

#include <nmqdialog.h>

#include <qstring.h>

class QLabel;
class QLineEdit;
class QPushButton;

class NK2RenFileDlg : public NMQDialog
{
    Q_OBJECT

public:
    NK2RenFileDlg(const QString& fileName, QWidget* parent = 0, const char* name = 0);
    ~NK2RenFileDlg();

    virtual QString GetButtonImageSrc(WindowDecorationInterface::Button, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button);

public slots:
    void enterBtnClicked();

signals:
    void renameFile(QString& name);

private:
    void initUI();

    QLabel* m_pLabel;
    QLineEdit* m_pLineEdit;
    QString m_fileName;
    QPushButton* m_pEnterBtn;
    QPushButton* m_pCancelBtn;
};

#endif // NK2RENFILEDLG_H
