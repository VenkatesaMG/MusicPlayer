#ifndef MUSIC_PLAYER_H
#define MUSIC_PLAYER_H

#include <QWidget>
#include <QMediaPlayer>
#include <QAudioOutput>
#include "imagewidget.h"

class QLabel;
class QPushButton;
class QSlider;
class QHBoxLayout;
class QVBoxLayout;

class Music_Player : public QWidget
{
    Q_OBJECT

public:
    explicit Music_Player(QWidget *parent = nullptr);
    ~Music_Player() override = default;

private:
    QVBoxLayout *outerLayout;
    QHBoxLayout *coverLayout;
    QHBoxLayout *topLayout;

    QVBoxLayout *volumeLayout;
    QSlider *volumeSlider;
    ImageWidget *img;

    QVBoxLayout *infoLayout;

    QLabel *titleLabel;
    QLabel *artistLabel;
    QSlider *slider;
    QLabel  *timeLabel;

    QHBoxLayout *controls;
    QPushButton *repeatBtn;
    QPushButton *prevBtn;
    QPushButton *playBtn;
    QPushButton *nextBtn;
    QPushButton *menuBtn;
    QPushButton *favBtn;

    QMediaPlayer *player;
    QAudioOutput *audio;
};

#endif // MUSIC_PLAYER_H
