#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "../../ver-test.hpp"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    std::vector<std::string> lst;

    crosslib_Version::test(lst);

    ui->mLog->clear();

    for(std::vector<std::string>::iterator it = lst.begin(); it != lst.end(); it++) {
        ui->mLog->append(it->c_str());
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}

