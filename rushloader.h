#ifndef RUSHLOADER_H
#define RUSHLOADER_H

#include <QWidget>
#include <QPainter>
#include <QMouseEvent>
#include <QSystemTrayIcon>
#include <QDebug>
#include <QBitmap>
#include <QPixmap>
#include <QMenu>
#include <QKeyEvent>
#include <QFocusEvent>
#include <QTextCodec>
#include <QPushButton>
#include <QProcess>
#include <QLabel>
#include <QSettings>
#include <QMessageBox>
#include <QDesktopServices>
#include <QSound>
#include <QFileInfo>
#include <QFileIconProvider>

#include "qxtglobalshortcut.h"
#include "setup.h"


QT_BEGIN_NAMESPACE
namespace Ui { class RushLoader; }
QT_END_NAMESPACE

class RushLoader : public QWidget
{
    Q_OBJECT

public:
    RushLoader(QWidget *parent = nullptr);
    ~RushLoader();
    void initUi(void);

protected:
    void keyPressEvent(QKeyEvent *event);
    void paintEvent(QPaintEvent *event);
    void closeEvent(QCloseEvent *event);
    bool eventFilter(QObject *watched, QEvent *event);
    void setup(void);
    void initMenu(void);
    void initConfig(void);
    void setIcon(int f);
    bool registerShortcut(void);
    bool openConfiguredPath(const QString &path);
    void sound1play(bool isSoundOn);
    void sound2play(bool isSoundOn);
private slots:

    void on_bt_1_clicked();

    void on_bt_2_clicked();

    void on_bt_3_clicked();

    void on_bt_4_clicked();

    void on_bt_5_clicked();

    void on_bt_6_clicked();

private:
    Ui::RushLoader *ui;

    Setup w;

    QSystemTrayIcon *m_systemTray;
    QMenu *m_menu;
    QAction *m_setup;
    QAction *m_close;
    QxtGlobalShortcut *shortcut = new QxtGlobalShortcut(this);


    QProcess pro;
    QPoint m_p;
    int m_x,m_y;
    char flag = 0;
    QSettings config;
    QPushButton *bt[6];
    QLabel *lb[6];
    QLabel *icon[6];
    QString nameMenu[6] = {" "," ", " ", " ", " ", " "};
    QString nameSub1[6] = {" ", " ", " ", " ", " ", " "};
    QString nameSub2[6] = {" ", " ", " ", " ", " ", " "};
    QString nameSub3[6] = {" ", " ", " ", " ", " ", " "};
    QString nameSub4[6] = {" ", " ", " ", " ", " ", " "};
    QString nameSub5[6] = {" ", " ", " ", " ", " ", " "};
    QString nameSub6[6] = {" ", " ", " ", " ", " ", " "};
    QString pathSub1[6] = {};
    QString pathSub2[6] = {};
    QString pathSub3[6] = {};
    QString pathSub4[6] = {};
    QString pathSub5[6] = {};
    QString pathSub6[6] = {};
    QString pathbt_n = "://Image/bt_n.png";
    QString pathbt_p ="://Image/bt_p.png";
    QString pathm_1 = "://Image/m_1.png";
    QString pathm_2 = "://Image/m_2.png";
    QString pathm_3 = "://Image/m_3.png";
    QString pathm_4 = "://Image/m_4.png";
    QString pathm_5 = "://Image/m_5.png";
    QString pathm_6 = "://Image/m_6.png";
    QString pathicon = "://Image/icon.ico";
    QString pathbg = "://Image/bg.png";
    QPixmap logo;

};
#endif // RUSHLOADER_H
