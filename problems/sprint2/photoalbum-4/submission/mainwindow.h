#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMenu>
#include <QPixmap>
#include <prac/QFileDialog>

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

private:
    void resizeEvent(QResizeEvent* event) override;
    void contextMenuEvent(QContextMenuEvent* event) override;

    void ShowImage(int start_index, int step);
    void FitImage();

private:
    Ui::MainWindow *ui;
    QMenu* menu_;
    QString folder_;
    QString current_file_;
    QPixmap active_pixmap_;
    int current_index_ = 0;
};
#endif // MAINWINDOW_H
