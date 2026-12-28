// GDKAttributeHtml (see gdkattributehtml.h).

#include <iostream>
#include "gdkattributehtml.h"
#include <qtextbrowser.h>
#include <qtextcodec.h>
#include <qregexp.h>
#include <stdlib.h>
#include "nk2skinbutton.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif
#include "nk2noh.h"
#include "gdkpublic.h"

static const QString s_captions[11] = {
    "辞典名称", "题目类型", "章", "节", "题号",
    "题干知识点", "问题知识点", "解题知识点", "解题方法", "作图知识点", "作图理由"
};

GDKAttributeHtml *GDKAttributeHtml::s_pWindow = 0;

GDKAttributeHtml::~GDKAttributeHtml()
{
    if (m_view) {
        delete m_view;
        m_view = 0;
    }
    if (m_button) {
        delete m_button;
        m_button = 0;
    }
}

void GDKAttributeHtml::initUI()
{
    clearWFlags(WStyle_ContextHelp);
    m_button = new NK2SkinButton(customBar(), gdkLoadPixmap(QString("")), gdkLoadPixmap(QString("")),
                                 gdkLoadPixmap(QString("")), QString(""));
    // The path's bytes are GBK, one byte a character, as are this file's: "＼" is two characters.
    QString path = m_path + "＼";
    QString parts[10];
    path = path.replace(QRegExp(QString("\\")), QString("＼"));
    int last = 0;
    int pos = path.find("＼");
    while (pos != -1) {
        parts[last] = path.mid(0, pos);
        path = path.remove(0, pos + 2);
        pos = path.find("＼");
        last++;
    }
    last--;
    QString rows;
    for (int i = 0; i < last; i++)
        rows = rows + "<tr><td width=70 align=center>" + s_captions[i] + "</td><td align=center width=200>"
            + parts[i] + "</td></tr>";
    rows = rows + "<tr><td width=70 align=center>" + s_captions[4] + "</td><td align=center width=200>"
        + parts[last] + "</td></tr>";
    setCaption(QTextCodec::codecForName("GBK")->toUnicode(("第" + parts[last] + "题的属性").latin1()));
    m_view = new QTextBrowser(this, 0);
    m_view->setTextFormat(Qt::RichText);
    m_view->setVScrollBarMode(QScrollView::AlwaysOn);
    m_view->setHScrollBarMode(QScrollView::AlwaysOff);
    m_view->setGeometry(0, 0, 320, 214);
#ifdef NOAH_HOST_RESIZE
    m_page->add(m_view, 0, 0, NoahPage::End, NoahPage::End);
#endif
    bool ok;
    ulong no = parts[last].toULong(&ok);
    QString value("");
    tagGdkAttrStruct attr;
    if (!NK2_GDK_GetThemeAttr(no, &attr)) {
        m_view->setText(QTextCodec::codecForName("GBK")->toUnicode(
                ("<b><table width=270  border=1 >" + rows + "</table></b>").latin1()), QString::null);
    } else {
        for (int i = 0; i < 3; i++) {
            value = attr.names[i];
            value.replace(QRegExp(QString("\t")), QString("<br>"));
            value = value.left(value.length() - 4);
            if (value != "") {
                rows = rows + "<tr><td width=70 align=center>" + s_captions[i + 5]
                    + "</td><td align=center width=200>" + value + "</td></tr>";
                m_view->setText(QTextCodec::codecForName("GBK")->toUnicode(
                        ("<b><table width=270  border=1>" + rows + "</table></b>").latin1()), QString::null);
            }
            if (attr.names[i]) {
                free(attr.names[i]);
                attr.names[i] = 0;
            }
        }
    }
}

GDKAttributeHtml::GDKAttributeHtml(const QString &path, QWidget *parent, const char *name)
    : NK2Window(parent, "attribute", 1, 0)
{
    setFont(QFont("times", 14));
    m_path = path;
    initUI();
}

void GDKAttributeHtml::showWindow(QString path, QWidget *parent)
{
    if (!s_pWindow) {
        s_pWindow = new GDKAttributeHtml(path, parent, 0);
        s_pWindow->exec(true);
        if (s_pWindow) {
            delete s_pWindow;
            s_pWindow = 0;
        }
    }
}
