#include "rushloader.h"

#include <QApplication>
#include <QSharedMemory>
#include <QDesktopWidget>
#include <QMessageBox>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);   
    QSharedMemory shared("rushloader");
    if(shared.attach())//共享内存被占用则直接返回
    {
        QMessageBox::information(NULL,QStringLiteral("Warning"),QStringLiteral("Rushloader is alreadly running!"));
        return 0;
    }
    shared.create(1);//共享内存没有被占用则创建UI
    RushLoader w;
    return a.exec();
}
