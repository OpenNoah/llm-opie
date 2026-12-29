#include "SelectCategoryControl.h"

#include <qfile.h>
#include <qmessagebox.h>
#include <qpe/config.h>
#include <qpe/global.h>
#include <qtextcodec.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "LessonFile.h"
#include "PLEngine.h"
#include "SelectCategoryUI.h"
#include "SelectGroupControl.h"
#include "SelectPackageControl.h"
#include <qpe/noahrootfs.h>

SelectCategoryControl::SelectCategoryControl(List<Category> *categories, E_PL_FunctionMode mode)
    : m_mode(mode), m_categories(categories), m_chosen(0), m_package(0), m_packages(0), m_searching(false)
{
    if ((int)categories->list->count() > 0) {
        Package *p = m_categories->list->first()->ownerPackage();
        if (!QFile::exists(p->getPath()))
            m_categories->list->clear();
    }
    m_ui = new SelectCategoryUI(m_categories, this, mode);
}

SelectCategoryControl::~SelectCategoryControl()
{
    if (m_ui)
        delete m_ui;
    if (m_chosen)
        delete m_chosen;
    m_chosen = 0;
    if (m_packages) {
        delete m_packages;
        m_packages = 0;
    } else if (m_package) {
        delete m_package;
        m_package = 0;
    }
}

void SelectCategoryControl::showView()
{
    m_ui->exec(false);
}

void SelectCategoryControl::closeView()
{
    if (m_searching)
        return;
    m_ui->close();
}

void SelectCategoryControl::select(int index)
{
    if (m_searching)
        return;
    if (m_categories == 0)
        return;
    Category *category;
    if (m_chosen)
        category = m_chosen->list->at(index);
    else
        category = m_categories->list->at(index);
    if (category == 0) {
        printf("invalid parameter:select(%d)\n", index);
        return;
    }
    List<Group> *groups = category->getGroups();
    QString package = category->ownerPackage()->getName();
    printf("tmpStr = %s \n", (const char *)package.local8Bit());
    QString path = category->ownerPackage()->getPath();
    printf("tmpStr2 = %s \n", (const char *)path.local8Bit());
    QString name = category->getName();
    printf("tmpStr3 = %s \n", (const char *)name.local8Bit());
    if (category->ownerPackage()->getMID() != -1) {
        if (access(NOAH_PATH_C(path.local8Bit()), F_OK) != 0) {
            QMessageBox::information(0, QObject::tr("口袋英语"), QObject::tr("资源包没有找到\n请重新插入带有资源包的U盘/SD卡"));
        } else {
            printf("SelectGroupControl begin\n");
            SelectGroupControl control(groups, m_mode);
            control.showView();
        }
    } else {
        if (lessonMissing(name)) {
            QMessageBox::information(0, QObject::tr("口袋英语"), QObject::tr("同步课件没有找到\n请重新插入带有同步课件的U盘/SD卡"));
            closeView();
        } else {
            SelectGroupControl control(groups, m_mode);
            control.showView();
        }
    }
    if (groups)
        delete groups;
    printf("SelectGroupControl end\n");
}

void SelectCategoryControl::selectPackage(bool nflash)
{
    if (m_searching)
        return;
    ResourceDAO *dao = gDAOFactory->createProductResourceDAO();
    if (!nflash) {
        List<Package> *packages = dao->getPackages();
        SelectPackageControl control(packages, m_mode);
        control.showView();
        delete packages;
    }
    if (m_chosen)
        delete m_chosen;
    m_chosen = 0;
    if (m_packages) {
        delete m_packages;
        m_packages = 0;
    } else if (m_package) {
        delete m_package;
        m_package = 0;
    }
    Config cfg("pocketeng");
    cfg.setGroup("defaultPkg");
    int id = cfg.readNumEntry("uuid", -2);
    Package *p = 0;
    List<Package> *packages = 0;
    if (nflash)
        id = -1;
    if (id != -2) {
        p = dao->getPackage(id);
        if (p == 0) {
            cfg.writeEntry("uuid", -2);
            cfg.write();
        }
    }
    if (p == 0) {
        packages = dao->getPackages();
        if (packages) {
            p = packages->list->first();
            if (p) {
                cfg.writeEntry("uuid", p->getMID());
                cfg.write();
            }
        }
    }
    if (p) {
        printf("%s,%d\n", __PRETTY_FUNCTION__, 241);
        m_chosen = p->getCategories();
        if (m_chosen) {
            printf("%s,%d\n", __PRETTY_FUNCTION__, 247);
            printf("category count=%d\n", m_chosen->list->count());
            if ((int)m_chosen->list->count() > 0) {
                Package *owner = m_chosen->list->first()->ownerPackage();
                if (!QFile::exists(owner->getPath()))
                    m_chosen->list->clear();
            }
            m_ui->updateView(m_chosen);
            printf("update Category view ok\n");
        }
    }
    m_packages = packages;
    m_package = p;
    if (dao)
        delete dao;
}

void SelectCategoryControl::openNFlashList()
{
    if (m_searching)
        return;
    ResourceDAO *dao = gDAOFactory->createProductResourceDAO();
    Package *p = dao->getPackage(-1);
    bool search = true;
    if (p) {
        delete p;
        delete dao;
        QMessageBox box(QObject::tr("提示"), QObject::tr("上次已经搜索了同步课件,\n是否再次搜索?"), QMessageBox::NoIcon,
                        QMessageBox::Yes | QMessageBox::Default, QMessageBox::No | QMessageBox::Escape, 0);
        if (box.exec() != QMessageBox::Yes)
            search = false;
    } else {
        delete dao;
    }
    if (search) {
        PackageManagerImpl manager;
        m_searching = true;
        printf("searching NFlash...\n");
        manager.renewNFlashFileList();
        m_searching = false;
    }
    Config cfg("pocketeng");
    cfg.setGroup("defaultPkg");
    cfg.writeEntry("uuid", -1);
    cfg.write();
    selectPackage(true);
}

void SelectCategoryControl::openCatHelp(int index)
{
    if (m_searching)
        return;
    printf("openCatHelp:%d\n", index);
    Category *category;
    if (m_chosen)
        category = m_chosen->list->at(index);
    else
        category = m_categories->list->at(index);
    if (category == 0)
        return;
    if (category->ownerPackage()->getMID() == -1) {
        Global::execute("helpbrowser", "PL_NFlashHelp.html");
        return;
    }
    QString path = category->ownerPackage()->getPath();
    if (PL_EngineInit(path.local8Bit()) != 0) {
        printf("oops, PL_EngineInit error!\n");
        return;
    }
    char *buf = (char *)malloc(10240);
    if (buf == 0) {
        PL_EngineFinal();
        return;
    }
    memset(buf, 0, 10240);
    PL_GetCategoryHelp(category->getIndex(), 10240, buf);
    FILE *fp = fopen(NOAH_PATH_C("/tmp/pl_1234_help_cat.html"), "wb+");
    if (fp == 0) {
        free(buf);
        PL_EngineFinal();
        return;
    }
    fwrite("<qt bgcolor=\"#FFFFFF\" text=\"#000000\">\n", 1, 38, fp);
    fwrite("<font color=\"#000000\">\n", 1, 23, fp);
    int len = strlen(buf);
    if (len > 3 && buf[0] == '\xEF' && buf[1] == '\xBB' && buf[2] == '\xBF')
        fwrite(buf + 3, 1, len - 3, fp);
    else
        fwrite(buf, 1, len, fp);
    fwrite("\n</font></qt>", 1, 13, fp);
    fclose(fp);
    free(buf);
    PL_EngineFinal();
    Global::execute("helpbrowser", "/tmp/pl_1234_help_cat.html");
}
