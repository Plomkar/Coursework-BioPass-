#include "memberdialog.h"
#include "../services/biometricservice.h"
#include <QVBoxLayout>
#include <QFormLayout>
#include <QLineEdit>
#include <QComboBox>
#include <QDateEdit>
#include <QDialogButtonBox>
#include <QLabel>
#include <QMessageBox>
#include <QDate>
#include <QCalendarWidget>
#include <QPalette>
#include <QColor>

MemberDialog::MemberDialog(QWidget* parent) : QDialog(parent) {
    setWindowTitle("Карточка посетителя");
    setMinimumWidth(440);
    auto* layout = new QVBoxLayout(this);
    auto* form = new QFormLayout;
    nameEdit = new QLineEdit;
    phoneEdit = new QLineEdit;
    emailEdit = new QLineEdit;
    typeBox = new QComboBox;
    typeBox->addItems({"Разовый", "Месячный", "Годовой"});
    dateEdit = new QDateEdit(QDate::currentDate().addMonths(1));
    dateEdit->setCalendarPopup(true);
    auto* calendar = dateEdit->calendarWidget();
    calendar->setStyleSheet(
        "QCalendarWidget QWidget { background-color: #ffffff; color: #202938; }"
        "QCalendarWidget QToolButton { background-color: #ffffff; color: #202938; padding: 5px; }"
        "QCalendarWidget QSpinBox { background-color: #ffffff; color: #202938; }"
        "QCalendarWidget QAbstractItemView { background-color: #ffffff; alternate-background-color: #ffffff; color: #202938; selection-background-color: #2563eb; selection-color: #ffffff; gridline-color: #d1d5db; }"
        "QCalendarWidget QHeaderView::section { background-color: #ffffff; color: #202938; border: 0px; padding: 4px; }"
        "QCalendarWidget QTableView { background-color: #ffffff; alternate-background-color: #ffffff; color: #202938; selection-background-color: #2563eb; selection-color: #ffffff; }"
        "QCalendarWidget QTableView QTableCornerButton::section { background-color: #ffffff; }"
        "QCalendarWidget QMenu { background-color: #ffffff; color: #202938; }"
    );
    QPalette calendarPalette = calendar->palette();
    calendarPalette.setColor(QPalette::Window, Qt::white);
    calendarPalette.setColor(QPalette::Base, Qt::white);
    calendarPalette.setColor(QPalette::Text, QColor("#202938"));
    calendarPalette.setColor(QPalette::Button, Qt::white);
    calendarPalette.setColor(QPalette::ButtonText, QColor("#202938"));
    calendar->setPalette(calendarPalette);
    statusBox = new QComboBox;
    statusBox->addItems({"Активен", "Приостановлен", "Заблокирован"});
    const QString fieldStyle = "QComboBox, QDateEdit { background-color: #ffffff; color: #202938; border: 1px solid #aeb8c6; border-radius: 6px; padding: 6px; min-height: 22px; } QComboBox QAbstractItemView { background-color: #ffffff; color: #202938; selection-background-color: #dbeafe; selection-color: #172554; }";
    typeBox->setStyleSheet(fieldStyle);
    statusBox->setStyleSheet(fieldStyle);
    dateEdit->setStyleSheet(fieldStyle);
    connect(typeBox, &QComboBox::currentTextChanged, this, [this](const QString& type) {
        const QDate today = QDate::currentDate();
        if (type == "Разовый") dateEdit->setDate(today);
        else if (type == "Месячный") dateEdit->setDate(today.addMonths(1));
        else if (type == "Годовой") dateEdit->setDate(today.addYears(1));
    });
    biometricEdit = new QLineEdit;
    biometricEdit->setPlaceholderText("Демо-образец: например, BIO-1001");
    form->addRow("ФИО", nameEdit);
    form->addRow("Телефон", phoneEdit);
    form->addRow("Электронная почта", emailEdit);
    form->addRow("Тип абонемента", typeBox);
    form->addRow("Действует до", dateEdit);
    form->addRow("Статус", statusBox);
    form->addRow("Демо-образец биометрии", biometricEdit);
    layout->addLayout(form);
    auto* note = new QLabel("В демонстрационной версии образец вводится вручную. Реальный биометрический сканер не подключён.");
    note->setWordWrap(true);
    note->setObjectName("muted");
    layout->addWidget(note);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel);
    layout->addWidget(buttons);
    connect(buttons, &QDialogButtonBox::accepted, this, [this]() {
        if (nameEdit->text().trimmed().isEmpty() || phoneEdit->text().trimmed().isEmpty() || biometricEdit->text().trimmed().isEmpty()) {
            QMessageBox::warning(this, "Проверка данных", "Заполните ФИО, телефон и демо-образец биометрии.");
            return;
        }
        accept();
    });
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

void MemberDialog::setMember(const Member& memberValue) {
    current = memberValue;
    nameEdit->setText(memberValue.fullName);
    phoneEdit->setText(memberValue.phone);
    emailEdit->setText(memberValue.email);
    typeBox->setCurrentText(memberValue.membershipType);
    dateEdit->setDate(memberValue.validUntil.isValid() ? memberValue.validUntil : QDate::currentDate().addMonths(1));
    statusBox->setCurrentText(memberValue.status);
    biometricEdit->clear();
}

Member MemberDialog::member() const {
    Member result = current;
    result.fullName = nameEdit->text().trimmed();
    result.phone = phoneEdit->text().trimmed();
    result.email = emailEdit->text().trimmed();
    result.membershipType = typeBox->currentText();
    result.validUntil = dateEdit->date();
    result.status = statusBox->currentText();
    if (!biometricEdit->text().trimmed().isEmpty()) BiometricService::createDemoTemplate(result, biometricEdit->text());
    return result;
}
