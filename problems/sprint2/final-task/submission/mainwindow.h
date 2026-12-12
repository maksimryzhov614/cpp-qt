#pragma once

#include "calculator.h"

#include <QMainWindow>
#include <QString>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

enum class Operation {
    NO_OPERATION,
    ADDITION,
    SUBTRACTION,
    MULTIPLICATION,
    DIVISION,
    POWER,
};

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void on_btn_point_clicked();
    void on_btn_sign_clicked();
    void on_btn_backspace_clicked();

    void on_btn_add_clicked();
    void on_btn_sub_clicked();
    void on_btn_mul_clicked();
    void on_btn_div_clicked();
    void on_btn_pow_clicked();
    void on_btn_equals_clicked();
    void on_btn_clear_clicked();

    void on_btn_ms_clicked();
    void on_btn_mc_clicked();
    void on_btn_mr_clicked();

private:
    void SetText(const QString& text);
    void AddText(const QString& suffix);
    void SetOperation(Operation op);

private:
    Ui::MainWindow* ui;
    Calculator calculator_;

    // Число, которое пользователь вводит кнопками, хранится как строка.
    QString input_number_;
    // Число, с которым выполняются вычисления. Приоритетнее input_number_.
    Number active_number_ = 0;
    Operation current_operation_ = Operation::NO_OPERATION;

    // Память реализована в окне, а не через методы калькулятора.
    Number memory_value_ = 0;
    bool has_memory_ = false;
};
