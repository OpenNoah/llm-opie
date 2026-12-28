#ifndef NK2SELEMOTION_H
#define NK2SELEMOTION_H

#include <qtable.h>

// The pictures of the directory "face" in five columns.
class NK2SelEmotion : public QTable
{
    Q_OBJECT
public:
    NK2SelEmotion(QWidget *parent = 0, const char *name = 0);
    ~NK2SelEmotion();

signals:
    void selected(const QString &file);

private slots:
    void procMousePressed(int row, int col, int button, const QPoint &pos);

private:
    void addCellInTable();

    QString m_file;
    QString m_name;
    int m_rows;
};

#endif
