#ifndef NK2MULTILINEEDITOR_H
#define NK2MULTILINEEDITOR_H

#include <nmqdialog.h>
#include "NK2BKDefine.h"

class QMultiLineEdit;
class QVBoxLayout;

// 个性签名: the motto of the writer.
class NK2MultiLineEditor : public NMQDialog
{
    Q_OBJECT
public:
    NK2MultiLineEditor(const QString &text, QWidget *parent = 0, const char *name = 0, bool modal = FALSE,
                       WFlags f = 0, bool hasTaskBar = TRUE);
    ~NK2MultiLineEditor();

    QString text() const;

    QString GetButtonImageSrc(WindowDecorationInterface::Button b, int state) const;
    void ButtonClicked(WindowDecorationInterface::Button b);
    QString GetButtonTip(WindowDecorationInterface::Button b);

protected:
    void keyPressEvent(QKeyEvent *e);
    void closeEvent(QCloseEvent *e);

private:
    QMultiLineEdit *m_edit;
    QVBoxLayout *m_layout;
};

#endif
