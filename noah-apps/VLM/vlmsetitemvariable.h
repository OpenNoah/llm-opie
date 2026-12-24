#ifndef VLMSETITEMVARIABLE_H
#define VLMSETITEMVARIABLE_H

#include <qwidget.h>
#include <qstringlist.h>
#include "vlmthingtype.h"
#include "nk2pub.h"

class NK2Table;
class QWidget;

/* vlmSetItemVariable: the 变量列表 page of vlmSportObjectSet, the names of the thing's variables
 * Vendor unit from 0x4d78b0; 188 bytes. */
class vlmSetItemVariable : public QWidget
{
    Q_OBJECT
public:
    void createName();
    void init();
    ~vlmSetItemVariable();
    vlmSetItemVariable(int w, int h, THINGTYPE type, QWidget* parent = 0, const char* name = 0);
    void getValbList(QStringList& a1, QStringList& a2);

public slots:
    void setString(const QString&);
    void setId(int);

private:
    int              m_i156; /* +156 */
    int              m_i160; /* +160 */
    int              m_i164; /* +164 */
    NK2Table*        m_table168; /* +168 */
    QStringList      m_list172; /* +172 */
    QStringList      m_list176; /* +176 */
    QStringList      m_list180; /* +180 */
    int              m_i184; /* +184 */
};

#endif /* VLMSETITEMVARIABLE_H */
