#include "setpath.h"
#include "ui_setpath.h"
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QMimeData>


Setpath::Setpath(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Setpath)
{
    ui->setupUi(this);
    le_n = ui->le_n;
    le_p = ui->le_p;
    this->setAcceptDrops(true);
    le_n->setText(name);
    le_p->setText(path);
}

Setpath::~Setpath()
{
    delete ui;
}

QString Setpath::getName()
{
    return name;
}

QString Setpath::getPath()
{
    return path;
}
void Setpath::dragEnterEvent(QDragEnterEvent* e)
{
    if (e->mimeData()->hasUrls())
    {
        e->acceptProposedAction();	//放行，否则不会执行dropEvent()函数
    }
}
void Setpath::dropEvent(QDropEvent* e)
{
    QList<QUrl> urls = e->mimeData()->urls();
        if (urls.isEmpty()) return;
        QString qStr = urls.first().toLocalFile();
        path = qStr;
        ui->le_p->setText(path);
        qDebug()<<qStr<<endl;

}


void Setpath::on_le_n_editingFinished()
{
    name = ui->le_n->text();
}
void Setpath::on_le_p_editingFinished()
{
    path = ui->le_p->text();
}


void Setpath::on_toolButton_clicked()
{
    static QMessageBox msbox(QMessageBox::NoIcon,"选择", "选择文件或文件夹",
                             QMessageBox::Open | QMessageBox::Save |QMessageBox::Cancel, NULL);
    msbox.button(QMessageBox::Open)->setText("选择文件夹");
    msbox.button(QMessageBox::Save)->setText("选择文件");
    msbox.button(QMessageBox::Cancel)->setText("取消");

    int result=msbox.exec();
    switch (result)
       {
       case QMessageBox::Save:
           qDebug()<<"Yes";
           path = QFileDialog::getOpenFileName(this,tr("选择文件"),"./");
           break;
       case QMessageBox::Open:
           qDebug()<<"NO";
           path = QFileDialog::getExistingDirectory(this,tr("选择文件夹"),"./");
           break;
       }


    ui->le_p->setText(path);


}

