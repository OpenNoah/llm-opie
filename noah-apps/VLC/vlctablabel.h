#ifndef VLCTABLABEL_H
#define VLCTABLABEL_H

/* vlcTabLabel: a column heading, a fixed-size QLabel that emits labelPlace(id) when it is released. */

#include <qlabel.h>

class vlcTabLabel : public QLabel
{
    Q_OBJECT
public:
    vlcTabLabel(QString text, int w, int h, int id, int size, QWidget* parent = 0, char* name = 0);
    ~vlcTabLabel();

signals:
    void labelPlace(int);

protected:
    void mouseReleaseEvent(QMouseEvent*);

private:
    int m_id;   /* +228 */
};

#endif /* VLCTABLABEL_H */
