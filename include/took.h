#ifndef TOOK_H
#define TOOK_H

#include <QWidget>
#include <QMediaPlayer>
#include <QAudioOutput>

namespace Ui {
class Took;
}

class Took : public QWidget
{
    Q_OBJECT

public:
    explicit Took(QWidget *parent = nullptr);
    ~Took();

private:
    Ui::Took *ui;
    QMediaPlayer *player;       // Member for QMediaPlayer
    QAudioOutput *audioOutput;
};

#endif // TOOK_H
