#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMenu>
#include <QPixmap>
#include <prac/QFileDialog>
#include <prac/QTimer>
#include <QActionGroup>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void SetFolder(const QString& path);
    QString GetCurrentFile() const;

private slots:
    void on_btn_left_clicked();
    void on_btn_right_clicked();
    void on_action_up_windows_toggled(bool checked);
    void on_action_use_resources_triggered();
    void on_action_choose_dir_triggered();
    void on_action_0sec_triggered();
    void on_action_1sec_triggered();
    void on_action_5sec_triggered();
    void on_action_10sec_triggered();
    void on_timer_timeout();

private:
    void resizeEvent(QResizeEvent* event) override;
    void contextMenuEvent(QContextMenuEvent* event) override;

    void ShowImage(int start_index, int step);
    void FitImage();
    void SetPeriod(int msec);

private:
    Ui::MainWindow *ui;
    QMenu* menu_;
    QActionGroup* period_group_;
    prac::QTimer timer_{this};
    QString folder_;
    QString current_file_;
    QPixmap active_pixmap_;
    int current_index_ = 0;
};
#endif // MAINWINDOW_H
