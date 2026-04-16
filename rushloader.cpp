#include "rushloader.h"
#include "ui_rushloader.h"

static QSound sound1(":/sound/sound.wav");
static QSound sound2(":/sound/sound2.wav");


RushLoader::RushLoader(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::RushLoader)
{
    ui->setupUi(this);

    w.configRead();
    initUi();

    this->setWindowIcon(QIcon(pathicon));
    this->setWindowTitle("Rushloader");

    m_menu = new QMenu(this);
    m_setup = new QAction(m_menu);
    m_close = new QAction(m_menu);
    m_setup->setText("setup");
    m_close->setText("close");
    m_menu->addAction(m_setup);
    m_menu->addAction(m_close);

    setWindowFlags(Qt::FramelessWindowHint|Qt::WindowStaysOnTopHint);//设置窗体无边框|Qt::WindowStaysOnTopHint
    setAttribute(Qt::WA_TranslucentBackground);//设置背景透明

    m_systemTray = new QSystemTrayIcon(this);
    m_systemTray->setContextMenu(m_menu);
    m_systemTray->setIcon(QIcon(pathicon));	//写.qrc文件中的资源路径
    m_systemTray->setToolTip(QObject::trUtf8("Rushloader"));
    m_systemTray->show();

    connect(m_setup, &QAction::triggered, this, &RushLoader::setup);
    connect(m_close, &QAction::triggered, this, &RushLoader::close);
    connect(shortcut, &QxtGlobalShortcut::activated,
        [=]() {qDebug() << "shortcut activated";initMenu();this->show();QCursor::setPos(this->x()+250, this->y()+250);}); //this->setGeometry(m_p.x()-250, m_p.y()-250, 500, 500);

    QString message = "Rushloader已启动,按【" + w.hotKey + "】呼出主界面";

    QMessageBox::information(NULL, "提示", message, QMessageBox::Yes);

    connect(&w, &Setup::mySignal, this, &RushLoader::initUi);



}

RushLoader::~RushLoader()
{
    delete ui;
}
void RushLoader::initConfig()
{


}
void RushLoader::initUi()
{
    QFont lb_font("新宋体", 12, 75);
    for(int i=0;i<6;i++)
    {
       nameMenu[i] = w.nameMenu[i];
       nameSub1[i] = w.nameSub1[i];
       nameSub2[i] = w.nameSub2[i];
       nameSub3[i] = w.nameSub3[i];
       nameSub4[i] = w.nameSub4[i];
       nameSub5[i] = w.nameSub5[i];
       nameSub6[i] = w.nameSub6[i];
       pathSub1[i] = w.pathSub1[i];
       pathSub2[i] = w.pathSub2[i];
       pathSub3[i] = w.pathSub3[i];
       pathSub4[i] = w.pathSub4[i];
       pathSub5[i] = w.pathSub5[i];
       pathSub6[i] = w.pathSub6[i];
    }
    QPixmap bt_n(pathbt_n);
    QPixmap m_1(pathm_1);
    QPixmap m_2(pathm_2);
    QPixmap m_3(pathm_3);
    QPixmap m_4(pathm_4);
    QPixmap m_5(pathm_5);
    QPixmap m_6(pathm_6);
    QPixmap m_logo(":/Image/m_logo.png");

    QPixmap masks[6];
    masks[0] = m_1;
    masks[1] = m_2;
    masks[2] = m_3;
    masks[3] = m_4;
    masks[4] = m_5;
    masks[5] = m_6;

    bt[0] = ui->bt_1;
    bt[1] = ui->bt_2;
    bt[2] = ui->bt_3;
    bt[3] = ui->bt_4;
    bt[4] = ui->bt_5;
    bt[5] = ui->bt_6;

    lb[0] = ui->lb_1;
    lb[1] = ui->lb_2;
    lb[2] = ui->lb_3;
    lb[3] = ui->lb_4;
    lb[4] = ui->lb_5;
    lb[5] = ui->lb_6;

    icon[0] = ui->icon_1;
    icon[1] = ui->icon_2;
    icon[2] = ui->icon_3;
    icon[3] = ui->icon_4;
    icon[4] = ui->icon_5;
    icon[5] = ui->icon_6;


    for(int i=0;i<6;i++)
    {
        bt[i]->installEventFilter(this);
        bt[i]->setGeometry(0, 0,500, 500);
        bt[i]->resize(bt_n.size());
        bt[i]->setIcon(bt_n);
        bt[i]->setIconSize(bt_n.size());
        bt[i]->setFlat(1);
        bt[i]->setMask(masks[i].mask());

        lb[i]->installEventFilter(this);
        lb[i]->setAttribute(Qt::WA_TransparentForMouseEvents, true);
        lb[i]->setFont(lb_font);
        lb[i]->setText(nameMenu[i]);
        lb[i]->setAlignment(Qt::AlignHCenter);

        icon[i]->installEventFilter(this);
        icon[i]->setAttribute(Qt::WA_TransparentForMouseEvents, true);
        //icon[i]->setFont(lb_font);
        //icon[i]->setText(nameMenu[i]);
        //icon[i]->setAlignment(Qt::AlignHCenter);


        qDebug()<<i<<"already"<<endl;

    }
    if(w.logo.isNull())
    {
        logo.load(":/Image/01.png");
    }
    else
    {
        logo = w.logo;
    }

        ui->logo->setMask(m_logo);
        ui->logo->setPixmap(logo);
    /*icon[0]->setGeometry(135, 50, 32, 32);//
    icon[1]->setGeometry(340, 50, 32, 32);//
    icon[2]->setGeometry(450, 235, 32, 32);
    icon[3]->setGeometry(355, 400, 32, 32);
    icon[4]->setGeometry(135, 400, 32, 32);
    icon[5]->setGeometry(20, 235, 32, 32);*/
    qDebug()<<w.iconSize<<"iconSize"<<endl;
    icon[0]->setGeometry(135, 50 , w.iconSize, w.iconSize);//
    icon[1]->setGeometry(300, 50 , w.iconSize, w.iconSize);//
    icon[2]->setGeometry(415, 220, w.iconSize, w.iconSize);
    icon[3]->setGeometry(300, 380, w.iconSize, w.iconSize);
    icon[4]->setGeometry(135, 380, w.iconSize, w.iconSize);
    icon[5]->setGeometry(30 , 220, w.iconSize, w.iconSize);


    ui->lb_1->setGeometry(190 - ui->lb_1->width()/2, 155 - ui->lb_1->height()/2, ui->lb_1->width(), ui->lb_1->height());
    ui->lb_2->setGeometry(310 - ui->lb_2->width()/2, 155 - ui->lb_2->height()/2, ui->lb_2->width(), ui->lb_2->height());
    ui->lb_3->setGeometry(365 - ui->lb_3->width()/2, 255 - ui->lb_3->height()/2, ui->lb_3->width(), ui->lb_3->height());
    ui->lb_4->setGeometry(310 - ui->lb_4->width()/2, 355 - ui->lb_4->height()/2, ui->lb_4->width(), ui->lb_4->height());
    ui->lb_5->setGeometry(190 - ui->lb_5->width()/2, 355 - ui->lb_5->height()/2, ui->lb_5->width(), ui->lb_5->height());
    ui->lb_6->setGeometry(135 - ui->lb_6->width()/2, 255 - ui->lb_6->height()/2, ui->lb_6->width(), ui->lb_6->height());

    ui->logo->setGeometry(250 - 35, 250 - 35, 70, 70);
    ui->logo->setAttribute(Qt::WA_TransparentForMouseEvents, true);

    registerShortcut();

}

bool RushLoader::registerShortcut()
{
    const QKeySequence keySequence(w.hotKey);
    if (keySequence.isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("Warning"), QStringLiteral("快捷键配置为空，请重新设置。"));
        return false;
    }

    if (!shortcut->setShortcut(keySequence)) {
        QMessageBox::warning(this, QStringLiteral("Warning"), QStringLiteral("全局快捷键注册失败，请更换快捷键。"));
        return false;
    }

    return true;
}

bool RushLoader::openConfiguredPath(const QString &path)
{
    if (path.trimmed().isEmpty()) {
        this->show();
        QMessageBox::warning(this, QStringLiteral("Warning"), QStringLiteral("未配置应用路径。"));
        return false;
    }

    QFileInfo fileInfo(path);
    if (!fileInfo.exists()) {
        this->show();
        QMessageBox::warning(this, QStringLiteral("Warning"), QStringLiteral("配置的路径不存在。"));
        return false;
    }

    if (!QDesktopServices::openUrl(QUrl::fromLocalFile(fileInfo.absoluteFilePath()))) {
        this->show();
        QMessageBox::warning(this, QStringLiteral("Warning"), QStringLiteral("无法打开配置的路径。"));
        return false;
    }

    return true;
}

void RushLoader::initMenu()
{
    flag = 0;
    for(int i=0; i<6; i++)
    {
        lb[i]->setText(nameMenu[i]);
        icon[i]->hide();
    }

}

void RushLoader::closeEvent(QCloseEvent *event)
{

}

void RushLoader::paintEvent(QPaintEvent *)
{
    QPainter p;
    QPixmap bg(pathbg);
    p.begin(this);

    p.drawPixmap(rect(), bg);

    p.end();

}





bool RushLoader::eventFilter(QObject *watched, QEvent *event)
{
    QPixmap bt_n(pathbt_n);
    QPixmap bt_p(pathbt_p);

    if(ui->bt_1 == watched || ui->lb_1 == watched) {

        if(QEvent::Enter == event->type())
        {            //鼠标进入
           ui->bt_1->setIcon(bt_p);

            sound1play(w.isSoundOn);
            qDebug()<<"1 enter"<<endl;
        }

        else if (QEvent::Leave == event->type())
        { //鼠标离开
            ui->bt_1->setIcon(bt_n);

        }

     }

    else if(ui->bt_2 == watched || ui->lb_2 == watched) {

        if(QEvent::Enter == event->type())
        {            //鼠标进入
           ui->bt_2->setIcon(bt_p);
           sound1play(w.isSoundOn);
           qDebug()<<"2 enter"<<endl;
        }

        else if (QEvent::Leave == event->type())
        { //鼠标离开
            ui->bt_2->setIcon(bt_n);

        }

     }

   else if(ui->bt_3 == watched || ui->lb_3 == watched) {

        if(QEvent::Enter == event->type())
        {            //鼠标进入
           ui->bt_3->setIcon(bt_p);
           sound1play(w.isSoundOn);
           qDebug()<<"3 enter"<<endl;
        }

        else if (QEvent::Leave == event->type())
        { //鼠标离开
            ui->bt_3->setIcon(bt_n);

        }

     }
    else if(ui->bt_4 == watched || ui->lb_4 == watched) {

        if(QEvent::Enter == event->type())
        {            //鼠标进入
           ui->bt_4->setIcon(bt_p);
           sound1play(w.isSoundOn);
           qDebug()<<"4 enter"<<endl;
        }

        else if (QEvent::Leave == event->type())
        { //鼠标离开
            ui->bt_4->setIcon(bt_n);

        }

     }

    else if(ui->bt_5 == watched || ui->lb_5 == watched) {

        if(QEvent::Enter == event->type())
        {            //鼠标进入
           ui->bt_5->setIcon(bt_p);
           sound1play(w.isSoundOn);
            qDebug()<<"5 enter"<<endl;
        }

        else if (QEvent::Leave == event->type())
        { //鼠标离开
            ui->bt_5->setIcon(bt_n);

        }

     }

    else if(ui->bt_6 == watched || ui->lb_6 == watched) {

        if(QEvent::Enter == event->type())
        {            //鼠标进入
           ui->bt_6->setIcon(bt_p);
           sound1play(w.isSoundOn);
           qDebug()<<"6 enter"<<endl;
        }

        else if (QEvent::Leave == event->type())
        { //鼠标离开
            ui->bt_6->setIcon(bt_n);

        }

     }

        return QWidget::eventFilter(watched, event);

}

void RushLoader::setup()
{

    w.configRead();
    w.show();
    this->hide();
}

void RushLoader::keyPressEvent(QKeyEvent *e)
{
    qDebug()<<e->key()<<endl;

    switch (e->key())
    {
        case 49:
            on_bt_1_clicked();
            break;
        case 50:
            on_bt_2_clicked();
            break;
        case 51:
            on_bt_3_clicked();
            break;
        case 52:
            on_bt_4_clicked();
            break;
        case 53:
            on_bt_5_clicked();
            break;
        case 54:
            on_bt_6_clicked();
            break;
         case 16777216:
         {
            sound2play(w.isSoundOn);
            if(flag == 0)
            {
                this->hide();
            }
            else
            {
                initMenu();
            }

         }

            break;
    }
}
void RushLoader::setIcon(int f)     /*///////////////////////////////////////////////////图标设置*/
{
    switch (f) {
    case 0:
    {
        for(int i=0; i<6;i++)
        {
            icon[i]->hide();
        }
        break;
    }
    case 1:
    {
        for(int i=0; i<6;i++)
        {
            if(pathSub1[i] != "")
            {
                QFileInfo fileInfo(pathSub1[i]);
                QFileIconProvider icon_t;
                QPixmap pixmap = icon_t.icon(fileInfo).pixmap(64,64);
                icon[i]->setPixmap(pixmap);
                icon[i]->show();
            }
            else
            {
                icon[i]->hide();
            }

        }
        break;
    }
    case 2:
    {
        for(int i=0; i<6;i++)
        {
            if(pathSub2[i] != "")
            {
                QFileInfo fileInfo(pathSub2[i]);
                QFileIconProvider icon_t;
                QPixmap pixmap = icon_t.icon(fileInfo).pixmap(64,64);
                icon[i]->setPixmap(pixmap);
                icon[i]->show();
            }
            else
            {
                icon[i]->hide();
            }

        }
        break;
    }
    case 3:
    {
        for(int i=0; i<6;i++)
        {
            if(pathSub3[i] != "")
            {
                QFileInfo fileInfo(pathSub3[i]);
                QFileIconProvider icon_t;
                QPixmap pixmap = icon_t.icon(fileInfo).pixmap(64,64);
                icon[i]->setPixmap(pixmap);
                icon[i]->show();
            }
            else
            {
                icon[i]->hide();
            }

        }
        break;
    }
    case 4:
    {
        for(int i=0; i<6;i++)
        {
            if(pathSub4[i] != "")
            {
                QFileInfo fileInfo(pathSub4[i]);
                QFileIconProvider icon_t;
                QPixmap pixmap = icon_t.icon(fileInfo).pixmap(64,64);
                icon[i]->setPixmap(pixmap);
                icon[i]->show();
            }
            else
            {
                icon[i]->hide();
            }

        }
        break;
    }
    case 5:
    {
        for(int i=0; i<6;i++)
        {
            if(pathSub5[i] != "")
            {
                QFileInfo fileInfo(pathSub5[i]);
                QFileIconProvider icon_t;
                QPixmap pixmap = icon_t.icon(fileInfo).pixmap(64,64);
                icon[i]->setPixmap(pixmap);
                icon[i]->show();
            }
            else
            {
                icon[i]->hide();
            }

        }
        break;
    }
    case 6:
    {
        for(int i=0; i<6;i++)
        {
            if(pathSub6[i] != "")
            {
                QFileInfo fileInfo(pathSub6[i]);
                QFileIconProvider icon_t;
                QPixmap pixmap = icon_t.icon(fileInfo).pixmap(64,64);
                icon[i]->setPixmap(pixmap);
                icon[i]->show();
            }
            else
            {
                icon[i]->hide();
            }

        }
        break;
    }


    }

}
void RushLoader::on_bt_1_clicked() //点击了第一个图标
{

    switch (flag)
    {
        case 0: //在主菜单中点击了分区一
        {
            flag = 1;
            setIcon(flag);
            for(int i=0; i<6; i++)
            {
                sound2play(w.isSoundOn);
                lb[i]->setText(nameSub1[i]);

            }
            break;
        }

        case 1: //在分区一中点击了第一个图标
        {
            this->hide();
            qDebug()<<"1_1"<<endl;
            sound2play(w.isSoundOn);
            openConfiguredPath(pathSub1[0]);
            flag = 0;
            break;
        }
        case 2: //在分区二中点击了第一个图标
        {
            this->hide();
            qDebug()<<"2_1"<<endl;
            sound2play(w.isSoundOn);
            openConfiguredPath(pathSub2[0]);
            flag = 0;

            break;
        }
        case 3:
        {
            this->hide();
            qDebug()<<"3_1"<<endl;
            sound2play(w.isSoundOn);
            openConfiguredPath(pathSub3[0]);
            flag = 0;

            break;
        }
        case 4:
        {
            this->hide();
            qDebug()<<"4_1"<<endl;
            sound2play(w.isSoundOn);
            openConfiguredPath(pathSub4[0]);
            flag = 0;

            break;
        }
        case 5:
        {
            this->hide();
            qDebug()<<"5_1"<<endl;
            sound2play(w.isSoundOn);
            openConfiguredPath(pathSub5[0]);
            flag = 0;

            break;
        }
        case 6:
        {
            this->hide();
            qDebug()<<"6_1"<<endl;
            sound2play(w.isSoundOn);
            openConfiguredPath(pathSub6[0]);
            flag = 0;

            break;
        }

    }

}

void RushLoader::on_bt_2_clicked()
{

    switch (flag)
    {
        case 0: //在主菜单中点击了分区二
        {
            flag = 2;
            setIcon(flag);
            for(int i=0; i<6; i++)
            {
                lb[i]->setText(nameSub2[i]);

                sound2play(w.isSoundOn);
            }
            break;
        }

        case 1: //在分区一中点击了第二个图标
        {
            this->hide();
            qDebug()<<"1_2"<<endl;
            sound2play(w.isSoundOn);
            openConfiguredPath(pathSub1[1]);
            flag = 0;

            break;
        }
        case 2: //在分区二中点击了第二个图标
        {
            this->hide();
            qDebug()<<"2_2"<<endl;
            sound2play(w.isSoundOn);
            openConfiguredPath(pathSub2[1]);
            flag = 0;

            break;
        }
        case 3:
        {
            this->hide();
            qDebug()<<"3_2"<<endl;
            sound2play(w.isSoundOn);
            openConfiguredPath(pathSub3[1]);
            flag = 0;

            break;
        }
        case 4:
        {
            this->hide();
            qDebug()<<"4_2"<<endl;
            sound2play(w.isSoundOn);
            openConfiguredPath(pathSub4[1]);
            flag = 0;

            break;
        }
        case 5:
        {
            this->hide();
            qDebug()<<"5_2"<<endl;
            openConfiguredPath(pathSub5[1]);
            flag = 0;

            break;
        }
        case 6:
        {
            this->hide();
            qDebug()<<"6_2"<<endl;
            sound2play(w.isSoundOn);
            openConfiguredPath(pathSub6[1]);
            flag = 0;

            break;
        }

    }

}

void RushLoader::on_bt_3_clicked()
{

    switch (flag)
    {
        case 0: //在主菜单中点击了分区3
        {
            flag = 3;
            setIcon(flag);
            for(int i=0; i<6; i++)
            {
                lb[i]->setText(nameSub3[i]);

                sound2play(w.isSoundOn);
            }
            break;
        }

        case 1: //在分区1中点击了第3个图标
        {
            this->hide();
            qDebug()<<"1_3"<<endl;
            sound2play(w.isSoundOn);
            openConfiguredPath(pathSub1[2]);
            flag = 0;

            break;
        }
        case 2: //在分区二中点击了第3个图标
        {
            this->hide();
            qDebug()<<"2_3"<<endl;
            sound2play(w.isSoundOn);
            openConfiguredPath(pathSub2[2]);
            flag = 0;

            break;
        }
        case 3:
        {
            this->hide();
            qDebug()<<"3_3"<<endl;
            sound2play(w.isSoundOn);
            openConfiguredPath(pathSub3[2]);
            flag = 0;

            break;
        }
        case 4:
        {
            this->hide();
            qDebug()<<"4_3"<<endl;
            sound2play(w.isSoundOn);
            openConfiguredPath(pathSub4[2]);
            flag = 0;

            break;
        }
        case 5:
        {
            this->hide();
            qDebug()<<"5_3"<<endl;
            sound2play(w.isSoundOn);
            openConfiguredPath(pathSub5[2]);
            flag = 0;

            break;
        }
        case 6:
        {
            this->hide();
            qDebug()<<"6_3"<<endl;
            sound2play(w.isSoundOn);
            openConfiguredPath(pathSub6[2]);
            flag = 0;

            break;
        }

    }

}

void RushLoader::on_bt_4_clicked()
{

    switch (flag)
    {
        case 0: //在主菜单中点击了分区4
        {
            flag = 4;
            for(int i=0; i<6; i++)
            {
                lb[i]->setText(nameSub4[i]);

                sound2play(w.isSoundOn);
            }
            setIcon(flag);
            break;
        }

        case 1: //在分区一中点击了第4个图标
        {
            this->hide();
            qDebug()<<"1_4"<<endl;
            sound2play(w.isSoundOn);
            openConfiguredPath(pathSub1[3]);
            flag = 0;

            break;
        }
        case 2: //在分区二中点击了第4个图标
        {
            this->hide();
            qDebug()<<"2_4"<<endl;
            sound2play(w.isSoundOn);
            openConfiguredPath(pathSub2[3]);
            flag = 0;

            break;
        }
        case 3:
        {
            this->hide();
            qDebug()<<"3_4"<<endl;
            sound2play(w.isSoundOn);
            openConfiguredPath(pathSub3[3]);
            flag = 0;

            break;
        }
        case 4:
        {
            this->hide();
            qDebug()<<"4_4"<<endl;
            sound2play(w.isSoundOn);
            openConfiguredPath(pathSub4[3]);
            flag = 0;

            break;
        }
        case 5:
        {
            this->hide();
            qDebug()<<"5_4"<<endl;
            sound2play(w.isSoundOn);
            openConfiguredPath(pathSub5[3]);
            flag = 0;

            break;
        }
        case 6:
        {
            this->hide();
            qDebug()<<"6_4"<<endl;
            sound2play(w.isSoundOn);
            openConfiguredPath(pathSub6[3]);
            flag = 0;

            break;
        }

    }

}

void RushLoader::on_bt_5_clicked()
{

    switch (flag)
    {
        case 0: //在主菜单中点击了分区5
        {
            flag = 5;
            for(int i=0; i<6; i++)
            {
                lb[i]->setText(nameSub5[i]);

                sound2play(w.isSoundOn);
            }
            setIcon(flag);
            break;
        }

        case 1: //在分区一中点击了第5个图标
        {
            this->hide();
            qDebug()<<"1_5"<<endl;
            sound2play(w.isSoundOn);
            openConfiguredPath(pathSub1[4]);
            flag = 0;

            break;
        }
        case 2: //在分区二中点击了第5个图标
        {
            this->hide();
            qDebug()<<"2_5"<<endl;
            sound2play(w.isSoundOn);
            openConfiguredPath(pathSub2[4]);
            flag = 0;

            break;
        }
        case 3:
        {
            this->hide();
            qDebug()<<"3_5"<<endl;
            sound2play(w.isSoundOn);
            openConfiguredPath(pathSub3[4]);
            flag = 0;

            break;
        }
        case 4:
        {
            this->hide();
            qDebug()<<"4_5"<<endl;
            sound2play(w.isSoundOn);
            openConfiguredPath(pathSub4[4]);
            flag = 0;

            break;
        }
        case 5:
        {
            this->hide();
            qDebug()<<"5_5"<<endl;
            sound2play(w.isSoundOn);
            openConfiguredPath(pathSub5[4]);
            flag = 0;

            break;
        }
        case 6:
        {
            this->hide();
            qDebug()<<"6_5"<<endl;
            sound2play(w.isSoundOn);
            openConfiguredPath(pathSub6[4]);
            flag = 0;

            break;
        }

    }

}

void RushLoader::on_bt_6_clicked()
{  
    switch (flag)
    {
        case 0: //在主菜单中点击了分区6
        {
            flag = 6;
            for(int i=0; i<6; i++)
            {
                lb[i]->setText(nameSub6[i]);

                sound2play(w.isSoundOn);
            }
            setIcon(flag);
            break;
        }

        case 1: //在分区一中点击了第6个图标
        {
            this->hide();
            qDebug()<<"1_6"<<endl;
            sound2play(w.isSoundOn);
            openConfiguredPath(pathSub1[5]);
            flag = 0;

            break;
        }
        case 2: //在分区二中点击了第6个图标
        {
            this->hide();
            qDebug()<<"2_6"<<endl;
            sound2play(w.isSoundOn);
            openConfiguredPath(pathSub2[5]);
            flag = 0;

            break;
        }
        case 3:
        {
            this->hide();
            qDebug()<<"3_6"<<endl;
            sound2play(w.isSoundOn);
            openConfiguredPath(pathSub3[5]);
            flag = 0;

            break;
        }
        case 4:
        {
            this->hide();
            qDebug()<<"4_6"<<endl;
            sound2play(w.isSoundOn);
            openConfiguredPath(pathSub4[5]);
            flag = 0;

            break;
        }
        case 5:
        {
            this->hide();
            qDebug()<<"5_6"<<endl;
            sound2play(w.isSoundOn);
            openConfiguredPath(pathSub5[5]);
            flag = 0;

            break;
        }
        case 6:
        {
            this->hide();
            qDebug()<<"6_6"<<endl;
            sound2play(w.isSoundOn);
            openConfiguredPath(pathSub6[5]);
            flag = 0;

            break;
        }

    }

}

void RushLoader::sound1play(bool isSoundOn)
{
    qDebug()<<isSoundOn<<endl;
    if(isSoundOn)
    {
        sound1.play();
    }
}

void RushLoader::sound2play(bool isSoundOn)
{
    qDebug()<<isSoundOn<<endl;
    if(isSoundOn)
    {
        sound2.play();
    }
}



