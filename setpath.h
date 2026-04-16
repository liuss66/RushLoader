#ifndef SETPATH_H
#define SETPATH_H

#include <QWidget>
#include <QFileDialog>
#include <QMessageBox>
#include <QLineEdit>
#include <QDebug>

namespace Ui {
class Setpath;
}

class Setpath : public QWidget
{
    Q_OBJECT

public:
    explicit Setpath(QWidget *parent = nullptr);
    ~Setpath();
    QLineEdit *le_n;
    QLineEdit *le_p;
    QString path = "";
    QString name = "";

    QString getName(void);
    QString getPath(void);

protected:
    void dragEnterEvent(QDragEnterEvent* e);	//声明
    void dropEvent(QDropEvent* e);

private slots:

    void on_le_n_editingFinished();

    void on_toolButton_clicked();

    void on_le_p_editingFinished();

private:
    Ui::Setpath *ui;
};

#endif // SETPATH_H
