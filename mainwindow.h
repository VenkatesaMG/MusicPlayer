#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QWidget>
#include "music_player.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QWidget
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;
    Music_Player *player;
};
#endif // MAINWINDOW_H
