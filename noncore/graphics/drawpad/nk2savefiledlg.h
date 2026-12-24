#ifndef NK2SAVEFILEDLG_H
#define NK2SAVEFILEDLG_H

// np1501: asks for the name and the format of the picture to save

#include <nmqdialog.h>

#include <qlineedit.h>
#include <qstring.h>

class MyComboBox;
class QLabel;
class QPushButton;

// not used
class MyLineEdit : public QLineEdit
{
    Q_OBJECT

public:
    MyLineEdit(const QString& text, QWidget* parent = 0, const char* name = 0);

protected:
    void keyPressEvent(QKeyEvent* e);
};

class NK2SaveFileDlg : public NMQDialog
{
    Q_OBJECT

public:
    NK2SaveFileDlg(QString& fileName, QString format, QWidget* parent = 0, const char* name = 0);
    ~NK2SaveFileDlg();

    virtual QString GetButtonImageSrc(WindowDecorationInterface::Button, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button);

public slots:
    void enterBtnClicked();

signals:
    void renameFile(QString& name);

protected:
    void keyPressEvent(QKeyEvent* e);

private:
    void initUI();

    QLabel* m_pNameLabel;
    QLineEdit* m_pLineEdit;
    QString m_fileName;
    QString m_format;
    QLabel* m_pTypeLabel;
    MyComboBox* m_pTypeBox;
    QPushButton* m_pEnterBtn;
    QPushButton* m_pCancelBtn;
};

#endif // NK2SAVEFILEDLG_H
