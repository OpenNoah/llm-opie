#ifndef NK2RENFILEDLG_H
#define NK2RENFILEDLG_H

#include <nmqdialog.h>

class QLabel;
class QLineEdit;
class QPushButton;

// Asks for the name of a file.
class NK2RenFileDlg : public NMQDialog
{
    Q_OBJECT
public:
    NK2RenFileDlg(QString &fileName, QWidget *parent = 0, const char *name = 0, bool modal = false, WFlags f = 0,
                  bool hasTaskBar = false);
    ~NK2RenFileDlg();

    QString getFileName() const;
    bool getFileState() const;

public slots:
    void enterBtnClicked();

protected:
    void keyPressEvent(QKeyEvent *e);

private:
    void initUI();
    void judgeFileName();

    bool m_newFile;             // no file of this name existed
    QLabel *m_pLabel;
    QLineEdit *m_pLineEdit;
    QString m_fileName;
    QPushButton *m_pEnterBtn;
};

#endif
