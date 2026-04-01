/*
**********************************************************************
* (1) 版权信息
* Copyright (c) 2025 华南师范大学计算机学院 All Rights Reserved.
*
* (2) 文件基本信息
* 文件名称：main.cpp
* 标识符：SCNU_CS_QLW_MAIN_CPP_001
* 摘要/模块功能说明：程序入口，初始化并启动 Qt 应用
*
* (3) 当前版本与作者信息
* 当前版本号：V1.0.0
* 作者/修改者：戚林伟
* 完成日期：2025-12-10
*
* (4) 版本历史信息
* V1.0.0 【2025-12-10】 戚林伟 - 初始版本，完成模块核心功能开发
**********************************************************************
*/
#include "mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return a.exec();
}
