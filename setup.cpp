#include "setup.h"
#include "ui_setup.h"


Setup::Setup(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Setup),
    config("config.ini", QSettings::IniFormat)
{
    ui->setupUi(this);

    logo4.load(pathlogo);
    // this->setParent(parent);
     this->setWindowTitle("setup");
     this->setWindowIcon(QIcon(pathicon));

     ui->groupBox->installEventFilter(this);

     ui->logo_4->setIcon(logo4);


     le_m[0] = ui->le_m_1;
     le_m[1] = ui->le_m_2;
     le_m[2] = ui->le_m_3;
     le_m[3] = ui->le_m_4;
     le_m[4] = ui->le_m_5;
     le_m[5] = ui->le_m_6;

     wt1[0] = ui->wt1_1;  wt2[0] = ui->wt2_1;  wt3[0] = ui->wt3_1;
     wt1[1] = ui->wt1_2;  wt2[1] = ui->wt2_2;  wt3[1] = ui->wt3_2;
     wt1[2] = ui->wt1_3;  wt2[2] = ui->wt2_3;  wt3[2] = ui->wt3_3;
     wt1[3] = ui->wt1_4;  wt2[3] = ui->wt2_4;  wt3[3] = ui->wt3_4;
     wt1[4] = ui->wt1_5;  wt2[4] = ui->wt2_5;  wt3[4] = ui->wt3_5;
     wt1[5] = ui->wt1_6;  wt2[5] = ui->wt2_6;  wt3[5] = ui->wt3_6;

     wt4[0] = ui->wt4_1;  wt5[0] = ui->wt5_1;  wt6[0] = ui->wt6_1;
     wt4[1] = ui->wt4_2;  wt5[1] = ui->wt5_2;  wt6[1] = ui->wt6_2;
     wt4[2] = ui->wt4_3;  wt5[2] = ui->wt5_3;  wt6[2] = ui->wt6_3;
     wt4[3] = ui->wt4_4;  wt5[3] = ui->wt5_4;  wt6[3] = ui->wt6_4;
     wt4[4] = ui->wt4_5;  wt5[4] = ui->wt5_5;  wt6[4] = ui->wt6_5;
     wt4[5] = ui->wt4_6;  wt5[5] = ui->wt5_6;  wt6[5] = ui->wt6_6;

    /************************首次启动******************************************/
     if(!config.contains("hotKey/hotKey"))
     {
         config.setValue("hotKey/hotKey", hotKey);
     }

     if(!config.contains("menu/nameMenu1"))
     {
         for(int i=0;i<6;i++)
         {
             config.setValue(menuNameConfig[i], nameMenu[i]);
             config.setValue(sub1NameConfig[i], nameSub1[i]);
             config.setValue(sub2NameConfig[i], nameSub2[i]);
             config.setValue(sub3NameConfig[i], nameSub3[i]);
             config.setValue(sub4NameConfig[i], nameSub4[i]);
             config.setValue(sub5NameConfig[i], nameSub5[i]);
             config.setValue(sub6NameConfig[i], nameSub6[i]);
         }
     }

     if(!config.contains("isSoundOn"))
     {
        config.setValue("isSoundOn", 1);
     }

     if(!config.contains("iconSize"))
     {
        config.setValue("iconSize", 32);
     }


     configRead();

     ui->tb0->setStyle(new CustomTabStyle);
     ui->tb30->setStyle(new CustomTabStyle);
}

Setup::~Setup()
{
    delete ui;
}

void Setup::configWrite()
{

    for(int i=0;i<6;i++)
    {
        config.setValue(menuNameConfig[i], le_m[i]->text());
        config.setValue(sub1NameConfig[i], wt1[i]->name);
        config.setValue(sub2NameConfig[i], wt2[i]->name);
        config.setValue(sub3NameConfig[i], wt3[i]->name);
        config.setValue(sub4NameConfig[i], wt4[i]->name);
        config.setValue(sub5NameConfig[i], wt5[i]->name);
        config.setValue(sub6NameConfig[i], wt6[i]->name);
        config.setValue(sub1PathConfig[i], wt1[i]->path);
        config.setValue(sub2PathConfig[i], wt2[i]->path);
        config.setValue(sub3PathConfig[i], wt3[i]->path);
        config.setValue(sub4PathConfig[i], wt4[i]->path);
        config.setValue(sub5PathConfig[i], wt5[i]->path);
        config.setValue(sub6PathConfig[i], wt6[i]->path);
    }
    hotKey = "";
    if(ui->rbAlt->isChecked())
    {
        hotKey += "Alt+";
    }
    if (ui->rbCtrl->isChecked()) {
        hotKey += "Ctrl+";
    }
    if (ui->rbShift->isChecked())
    {
        hotKey += "Shift+";
    }

    hotKey += ui->le_s->text();
    config.setValue("hotKey/hotKey", hotKey);

    /*********logo******/

    if(ui->logo_1->isChecked())
    {
        config.setValue("logo", 1);
    }
    else if(ui->logo_2->isChecked())
    {
        config.setValue("logo", 2);
    }
    else if(ui->logo_3->isChecked())
    {
        config.setValue("logo", 3);
    }
    else if(ui->logo_4->isChecked())
    {
        config.setValue("logo", 4);
    }
    /***********开机启动和声音***********/
    if(ui->isRunself->isChecked())
    {
        config.setValue("isRunself", 1);
    }
    else
    {
        config.setValue("isRunself", 0);
    }

    if(ui->isSoundOn->isChecked())
    {
        config.setValue("isSoundOn", 1);
    }
    else
    {
        config.setValue("isSoundOn", 0);
    }



}

void Setup::configRead()
{


    /*********路径***************/
    for(int i=0;i<6;i++)
    {
        nameMenu[i] =config.value(menuNameConfig[i]).toString();
        nameSub1[i] =config.value(sub1NameConfig[i]).toString();
        nameSub2[i] =config.value(sub2NameConfig[i]).toString();
        nameSub3[i] =config.value(sub3NameConfig[i]).toString();
        nameSub4[i] =config.value(sub4NameConfig[i]).toString();
        nameSub5[i] =config.value(sub5NameConfig[i]).toString();
        nameSub6[i] =config.value(sub6NameConfig[i]).toString();
        pathSub1[i] =config.value(sub1PathConfig[i]).toString();
        pathSub2[i] =config.value(sub2PathConfig[i]).toString();
        pathSub3[i] =config.value(sub3PathConfig[i]).toString();
        pathSub4[i] =config.value(sub4PathConfig[i]).toString();
        pathSub5[i] =config.value(sub5PathConfig[i]).toString();
        pathSub6[i] =config.value(sub6PathConfig[i]).toString();

        le_m[i]->setText(nameMenu[i]);
        wt1[i]->name = nameSub1[i];
        wt2[i]->name = nameSub2[i];
        wt3[i]->name = nameSub3[i];
        wt4[i]->name = nameSub4[i];
        wt5[i]->name = nameSub5[i];
        wt6[i]->name = nameSub6[i];
        wt1[i]->path = pathSub1[i];
        wt2[i]->path = pathSub2[i];
        wt3[i]->path = pathSub3[i];
        wt4[i]->path = pathSub4[i];
        wt5[i]->path = pathSub5[i];
        wt6[i]->path = pathSub6[i];

        wt1[i]->le_n->setText(nameSub1[i]);
        wt2[i]->le_n->setText(nameSub2[i]);
        wt3[i]->le_n->setText(nameSub3[i]);
        wt4[i]->le_n->setText(nameSub4[i]);
        wt5[i]->le_n->setText(nameSub5[i]);
        wt6[i]->le_n->setText(nameSub6[i]);

        wt1[i]->le_p->setText(pathSub1[i]);
        wt2[i]->le_p->setText(pathSub2[i]);
        wt3[i]->le_p->setText(pathSub3[i]);
        wt4[i]->le_p->setText(pathSub4[i]);
        wt5[i]->le_p->setText(pathSub5[i]);
        wt6[i]->le_p->setText(pathSub6[i]);

    }
    /***********热键*******************/
    hotKey = config.value("hotKey/hotKey").toString();
    qDebug()<<hotKey<<endl;

    if(hotKey.contains("Alt",Qt::CaseSensitive))
    {
        qDebug()<<"rbAlt"<<endl;
        ui->rbAlt->setChecked(true);
    }
    else
    {
        ui->rbAlt->setChecked(false);
    }

    if(hotKey.contains("Ctrl",Qt::CaseSensitive))
    {
        qDebug()<<"rbCtrl"<<endl;
        ui->rbCtrl->setChecked(true);
    }
    else
    {
        ui->rbCtrl->setChecked(false);
    }

    if(hotKey.contains("Shif",Qt::CaseSensitive))
    {
        qDebug()<<"rbShift"<<endl;
        ui->rbShift->setChecked(true);
    }
    else
    {
        ui->rbShift->setChecked(false);
    }

    QStringList list = hotKey.split("+");

    ui->le_s->setText(list.at(list.count()-1));

    /********logo*************/
    logo_which = config.value("logo").toInt();

    switch (logo_which) {

    case 1: {
                ui->logo_1->setChecked(true);
                logo.load(":/Image/01.png");
                break;
            }
    case 2: {
                ui->logo_2->setChecked(true);
                logo.load(":/Image/02.png");
                break;
            }
    case 3: {
                ui->logo_3->setChecked(true);
                logo.load(":/Image/03.png");
                break;
            }
    case 4: {
                ui->logo_4->setChecked(true);
                logo = logo4;
                break;
            }

    }
    /***********开机启动和声音********************/
    isRunself = config.value("isRunself").toBool();
    isSoundOn = config.value("isSoundOn").toBool();

    ui->isRunself->setChecked(isRunself);
    ui->isSoundOn->setChecked(isSoundOn);

    /***************图标大小********************/
    iconSize = config.value("iconSize").toInt();
    ui->iconSize->setText(QString::number(iconSize));

}


void Setup::on_pushButton_clicked()
{
    configWrite();
    configRead();
    emit mySignal();
    this->hide();

    QFileInfo fileInfo(wt1[0]->path);
    QFileIconProvider icon;
    QPixmap pixmap = icon.icon(fileInfo).pixmap(32,32);

    SetProcessAutoRunSelf(isRunself); //开机启动

    //ui->rb->setIcon(QIcon(pixmap));

}

void Setup::on_pushButton_2_clicked()
{
    this->hide();
}
void Setup::keyPressEvent(QKeyEvent *event)
{


    qDebug()<<event->key()<<endl;
    qDebug()<<event->text()<<endl;
    if(ui->tb0->currentIndex() == 0)  //只有在第一页时才可使用
    {
        if(event->key() >= 16777264 && event->key() <= 16777275)
        {

            ui->le_s->setText("F" + QString::number(event->key() - 16777263));
        }
        else if(!event->text().isNull() && event->key() != 16777216 && event->key() !=16777221 )
        {
            ui->le_s->setText(event->text());
        }

    }



}

bool Setup::eventFilter(QObject *watched, QEvent *event)
{

    if(ui->groupBox == watched) {

        if(QEvent::Enter == event->type())
        {            //鼠标进入
           event->accept();
        }
        else
           event->ignore();



     }
    return QWidget::eventFilter(watched, event);
}

void Setup::closeEvent(QCloseEvent *event)
{
    qDebug()<<"close"<<endl;
    event->ignore();
    this->hide();
}


void Setup::on_bt_logo_clicked()
{
    QString pathTemp = QFileDialog::getOpenFileName(this,tr("选择文件"),"./","*jpg *png");
    QPixmap imageTemp(pathTemp);
    QDir img;
    if (!img.exists("./img"))
    {
            bool res = img.mkpath("./img");
            qDebug() << "新建目录是否成功" << res;
     }

    imageTemp.save(pathlogo);
    logo4.load(pathlogo);
    ui->logo_4->setIcon(logo4);
}


//设置程序自启动 appPath程序路径
void Setup::SetProcessAutoRunSelf(bool isRun)
{

    QString appPath = qApp->applicationFilePath();
    qDebug()<<appPath<<endl;
    QSettings settings("HKEY_CURRENT_USER\\SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Run",
                       QSettings::Registry64Format);

    //以程序名称作为注册表中的键
    //根据键获取对应的值（程序路径）
    QFileInfo fInfo(appPath);
    QString name = fInfo.baseName();
    QString path = settings.value(name).toString();

    qDebug()<<name<<endl;
    qDebug()<<path<<endl;
    //如果注册表中的路径和当前程序路径不一样，
    //则表示没有设置自启动或自启动程序已经更换了路径
    //toNativeSeparators的意思是将"/"替换为"\"
    QString newPath = QDir::toNativeSeparators(appPath);
    qDebug()<<newPath<<endl;
    if(isRun)
    {
        if (path != newPath)
        {
            settings.setValue(name, newPath);
            qDebug()<<"开机启动"<<endl;
        }
    }
    else
    {
        settings.remove(name);
        qDebug()<<"关闭开机启动"<<endl;
    }

    settings.sync();
    if (settings.status() != QSettings::NoError) {
        QMessageBox::warning(this, QStringLiteral("Warning"), QStringLiteral("开机启动设置保存失败。"));
    }
}

void Setup::on_bt_update_clicked()
{
    QDesktopServices::openUrl(QUrl(QString("http://rushloader.liuss.top")));
}

void Setup::on_iconSize_editingFinished()
{
    /**********图标大小***************/

    if(32 <= ui->iconSize->text().toInt() && ui->iconSize->text().toUInt() <= 64 )
    {
        config.setValue("iconSize", ui->iconSize->text());
    }
    else
    {
        QMessageBox::information(NULL,QStringLiteral("Warning"),QStringLiteral("Size:32-64"));

    }
}
