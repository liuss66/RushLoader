#ifndef SETUP_H
#define SETUP_H

#include <QWidget>
#include "customtabstyle.h"
#include <QSettings>
#include <QLineEdit>
#include <QDebug>
#include <QKeyEvent>
#include <QFileInfo>
#include <QFileIconProvider>
#include <QMouseEvent>
#include "setpath.h"
#include  <QImage>
#include <QDesktopServices>
#include <QUrl>

namespace Ui {
class Setup;
}

class Setup : public QWidget
{
    Q_OBJECT

public:
    explicit Setup(QWidget *parent = nullptr);
    ~Setup();
    void configWrite(void);
    void configRead(void);
    void SetProcessAutoRunSelf(bool isRun);

    QString nameMenu[6] = {"分区一","分区二", "分区三", "分区四", "分区五", "分区六"};
    QString nameSub1[6] = {"应用一", "应用二", "应用三", "应用四", "应用五", "应用六"};
    QString nameSub2[6] = {"应用一", "应用二", "应用三", "应用四", "应用五", "应用六"};
    QString nameSub3[6] = {"应用一", "应用二", "应用三", "应用四", "应用五", "应用六"};
    QString nameSub4[6] = {"应用一", "应用二", "应用三", "应用四", "应用五", "应用六"};
    QString nameSub5[6] = {"应用一", "应用二", "应用三", "应用四", "应用五", "应用六"};
    QString nameSub6[6] = {"应用一", "应用二", "应用三", "应用四", "应用五", "应用六"};
    QString pathSub1[6] = {};
    QString pathSub2[6] = {};
    QString pathSub3[6] = {};
    QString pathSub4[6] = {};
    QString pathSub5[6] = {};
    QString pathSub6[6] = {};
    QString pathicon = "://Image/icon.ico";
    QString hotKey = "Alt+F1";
    QString pathlogo = "./img/04.png";
    bool isRunself;
    bool isSoundOn;
    int iconSize;
    QPixmap logo;
    int logo_which;



protected:
    void keyPressEvent(QKeyEvent *event);
    bool eventFilter(QObject *watched, QEvent *event);
    void closeEvent(QCloseEvent *event);

signals:
    void mySignal();

private slots:
    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

    void on_bt_logo_clicked();

    void on_bt_update_clicked();

    void on_iconSize_editingFinished();

private:
    Ui::Setup *ui;

    QSettings config;
    QString menuNameConfig[6]     = {"menu/nameMenu1", "menu/nameMenu2", "menu/nameMenu3", "menu/nameMenu4", "menu/nameMenu5", "menu/nameMenu6"};
    QString sub1NameConfig[6] = {"sub1/name1", "sub1/name2", "sub1/name3", "sub1/name4", "sub1/name5", "sub1/name6"};
    QString sub1PathConfig[6] = {"sub1/path1", "sub1/path2", "sub1/path3", "sub1/path4", "sub1/path5", "sub1/path6"};
    QString sub2NameConfig[6] = {"sub2/name1", "sub2/name2", "sub2/name3", "sub2/name4", "sub2/name5", "sub2/name6"};
    QString sub2PathConfig[6] = {"sub2/path1", "sub2/path2", "sub2/path3", "sub2/path4", "sub2/path5", "sub2/path6"};
    QString sub3NameConfig[6] = {"sub3/name1", "sub3/name2", "sub3/name3", "sub3/name4", "sub3/name5", "sub3/name6"};
    QString sub3PathConfig[6] = {"sub3/path1", "sub3/path2", "sub3/path3", "sub3/path4", "sub3/path5", "sub3/path6"};
    QString sub4NameConfig[6] = {"sub4/name1", "sub4/name2", "sub4/name3", "sub4/name4", "sub4/name5", "sub4/name6"};
    QString sub4PathConfig[6] = {"sub4/path1", "sub4/path2", "sub4/path3", "sub4/path4", "sub4/path5", "sub4/path6"};
    QString sub5NameConfig[6] = {"sub5/name1", "sub5/name2", "sub5/name3", "sub5/name4", "sub5/name5", "sub5/name6"};
    QString sub5PathConfig[6] = {"sub5/path1", "sub5/path2", "sub5/path3", "sub5/path4", "sub5/path5", "sub5/path6"};
    QString sub6NameConfig[6] = {"sub6/name1", "sub6/name2", "sub6/name3", "sub6/name4", "sub6/name5", "sub6/name6"};
    QString sub6PathConfig[6] = {"sub6/path1", "sub6/path2", "sub6/path3", "sub6/path4", "sub6/path5", "sub6/path6"};
    QLineEdit *le_m[6];
    Setpath *wt1[6];
    Setpath *wt2[6];
    Setpath *wt3[6];
    Setpath *wt4[6];
    Setpath *wt5[6];
    Setpath *wt6[6];
    QPixmap logo4;

};

#endif // SETUP_H
