#include "NFlash.h"

NFlashFileListItem::NFlashFileListItem()
{
}

NFlashFileListItem::NFlashFileListItem(QString path, QString md5) : m_path(path), m_md5(md5)
{
}

QString NFlashFileListItem::filePath()
{
    return m_path;
}

QString NFlashFileListItem::md5()
{
    return m_md5;
}
