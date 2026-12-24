#ifndef PICPANELCELL_H
#define PICPANELCELL_H

#include <qlabel.h>
#include <qstring.h>

// A small picture that can be selected.
class picPanelCell : public QLabel
{
    Q_OBJECT
public:
    picPanelCell(const QString &file, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~picPanelCell();

signals:
    void selected(const QString &file);

protected:
    void keyPressEvent(QKeyEvent *e);
    void focusInEvent(QFocusEvent *e);
    void focusOutEvent(QFocusEvent *e);
    void paintEvent(QPaintEvent *e);

private:
    QString m_file;
    bool m_focus;
};

#endif
