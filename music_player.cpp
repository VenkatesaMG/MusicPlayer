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
#include <QMediaMetaData>
#include <QDebug>
#include <QGraphicsDropShadowEffect>

Music_Player::Music_Player(QWidget *parent)
    : QWidget{parent}
{
    setFixedSize(550, 550);

    // Outer vertical layout
    outerLayout = new QVBoxLayout(this);
    outerLayout->setContentsMargins(10, 10, 10, 10);
    outerLayout->setSpacing(15);

    topLayout = new QHBoxLayout();
    menuBtn = new QPushButton();
    menuBtn->setIconSize(QSize(16, 16));
    topLayout->addWidget(menuBtn);
    topLayout->setAlignment(Qt::AlignLeft);
    outerLayout->addLayout(topLayout);
    coverLayout = new QHBoxLayout();

    // Album Cover
    img = new ImageWidget;
    img->setImage(":/assets/images/album.jpeg");
    img->setFixedSize(350, 350); coverLayout->addWidget(img);
    outerLayout->addLayout(coverLayout);

    // Music Info
    infoLayout = new QVBoxLayout();
    timeLabel = new QLabel("00:00");
    timeLabel->setStyleSheet("color: gray;"
                             "font-weight:500;"
                             "font-size:12px;");

    timeLabel->setAlignment(Qt::AlignCenter);

    titleLabel = new QLabel("Song Title");
    titleLabel->setStyleSheet("color:black;"
                              "font-weight:700;"
                              "font-size:16px;"
                              "font-family:Lato;");
    titleLabel->setAlignment(Qt::AlignCenter);

    slider = new QSlider(Qt::Horizontal);
    slider->setFixedWidth(350);
    slider->setFixedHeight(24);
    slider->setStyleSheet(R"(
    QSlider::groove:horizontal {
        height: 2px;
        background: #ccc;
        border-radius: 1px;
    }
    QSlider::handle:horizontal {
        width: 10px;
        height: 10px;
        margin: -4px 0;
        border-radius: 5px;
        background: #444;
        border: 1px solid #222;
    }
    QSlider::sub-page:horizontal {
        background: #888;
        height: 2px;
        border-radius: 1px;
    }
    QSlider::add-page:horizontal {
        background: #ccc;
        height: 2px;
        border-radius: 1px;
    }
)");

    infoLayout->addWidget(timeLabel);
    infoLayout->addWidget(titleLabel);
    infoLayout->addWidget(slider);
    infoLayout->setSpacing(3);

    QWidget *infoWidget = new QWidget();
    infoWidget->setLayout(infoLayout);
    outerLayout->addStretch();
    outerLayout->addWidget(infoWidget, 0, Qt::AlignHCenter);
    outerLayout->addStretch();

    // Controls
    repeatBtn = new QPushButton();
    prevBtn = new QPushButton();
    playBtn = new QPushButton();
    nextBtn = new QPushButton();
    favBtn = new QPushButton();

    playBtn->setIconSize(QSize(24, 24));
    playBtn->setFixedSize(48, 48);
    playBtn->setStyleSheet(
        "border: 1px solid black;"
        "border-radius: 24px;"
        );

    prevBtn->setIconSize(QSize(16, 16));
    prevBtn->setFixedSize(32, 32);
    prevBtn->setStyleSheet(
        "border: 1px solid black;"
        "border-radius: 16px;");

    nextBtn->setIconSize(QSize(16, 16));
    nextBtn->setFixedSize(32, 32);
    nextBtn->setStyleSheet(
        "border: 1px solid black;"
        "border-radius: 16px;");

    repeatBtn->setIconSize(QSize(16, 16));
    favBtn->setIconSize(QSize(16, 16));

    QGraphicsDropShadowEffect *shadowPlay = new QGraphicsDropShadowEffect(this);
    shadowPlay->setBlurRadius(1);
    shadowPlay->setColor(Qt::black);
    shadowPlay->setOffset(0,1);

    QGraphicsDropShadowEffect *shadowPrev = new QGraphicsDropShadowEffect(this);
    shadowPrev->setBlurRadius(1);
    shadowPrev->setColor(Qt::black);
    shadowPrev->setOffset(0,1);

    QGraphicsDropShadowEffect *shadowNext = new QGraphicsDropShadowEffect(this);
    shadowNext->setBlurRadius(1);
    shadowNext->setColor(Qt::black);
    shadowNext->setOffset(0,1);

    playBtn->setGraphicsEffect(shadowPlay);
    prevBtn->setGraphicsEffect(shadowPrev);
    nextBtn->setGraphicsEffect(shadowNext);

    controls = new QHBoxLayout();

    auto configure = [&](QPushButton *b, const QString &icon) {
        b->setIcon(QIcon(icon));
        b->setFlat(true);
        b->setCursor(Qt::PointingHandCursor);
    };

    configure(repeatBtn, ":/assets/icons/repeat-solid-full.svg");
    configure(prevBtn,   ":/assets/icons/angle-left-solid-full.svg");
    configure(playBtn,   ":/assets/icons/play-solid-full.svg");
    configure(nextBtn,   ":/assets/icons/angle-right-solid-full.svg");
    configure(favBtn,    ":/assets/icons/heart-regular-full.svg");
    configure(menuBtn,   ":/assets/icons/list-solid-full.svg");

    controls->addWidget(repeatBtn);
    controls->addWidget(prevBtn);
    controls->addWidget(playBtn);
    controls->addWidget(nextBtn);
    controls->addWidget(favBtn);

    outerLayout->addLayout(controls);

    player = new QMediaPlayer(this);
    audio = new QAudioOutput(this);

    player->setAudioOutput(audio);
    audio->setVolume(0.8f);
    player->setSource(QUrl::fromLocalFile("C:/Users/mgven/Downloads/Pachchai-Nirame.mp3"));

    connect(playBtn, &QPushButton::clicked, this, [=]() {
        if (player->playbackState() == QMediaPlayer::PlayingState) {
            player->pause();
            playBtn->setIcon(QIcon(":/assets/icons/play-solid-full.svg"));
        } else {
            player->play();
            playBtn->setIcon(QIcon(":/assets/icons/pause-solid-full.svg"));
        }
    });

    connect(player, &QMediaPlayer::metaDataChanged, this, [=](){
        QMediaMetaData  meta = player->metaData();
        QString title = meta.stringValue(QMediaMetaData::Title);
        if(title.contains("-")){
            QStringList parts = title.split("-");
            title = parts[0].trimmed();
        }
        titleLabel->setText(title);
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
