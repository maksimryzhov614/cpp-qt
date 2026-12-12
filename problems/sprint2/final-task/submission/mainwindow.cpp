#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <array>

namespace {

QString RemoveTrailingZeroes(const QString& text) {
    for (qsizetype i = 0; i < text.size(); ++i) {
        if (text[i] != '0') {
            return text.mid(i);
        }
    }
    return "";
}

QString NormalizeNumber(const QString& text) {
    if (text.isEmpty()) {
        return "0";
    }
    if (text.startsWith('.')) {
        // Рекурсивный вызов.
        return NormalizeNumber("0" + text);
    }
    if (text.startsWith('-')) {
        // Рекурсивный вызов.
        const QString rest = NormalizeNumber(text.mid(1));
        // "-", "-0" и "-000" показываем как "0": отрицательного нуля не бывает.
        if (rest == "0") {
            return "0";
        }
        return "-" + rest;
    }
    if (text.startsWith('0') && !text.startsWith("0.")) {
        return NormalizeNumber(RemoveTrailingZeroes(text));
    }
    return text;
}

QString OpToString(Operation op) {
    switch (op) {
    case Operation::NO_OPERATION: return "";
    case Operation::ADDITION: return "+";
    case Operation::DIVISION: return "÷";
    case Operation::MULTIPLICATION: return "×";
    case Operation::SUBTRACTION: return "−";
    case Operation::POWER: return "^";
    }
    return "";
}

}  // namespace

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);
    ui->l_memory->setText("");
    ui->l_formula->setText("");

    const std::array<QPushButton*, 10> digit_buttons{
        ui->btn_digit_0, ui->btn_digit_1, ui->btn_digit_2, ui->btn_digit_3, ui->btn_digit_4,
        ui->btn_digit_5, ui->btn_digit_6, ui->btn_digit_7, ui->btn_digit_8, ui->btn_digit_9};
    for (int digit = 0; digit < 10; ++digit) {
        connect(digit_buttons[digit], &QPushButton::clicked, this,
                [this, digit] { AddText(QString::number(digit)); });
    }

    SetText("0");
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::SetText(const QString& text) {
    input_number_ = NormalizeNumber(text);
    active_number_ = input_number_.toDouble();
    ui->l_result->setText(input_number_);
}

void MainWindow::AddText(const QString& suffix) {
    // Начался ввод нового числа без выбранной операции: старая формула уже не нужна.
    if (current_operation_ == Operation::NO_OPERATION) {
        ui->l_formula->setText("");
    }
    SetText(input_number_ + suffix);
}

void MainWindow::on_btn_point_clicked() {
    if (input_number_.contains('.')) {
        return;
    }
    AddText(".");
}

void MainWindow::on_btn_sign_clicked() {
    // Строка ввода пуста после «=», MR или выбора операции: менять знак нечему.
    if (input_number_.isEmpty()) {
        return;
    }
    if (input_number_.startsWith("-")) {
        SetText(input_number_.mid(1));
    } else {
        SetText("-" + input_number_);
    }
}

void MainWindow::on_btn_backspace_clicked() {
    if (input_number_.isEmpty()) {
        return;
    }
    input_number_.chop(1);
    SetText(input_number_);
}

void MainWindow::SetOperation(Operation op) {
    if (current_operation_ == Operation::NO_OPERATION) {
        calculator_.Set(active_number_);
        // Пустая строка без SetText: следующая кнопка ввода начнёт новое число.
        // Если операция уже выбрана, набранное число остаётся, меняется только знак операции.
        input_number_ = "";
    }
    current_operation_ = op;
    ui->l_formula->setText(QString("%1 %2").arg(calculator_.GetNumber()).arg(OpToString(op)));
}

void MainWindow::on_btn_add_clicked() {
    SetOperation(Operation::ADDITION);
}

void MainWindow::on_btn_sub_clicked() {
    SetOperation(Operation::SUBTRACTION);
}

void MainWindow::on_btn_mul_clicked() {
    SetOperation(Operation::MULTIPLICATION);
}

void MainWindow::on_btn_div_clicked() {
    SetOperation(Operation::DIVISION);
}

void MainWindow::on_btn_pow_clicked() {
    SetOperation(Operation::POWER);
}

void MainWindow::on_btn_equals_clicked() {
    if (current_operation_ == Operation::NO_OPERATION) {
        return;
    }

    ui->l_formula->setText(QString("%1 %2 %3 =")
                               .arg(calculator_.GetNumber())
                               .arg(OpToString(current_operation_))
                               .arg(active_number_));

    switch (current_operation_) {
    case Operation::ADDITION: calculator_.Add(active_number_); break;
    case Operation::SUBTRACTION: calculator_.Sub(active_number_); break;
    case Operation::MULTIPLICATION: calculator_.Mul(active_number_); break;
    case Operation::DIVISION: calculator_.Div(active_number_); break;
    case Operation::POWER: calculator_.Pow(active_number_); break;
    case Operation::NO_OPERATION: break;
    }

    active_number_ = calculator_.GetNumber();
    ui->l_result->setText(QString::number(active_number_));
    input_number_ = "";
    current_operation_ = Operation::NO_OPERATION;
}

void MainWindow::on_btn_clear_clicked() {
    current_operation_ = Operation::NO_OPERATION;
    ui->l_formula->setText("");
    SetText("");
}

void MainWindow::on_btn_ms_clicked() {
    memory_value_ = active_number_;
    has_memory_ = true;
    ui->l_memory->setText("M");
}

void MainWindow::on_btn_mc_clicked() {
    has_memory_ = false;
    ui->l_memory->setText("");
}

void MainWindow::on_btn_mr_clicked() {
    if (!has_memory_) {
        return;
    }
    // Число из памяти станет первым числом новой формулы.
    if (current_operation_ == Operation::NO_OPERATION) {
        ui->l_formula->setText("");
    }
    active_number_ = memory_value_;
    ui->l_result->setText(QString::number(active_number_));
    input_number_ = "";
}
