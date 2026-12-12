#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QContextMenuEvent>
#include <QDir>

static const QString kResourceFolder = ":/cats/images/";
static const int kButtonWidth = 80;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    menu_ = new QMenu(this);
    menu_->setObjectName("menu");
    menu_->addAction(ui->action_up_windows);
    menu_->addAction(ui->action_use_resources);
    menu_->addAction(ui->action_choose_dir);

    // Галочка стоит только у одного пункта периода переключения.
    period_group_ = new QActionGroup(this);
    QMenu* period_menu = menu_->addMenu("Период переключения");
    for (QAction* action : {ui->action_0sec, ui->action_1sec, ui->action_5sec, ui->action_10sec}) {
        period_group_->addAction(action);
        period_menu->addAction(action);
    }

    menu_->addAction(ui->action_close);

    connect(&timer_, &prac::QTimer::timeout, this, &MainWindow::on_timer_timeout);

    on_action_up_windows_toggled(ui->action_up_windows->isChecked());
    SetFolder(kResourceFolder);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::SetFolder(const QString& path)
{
    folder_ = path;
    ShowImage(0, 1);
}

QString MainWindow::GetCurrentFile() const
{
    return current_file_;
}

// Ищет по кругу первое изображение, начиная с start_index, в направлении step.
void MainWindow::ShowImage(int start_index, int step)
{
    const QDir dir(folder_);
    // Список читаем каждый раз заново: файлы в папке могли измениться.
    const QStringList files = dir.entryList(QDir::Files);
    const int count = files.size();

    active_pixmap_ = QPixmap();
    current_file_.clear();

    for (int i = 0; i < count; ++i) {
        const int index = ((start_index + i * step) % count + count) % count;
        const QPixmap pixmap(dir.filePath(files[index]));

        if (!pixmap.isNull()) {
            active_pixmap_ = pixmap;
            current_file_ = files[index];
            current_index_ = index;
            break;
        }
    }

    const bool found = !active_pixmap_.isNull();
    ui->btn_left->setEnabled(found);
    ui->btn_right->setEnabled(found);
    FitImage();
}

void MainWindow::FitImage()
{
    if (active_pixmap_.isNull()) {
        ui->lbl_img->clear();
        return;
    }

    const QPixmap scaled = active_pixmap_.scaled(size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
    ui->lbl_img->setPixmap(scaled);
    ui->lbl_img->resize(scaled.size());
    ui->lbl_img->move((width() - scaled.width()) / 2, (height() - scaled.height()) / 2);
}

void MainWindow::resizeEvent(QResizeEvent*)
{
    ui->btn_left->setGeometry(0, 0, kButtonWidth, height());
    ui->btn_right->setGeometry(width() - kButtonWidth, 0, kButtonWidth, height());
    FitImage();
}

void MainWindow::contextMenuEvent(QContextMenuEvent* event)
{
    menu_->exec(event->globalPos());
}

void MainWindow::on_btn_left_clicked()
{
    SetPeriod(0);
    ShowImage(current_index_ - 1, -1);
}

void MainWindow::on_btn_right_clicked()
{
    SetPeriod(0);
    ShowImage(current_index_ + 1, 1);
}

void MainWindow::on_action_up_windows_toggled(bool checked)
{
    // setWindowFlags прячет окно, поэтому видимое окно показываем снова.
    const bool was_visible = isVisible();
    setWindowFlags(windowFlags().setFlag(Qt::WindowStaysOnTopHint, checked));

    if (was_visible) {
        show();
    }
}

void MainWindow::on_action_use_resources_triggered()
{
    SetFolder(kResourceFolder);
}

void MainWindow::on_action_choose_dir_triggered()
{
    const QString path = prac::QFileDialog::getExistingDirectory(this, "Выберите папку с фото");

    // Пустая строка означает, что пользователь отменил выбор.
    if (!path.isEmpty()) {
        SetFolder(path);
    }
}

// Период 0 выключает переключение по таймеру. Галочку в меню ставим в любом случае.
void MainWindow::SetPeriod(int msec)
{
    if (msec == 0) {
        timer_.stop();
        timer_.setInterval(0);
        ui->action_0sec->setChecked(true);
    } else {
        timer_.start(msec);
    }
}

void MainWindow::on_action_0sec_triggered()
{
    SetPeriod(0);
}

void MainWindow::on_action_1sec_triggered()
{
    SetPeriod(1000);
}

void MainWindow::on_action_5sec_triggered()
{
    SetPeriod(5000);
}

void MainWindow::on_action_10sec_triggered()
{
    SetPeriod(10000);
}

// Как кнопка «Вправо», но таймер не останавливаем.
void MainWindow::on_timer_timeout()
{
    ShowImage(current_index_ + 1, 1);
}
