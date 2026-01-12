#include "took.h"
#include "ui_took.h"
#include <QLabel>
#include <QCoreApplication>
#include <QDir>
#include <QDebug>
#include <QFile>

Took::Took(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Took)
    , player(new QMediaPlayer(this))
    , audioOutput(new QAudioOutput(this))
{
    QLabel *pint = new QLabel(this);
    QPixmap Dad("Untitled.png");
    pint->setPixmap(Dad);
    pint->show();

    // Set flag to keep window always on top
    this->setWindowFlag(Qt::WindowStaysOnTopHint);

    // Set audio output for media player
    player->setAudioOutput(audioOutput);

    // Define path to audio file
    QString appDir = QCoreApplication::applicationDirPath();
    QString audioFilePath = QDir(appDir).filePath("Stook.mp3");

    if (QFile::exists(audioFilePath)) {
        player->setSource(QUrl::fromLocalFile(audioFilePath));
        audioOutput->setVolume(0.5);

        // Connect signal for error debugging
        connect(player, &QMediaPlayer::errorOccurred, this, [](QMediaPlayer::Error error, const QString &errorString) {
            qDebug() << "Media Player Error:" << error << errorString;
        });

        // Check playback state
        connect(player, &QMediaPlayer::playbackStateChanged, this, [](QMediaPlayer::PlaybackState state) {
            qDebug() << "Playback State Changed:" << state;
        });

        player->play();
        qDebug() << "Attempting to play audio...";
    } else {
        qDebug() << "Audio file not found at:" << audioFilePath;
    }

    ui->setupUi(this);
}

Took::~Took()
{
    delete ui;
}

