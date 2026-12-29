#include "SelectFunctionControl.h"

#include <qmessagebox.h>
#include <qpe/config.h>
#include <stdio.h>

#include "PLObject.h"
#include "PrepareUI.h"
#include "SelectCategoryControl.h"
#include "SelectFunctionUI.h"
#include <qpe/noahrootfs.h>

SelectFunctionControl::SelectFunctionControl()
    : m_ui(0)
{
    m_ui = new SelectFunctionUI(this);
}

SelectFunctionControl::~SelectFunctionControl()
{
    if (m_ui)
        delete m_ui;
    m_ui = 0;
}

void SelectFunctionControl::showView()
{
    m_ui->exec(false);
}

void SelectFunctionControl::closeView()
{
    m_ui->close();
}

void SelectFunctionControl::selectFunction(E_PL_FunctionMode mode)
{
    ResourceDAO *dao = gDAOFactory->createProductResourceDAO();
    Config cfg("pocketeng");
    cfg.setGroup("defaultPkg");
    int id = cfg.readNumEntry("uuid", -2);
    Package *p = 0;
    List<Package> *packages = 0;
    if (id != -2) {
        p = dao->getPackage(id);
        if (p == 0) {
            cfg.writeEntry("uuid", -2);
            cfg.write();
        }
    }
    if (p == 0) {
        packages = dao->getPackages();
        if (packages == 0) {
            PrepareUI prepare;
            prepare.exec(false);
            packages = dao->getPackages();
        }
        if (packages) {
            p = packages->list->first();
            if (p) {
                cfg.writeEntry("uuid", p->getMID());
                cfg.write();
            }
        } else {
            QMessageBox::information(0, QObject::tr("口袋英语"), QObject::tr("没有数据包,请到\nwww.noahedu.com下载"));
        }
    }
    delete dao;
    if (p) {
        List<Category> *categories = p->getCategories();
        if (categories) {
            {
                SelectCategoryControl control(categories, mode);
                control.showView();
                printf("SelectCategoryControl end...\n");
            }
            delete categories;
        } else {
            QMessageBox box(QObject::tr("提示"), QObject::tr("同步课件没有找到\n请重新插入带有同步课件的U盘/SD卡"), QMessageBox::NoIcon,
                            QMessageBox::Yes | QMessageBox::Default, QMessageBox::No, 0);
            if (box.exec() == QMessageBox::No)
                remove(NOAH_PATH_C("/opt/QtPalmtop/Settings/pocketeng.conf"));
        }
    }
    if (packages)
        delete packages;
    else if (p)
        delete p;
}

void SelectFunctionControl::gotoExercise()
{
    selectFunction(PL_Exercise);
}

void SelectFunctionControl::gotoStudy()
{
    selectFunction(PL_Study);
}

void SelectFunctionControl::gotoTest()
{
    selectFunction(PL_Test);
}
