#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "translatesql.h"
#include <QTextEdit>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    translateSQL translater;
public slots:
    void reversLanguage(bool);
    void startTranclate(bool);
    void changeCbTo(int);
    void changeCbFrom(int);



private:
    Ui::MainWindow *ui;

    QStringList getTextFromTextEdit(const QTextEdit *te);
};
#endif // MAINWINDOW_H
