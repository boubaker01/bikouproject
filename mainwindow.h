#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "ClientTab.h"
#include "LivreurTab.h"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;
    QTabWidget *tabWidget;

    // Store pointers so we can connect signals
    ClientTab *clientTab;
    LivreurTab *livreurTab;
};

#endif // MAINWINDOW_H
