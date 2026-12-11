#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QIntValidator>
#include "magic_horoscope.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->le_year->setValidator(new QIntValidator(0, 9999, this));
    UpdateInfo();
}

MainWindow::~MainWindow()
{
    delete ui;
}

QString MainWindow::GetCalendarText() const
{
    const QString year_text = ui->le_year->text();
    if (year_text.isEmpty()) {
        return "Введите год";
    }

    const int year = year_text.toInt();
    const QString pattern = "%1 — это год %2";

    switch (calendar_) {
    case Calendar::kTibetan:
        return pattern.arg(year_text, GetAnimalForTibetanCalendar(year));
    case Calendar::kZoroastrian:
        return pattern.arg(year_text, GetAnimalForZoroastrianCalendar(year));
    case Calendar::kEastern:
        break;
    }

    return QString("%1 — это год %2. Стихия/цвет — %3")
        .arg(year_text, GetAnimalForEasternCalendar(year), GetElementForEasternCalendar(year));
}

QString MainWindow::GetHoroscopeText() const
{
    if (!ui->cb_is_date->isChecked()) {
        return "Ввод даты отключён";
    }

    const int day = ui->sb_day->value();
    const int month = ui->cb_month->currentIndex() + 1;
    const int year = ui->le_year->text().toInt();
    const bool is_zodiac = horoscope_ == Horoscope::kZodiac;

    const QString sign = is_zodiac ? GetZodiac(day, month, year) : GetTree(day, month, year);
    if (sign.isEmpty()) {
        return "Такой даты не существует";
    }

    const QString pattern = is_zodiac
        ? "%1.%2 — ваш знак зодиака %3 по зодиакальному гороскопу"
        : "%1.%2 — ваше тотемное дерево %3 по гороскопу друидов";

    return pattern
        .arg(day, 2, 10, QChar('0'))
        .arg(month, 2, 10, QChar('0'))
        .arg(sign);
}

void MainWindow::UpdateInfo()
{
    ui->lbl_calendar->setText(GetCalendarText());
    ui->lbl_horoscope->setText(GetHoroscopeText());
}

void MainWindow::on_rb_eastern_toggled(bool checked)
{
    if (checked) {
        calendar_ = Calendar::kEastern;
        UpdateInfo();
    }
}

void MainWindow::on_rb_tibetan_toggled(bool checked)
{
    if (checked) {
        calendar_ = Calendar::kTibetan;
        UpdateInfo();
    }
}

void MainWindow::on_rb_zoroastrian_toggled(bool checked)
{
    if (checked) {
        calendar_ = Calendar::kZoroastrian;
        UpdateInfo();
    }
}

void MainWindow::on_rb_zodiac_toggled(bool checked)
{
    if (checked) {
        horoscope_ = Horoscope::kZodiac;
        UpdateInfo();
    }
}

void MainWindow::on_rb_druid_toggled(bool checked)
{
    if (checked) {
        horoscope_ = Horoscope::kDruid;
        UpdateInfo();
    }
}

void MainWindow::on_cb_is_date_toggled(bool checked)
{
    ui->sb_day->setEnabled(checked);
    ui->cb_month->setEnabled(checked);
    ui->gb_horoscope->setEnabled(checked);
    UpdateInfo();
}

void MainWindow::on_le_year_textChanged(const QString&)
{
    UpdateInfo();
}

void MainWindow::on_sb_day_valueChanged(int)
{
    UpdateInfo();
}

void MainWindow::on_cb_month_currentIndexChanged(int)
{
    UpdateInfo();
}
