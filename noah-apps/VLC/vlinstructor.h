#ifndef VLINSTRUCTOR_H
#define VLINSTRUCTOR_H

#include "vldeps.h"        /* NK2Dialog, VLPackage, tagRubric */
#include "nk2tabbar.h"
#include "ctextedit.h"

#include <qstring.h>

inline tagRubric::tagRubric()
{
    str1 = "";
    str2 = "";
    str3 = "";
    str4 = "";
    str5 = "";
    items.setAutoDelete(TRUE);
    items.clear();
}

class VLInstructor : public NK2Dialog
{
    Q_OBJECT
public:
    VLInstructor(QString& path, bool b, VLPackage* pkg,
                 QWidget* parent = 0, const char* name = 0);
    ~VLInstructor();

private slots:
    void procEnterLab();
    void procSelectTab(int);

private:
    void initUI();
    void initTabBar();

    QString     m_path;     /* +236 */
    bool        m_b;        /* +240 (the vendor's byte) */
    CTextEdit*  m_textEdit; /* +244 — initUI's new(196) CTextEdit */
    tagRubric   m_rubric;   /* +248 — str4 @+260 = the initUI caption
                               base (the lab title, parseRubric-filled) */
    VLPackage*  m_pkg;      /* +300 */
    NK2TabBar*  m_tabBar;   /* +304 */
};

#endif /* VLINSTRUCTOR_H */