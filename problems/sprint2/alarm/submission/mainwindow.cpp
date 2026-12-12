#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <prac/QFileDialog>
#include <QFileInfo>

QString TimeToString(QTime time) {
    return QString("%1:%2:%3").arg(time.hour(), 2, 10, QChar('0')).arg(time.minute(), 2, 10, QChar('0')).arg(time.second(), 2, 10, QChar('0'));
}

QString TimeToString(std::chrono::milliseconds ms) {
    return TimeToString(QTime::fromMSecsSinceStartOfDay(ms.count() + 500));
}


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    player_.setAudioOutput(&audio_output_);

    timer_.setSingleShot(true);
    connect(&timer_, &prac::QTimer::timeout, this, &MainWindow::OnTimer);
    OnTimer();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::OnTimer()
{
    const QTime now = prac::QTime::currentTime();
    ui->lbl_now->setText(TimeToString(now));
    ProcessAlarm();

    // Следующее срабатывание — в начале следующей секунды.
    timer_.start(1000 - now.msec());
}

void MainWindow::ProcessAlarm()
{
    if (alarm_moment_ == QDateTime{}) {
        ui->lbl_timeout->setText("Установите будильник");
        return;
    }

    const QDateTime now = prac::QDateTime::currentDateTime();

    if (alarm_moment_ <= now) {
        ui->lbl_timeout->setText("Пора вставать");
        if (player_.playbackState() != QMediaPlayer::PlaybackState::PlayingState) {
            player_.play();
        }
        return;
    }

    const auto time_to_alarm = alarm_moment_ - now;
    ui->lbl_timeout->setText(TimeToString(time_to_alarm));
}

void MainWindow::on_pb_start_stop_clicked()
{
    if (alarm_moment_ == QDateTime{}) {
        const QDateTime now = prac::QDateTime::currentDateTime();
        const QTime alarm_time(ui->sb_hour->value(), ui->sb_min->value(), ui->sb_sec->value());

        alarm_moment_ = QDateTime(now.date(), alarm_time);
        if (alarm_moment_ < now) {
            alarm_moment_ = alarm_moment_.addDays(1);
        }
        ui->pb_start_stop->setText("Стоп");
    } else {
        alarm_moment_ = QDateTime{};
        player_.stop();
        ui->pb_start_stop->setText("Старт");
    }

    ProcessAlarm();
}

void MainWindow::on_action_load_file_triggered()
{
    const QString file_name = prac::QFileDialog::getOpenFileName(this,
                                                                 QString::fromUtf8("Открыть файл"),
                                                                 QDir::currentPath(),
                                                                 "*.wav;*.mp3");

    // Пустая строка означает, что пользователь отменил выбор.
    if (file_name.isEmpty()) {
        return;
    }

    player_.setSource(QUrl::fromLocalFile(file_name));
    ui->lbl_melody->setText(QFileInfo(file_name).fileName());
}
