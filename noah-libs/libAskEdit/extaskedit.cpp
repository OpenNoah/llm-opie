// ExtAskEdit: the calls other programs make (libAskEdit.so).
#include "extaskedit.h"
#include "askedit.h"
#include "askeditconst.h"
#include "mathmlimagecreator.h"

#include <qapplication.h>
#include <qfile.h>
#include <qtextcodec.h>
#include <qtranslator.h>

QString ExtAskEdit::GetImage(const QString &mathml, const QString &path)
{
    MathMLImageCreator creator;
    qDebug(("input mathml: " + mathml).latin1());
    return creator.create(path, mathml);
}

QString NK2_GetImage(const QString &mathml, const QString &path)
{
    return ExtAskEdit::GetImage(mathml, path);
}

static bool loadTranslator(QTranslator *translator)
{
    QString lang = QTextCodec::locale();
    QString path = I18N_PATH + lang + "/";
    QString file = I18N_PRE_NAME + lang + ".qm";
    if (!QFile::exists(path + file)) {
        int index = lang.findRev(".");
        if (index < 0)
            return false;
        lang = lang.left(index);
        path = I18N_PATH + lang + "/";
        file = I18N_PRE_NAME + lang + ".qm";
    }
    return translator->load(file, path);
}

QStringList ExtAskEdit::ShowAskEdit(const QString &path, QWidget *parent)
{
    QTranslator translator(0);
    if (loadTranslator(&translator)) {
        qApp->installTranslator(&translator);
        qDebug("installTranslator success");
    }
    AskEdit edit(parent, "libAskEdit_edit");
    edit.path = path;
    edit.showMaximized();
    edit.exec();
    QStringList list;
    list.append(QString(edit.mathml));
    list.append(QString(edit.image));
    return list;
}

QStringList NK2_ShowAskEdit(const QString &path, QWidget *parent)
{
    return ExtAskEdit::ShowAskEdit(path, parent);
}
