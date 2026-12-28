// A single sign (fu hao) (libAskEdit.so).
#ifndef FUHAO_H
#define FUHAO_H

#include "symbolbox.h"

class FuHao : public SymbolBox
{
public:
    FuHao(InputHandle *handle);

    void paint(QPainter &p);
    void setKey(const QString &key);

    static FuHao *createFuHao(InputHandle *handle, const QString &key);
    static FuHao *createFuHao(InputHandle *handle, const QString &key, const QString &tag);

private:
    QString key;                // 144
};

#endif
