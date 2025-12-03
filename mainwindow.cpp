#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "music_player.h"
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    this->setStyleSheet("background-color:#e0decf;");

    player = new Music_Player(this);
    setFixedSize(player->size());

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(player);
    layout->setContentsMargins(0, 0, 0, 0);
    setLayout(layout);
}

MainWindow::~MainWindow()
{
    delete ui;
}
