#ifndef MUSIC_PLAYER_H
#define MUSIC_PLAYER_H

#include <QWidget>
#include <QMediaPlayer>
#include <QAudioOutput>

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
    QWidget *leftPanel;
    QLabel  *albumArt;

    QWidget *rightPanel;
    QVBoxLayout *rightLayout;
    QVBoxLayout *leftLayout;

    QHBoxLayout *titleLayout;
    QLabel *titleLabel;
    QLabel *spotifyIcon;

    QLabel *artistLabel;

    QHBoxLayout *sliderLayout;
    QSlider *slider;
    QLabel  *timeLabel;

    QHBoxLayout *controls;
    QPushButton *repeatBtn;
    QPushButton *prevBtn;
    QPushButton *playBtn;
    QPushButton *nextBtn;
    QPushButton *favBtn;

    QHBoxLayout *outerLayout;

    QMediaPlayer *player;
    QAudioOutput *audio;
};

#endif // MUSIC_PLAYER_H
