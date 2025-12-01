#include "music_player.h"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QSlider>
#include <QPixmap>
#include <QIcon>
#include <QSizePolicy>
#include <QMediaPlayer>
#include <QAudioOutput>

Music_Player::Music_Player(QWidget *parent)
    : QWidget{parent}
{
    setFixedSize(500, 180);

    outerLayout = new QHBoxLayout(this);
    outerLayout->setContentsMargins(0, 0, 0, 0);
    outerLayout->setSpacing(0);

    leftPanel = new QWidget();
    leftPanel->setFixedWidth(150);
    leftPanel->setStyleSheet("background-color: black;"
                             "border-top-left-radius: 15px;"
                             "border-bottom-left-radius: 15px;");

    leftLayout = new QVBoxLayout(leftPanel);
    leftLayout->setAlignment(Qt::AlignCenter);
    albumArt = new QLabel();
    albumArt->setPixmap(QPixmap(":/assets/images/album.jpeg").scaled(100, 100, Qt::KeepAspectRatio, Qt::SmoothTransformation));

    leftLayout->addWidget(albumArt);

    outerLayout->addWidget(leftPanel);

    rightPanel = new QWidget();
    rightPanel->setStyleSheet("background-color: white;"
                              "border-top-right-radius: 15px;"
                              "border-bottom-right-radius: 15px;");
    rightLayout = new QVBoxLayout(rightPanel);
    rightLayout->setContentsMargins(20, 20, 20, 20);
    rightLayout->setSpacing(10);

    titleLayout = new QHBoxLayout();
    titleLabel = new QLabel("Disorder");
    titleLabel->setStyleSheet("color: black;"
                              "font-size: 16px;"
                              "font-weight: bold");
    spotifyIcon = new QLabel();
    spotifyIcon->setPixmap(QPixmap(":/assets/icons/spotify.svg").scaled(20, 20));

    titleLayout->addWidget(titleLabel);
    titleLayout->addStretch();
    titleLayout->addWidget(spotifyIcon);

    rightLayout->addLayout(titleLayout);

    artistLabel = new QLabel("Joy Division");
    artistLabel->setStyleSheet("color: gray;");
    rightLayout->addWidget(artistLabel);

    sliderLayout = new QHBoxLayout();
    slider = new QSlider(Qt::Horizontal);

    slider->setFixedHeight(12);
    slider->setStyleSheet(
        "QSlider::groove:horizontal { "
        "    height: 3px; "
        "    background: #ddd; "
        "    border-radius: 1px; "
        "} "
        "QSlider::handle:horizontal { "
        "    background: #1db954; "
        "    width: 10px; "
        "    height: 10px; "
        "    margin: -4px 0; "
        "    border-radius: 5px; "
        "} "
        );

    timeLabel = new QLabel("00:00");
    timeLabel->setStyleSheet("color: black;");

    sliderLayout->addWidget(slider);
    sliderLayout->addWidget(timeLabel);

    rightLayout->addLayout(sliderLayout);

    controls = new QHBoxLayout();

    repeatBtn = new QPushButton();
    prevBtn = new QPushButton();
    playBtn = new QPushButton();
    nextBtn = new QPushButton();
    favBtn = new QPushButton();

    auto configure = [&](QPushButton *b, const QString &icon) {
        b->setIcon(QIcon(icon));
        b->setFlat(true);
        b->setIconSize(QSize(16, 16));
    };

    configure(repeatBtn, ":/assets/icons/arrow-repeat.svg");
    configure(prevBtn,   ":/assets/icons/skip-backward-fill.svg");
    configure(playBtn,   ":/assets/icons/play-fill.svg");
    configure(nextBtn,   ":/assets/icons/skip-forward-fill.svg");
    configure(favBtn,    ":/assets/icons/heart.svg");

    controls->addWidget(repeatBtn);
    controls->addStretch();
    controls->addWidget(prevBtn);
    controls->addWidget(playBtn);
    controls->addWidget(nextBtn);
    controls->addStretch();
    controls->addWidget(favBtn);

    rightLayout->addLayout(controls);

    outerLayout->addWidget(rightPanel);

    player = new QMediaPlayer(this);
    audio = new QAudioOutput(this);

    player->setAudioOutput(audio);
    audio->setVolume(0.8f);  // 80%
    player->setAudioOutput(audio);
    player->setSource(QUrl::fromLocalFile("C:/Users/mgven/Downloads/Pachchai-Nirame.mp3"));
    connect(playBtn, &QPushButton::clicked, this, [=]() {
        if (player->playbackState() == QMediaPlayer::PlayingState) {
            player->pause();
            playBtn->setIcon(QIcon(":/assets/icons/play-fill.svg"));
        } else {
            player->play();
            playBtn->setIcon(QIcon(":/assets/icons/pause.svg"));
        }
    });

    connect(player, &QMediaPlayer::durationChanged, this, [&](qint64 duration){
        slider->setRange(0, duration);
    });

    connect(player, &QMediaPlayer::positionChanged, this, [&](qint64 position){
        slider->setValue(position);
        int seconds = position / 1000;
        int m = seconds / 60;
        int s = seconds % 60;
        timeLabel->setText(QString("%1:%2")
                           .arg(m, 2, 10, QChar('0'))
                           .arg(s, 2, 10, QChar('0')));
    });

    connect(slider, &QSlider::sliderMoved, this, [&](int value){
        player->setPosition(value);
    });

    connect(repeatBtn, &QPushButton::clicked, this, [=](){
        player->setPosition(0);
    });
}
