#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "Graph_transformation/GraphMI.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

extern GMatrixI gm;  // Объявляем глобальную переменную

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void PrintG_r();
    void PrintV();
    void PrintMatrixI();

private slots:
    void on_btnGenerate_clicked();

    void on_btnCountVertex_clicked();

    void on_btnAddArc_clicked();

    void on_btnDelete_clicked();

    void on_btnMultiG_toggled(bool checked);

private:
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
