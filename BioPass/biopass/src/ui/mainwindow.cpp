#include "mainwindow.h"
#include "memberdialog.h"
#include "../services/jsonservice.h"
#include "../services/biometricservice.h"
#include <QTableWidget>
#include <QHeaderView>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include <QToolBar>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QFileDialog>
#include <QInputDialog>
#include <QDate>
#include <QColor>
#include <QDialog>
#include <QDialogButtonBox>
#include <algorithm>

MainWindow::MainWindow(const QString& login, QWidget* parent) : QMainWindow(parent), currentLogin(login) {
    setWindowTitle("BioPass — контроль биометрических пропусков");
    resize(1120, 700);
    auto* central = new QWidget;
    auto* root = new QVBoxLayout(central);
    auto* top = new QHBoxLayout;
    auto* heading = new QLabel("Посетители фитнес-центра");
    heading->setObjectName("pageTitle");
    countLabel = new QLabel;
    countLabel->setObjectName("muted");
    top->addWidget(heading);
    top->addStretch();
    top->addWidget(countLabel);
    root->addLayout(top);

    auto* actions = new QHBoxLayout;
    searchEdit = new QLineEdit;
    searchEdit->setPlaceholderText("Поиск по ФИО или телефону...");
    auto* addButton = new QPushButton("Добавить посетителя");
    addButton->setObjectName("primaryButton");
    auto* editButton = new QPushButton("Изменить");
    auto* deleteButton = new QPushButton("Удалить");
    auto* verifyButton = new QPushButton("Проверить пропуск");
    auto* logButton = new QPushButton("Журнал доступа");
    auto* sortButton = new QPushButton("Сортировка");
    auto* secondFileButton = new QPushButton("Просроченные абонементы");
    actions->addWidget(searchEdit, 1);
    actions->addWidget(addButton);
    actions->addWidget(editButton);
    actions->addWidget(deleteButton);
    actions->addWidget(verifyButton);
    actions->addWidget(logButton);
    actions->addWidget(sortButton);
    actions->addWidget(secondFileButton);
    root->addLayout(actions);

    table = new QTableWidget;
    table->setColumnCount(7);
    table->setHorizontalHeaderLabels({"№", "ФИО", "Телефон", "Абонемент", "Действует до", "Статус", "Почта"});
    table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    table->horizontalHeader()->setSectionResizeMode(4, QHeaderView::Fixed);
    table->setColumnWidth(4, 125);
    table->horizontalHeader()->setSectionResizeMode(6, QHeaderView::Stretch);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->verticalHeader()->setVisible(false);
    table->setAlternatingRowColors(false);
    table->setStyleSheet("QTableWidget { background-color: #ffffff; color: #202938; alternate-background-color: #ffffff; gridline-color: #d9e0e8; } QTableWidget::item { background-color: #ffffff; color: #202938; } QTableWidget::item:selected { background-color: #dbeafe; color: #172554; }");
    root->addWidget(table, 1);

    auto* bottom = new QHBoxLayout;
    auto* exportButton = new QPushButton("Экспорт JSON");
    auto* importButton = new QPushButton("Импорт JSON");
    auto* refreshButton = new QPushButton("Обновить");
    auto* userLabel = new QLabel("Пользователь: " + currentLogin);
    userLabel->setObjectName("muted");
    bottom->addWidget(exportButton);
    bottom->addWidget(importButton);
    bottom->addWidget(refreshButton);
    bottom->addStretch();
    bottom->addWidget(userLabel);
    root->addLayout(bottom);
    setCentralWidget(central);

    connect(searchEdit, &QLineEdit::textChanged, this, &MainWindow::refresh);
    connect(addButton, &QPushButton::clicked, this, &MainWindow::addMember);
    connect(editButton, &QPushButton::clicked, this, &MainWindow::editMember);
    connect(deleteButton, &QPushButton::clicked, this, &MainWindow::removeMember);
    connect(verifyButton, &QPushButton::clicked, this, &MainWindow::verifyMember);
    connect(logButton, &QPushButton::clicked, this, &MainWindow::showAccessLog);
    connect(sortButton, &QPushButton::clicked, this, [this]() {
        const QStringList choices = {"По ФИО", "По дате окончания", "По статусу", "По типу абонемента"};
        bool ok = false;
        QInputDialog fieldDialog(this);
        fieldDialog.setWindowTitle("Сортировка");
        fieldDialog.setLabelText("Выберите поле для сортировки:");
        fieldDialog.setComboBoxItems(choices);
        fieldDialog.setComboBoxEditable(false);
        fieldDialog.resize(560, 190);
        fieldDialog.setStyleSheet("QDialog { background: #f4f6fb; } QLabel { color: #172033; } QComboBox { background: #ffffff; color: #172033; border: 1px solid #cbd5e1; padding: 8px; min-width: 320px; } QComboBox QAbstractItemView { background-color: #ffffff; color: #172033; selection-background-color: #dbeafe; selection-color: #172554; border: 1px solid #cbd5e1; } QPushButton { min-width: 90px; padding: 8px 14px; }");
        if (fieldDialog.exec() != QDialog::Accepted) return;
        const QString choice = fieldDialog.textValue();
        QString key = "full_name"; if (choice == choices[1]) key = "valid_until"; else if (choice == choices[2]) key = "status"; else if (choice == choices[3]) key = "membership_type";
        QInputDialog directionDialog(this);
        directionDialog.setWindowTitle("Направление сортировки");
        directionDialog.setLabelText("Выберите порядок сортировки:");
        directionDialog.setComboBoxItems({"По возрастанию", "По убыванию"});
        directionDialog.setComboBoxEditable(false);
        directionDialog.resize(560, 190);
        directionDialog.setStyleSheet("QDialog { background: #f4f6fb; } QLabel { color: #172033; } QComboBox { background: #ffffff; color: #172033; border: 1px solid #cbd5e1; padding: 8px; min-width: 320px; } QComboBox QAbstractItemView { background-color: #ffffff; color: #172033; selection-background-color: #dbeafe; selection-color: #172554; border: 1px solid #cbd5e1; } QPushButton { min-width: 90px; padding: 8px 14px; }");
        if (directionDialog.exec() != QDialog::Accepted) return;
        const QString direction = directionDialog.textValue();
        QList<Member> sorted = repository.all(searchEdit->text(), key);
        if (direction == "По убыванию") std::reverse(sorted.begin(), sorted.end());
        table->setRowCount(sorted.size());
        for (int i=0;i<sorted.size();++i) { const Member& m=sorted.at(i); const QStringList v={QString::number(i+1),m.fullName,m.phone,m.membershipType,m.validUntil.toString("dd.MM.yyyy"),m.status,m.email}; for(int c=0;c<v.size();++c){ auto* item=new QTableWidgetItem(v.at(c)); if(c==0)item->setData(Qt::UserRole,m.id); table->setItem(i,c,item); } }
    });
    connect(secondFileButton, &QPushButton::clicked, this, [this]() {
        QString error; if (!repository.createExpiredFile(error)) { showError(error); return; }
        const auto answer = QMessageBox::question(this, "Второй файл", "Файл просроченных абонементов сформирован. Открыть его содержимое?");
        if (answer != QMessageBox::Yes) return;
        const QList<Member> records = repository.readExpiredFile(error); if (!error.isEmpty()) { showError(error); return; }
        QDialog dialog(this); dialog.setWindowTitle("Просроченные абонементы — второй бинарный файл"); dialog.resize(820, 460); auto* box=new QVBoxLayout(&dialog); auto* view=new QTableWidget; view->setColumnCount(4); view->setHorizontalHeaderLabels({"№","ФИО","Тип","Действует до"}); view->horizontalHeader()->setSectionResizeMode(0,QHeaderView::Fixed); view->setColumnWidth(0,55); view->horizontalHeader()->setSectionResizeMode(1,QHeaderView::Stretch); view->horizontalHeader()->setSectionResizeMode(2,QHeaderView::Fixed); view->setColumnWidth(2,150); view->horizontalHeader()->setSectionResizeMode(3,QHeaderView::Fixed); view->setColumnWidth(3,170); view->setStyleSheet("QTableWidget { background: #ffffff; color: #202938; gridline-color: #d9e0e8; } QTableWidget::item { background: #ffffff; color: #202938; } QTableWidget::item:selected { background: #dbeafe; color: #172554; }"); view->setRowCount(records.size()); for(int i=0;i<records.size();++i){ const auto& m=records.at(i); QStringList vals={QString::number(i+1),m.fullName,m.membershipType,m.validUntil.toString("dd.MM.yyyy")}; for(int c=0;c<4;++c)view->setItem(i,c,new QTableWidgetItem(vals.at(c))); } box->addWidget(view); auto* close=new QDialogButtonBox(QDialogButtonBox::Close); connect(close,&QDialogButtonBox::rejected,&dialog,&QDialog::reject); box->addWidget(close); dialog.exec();
    });
    connect(exportButton, &QPushButton::clicked, this, &MainWindow::exportJson);
    connect(importButton, &QPushButton::clicked, this, &MainWindow::importJson);
    connect(refreshButton, &QPushButton::clicked, this, &MainWindow::refresh);
    connect(table, &QTableWidget::cellDoubleClicked, this, &MainWindow::editMember);
    refresh();
}

void MainWindow::refresh() {
    const QList<Member> members = repository.all(searchEdit->text());
    table->setRowCount(members.size());
    for (int i = 0; i < members.size(); ++i) {
        const Member& member = members.at(i);
        QString membershipType = member.membershipType.trimmed().toLower();
        if (membershipType == "разовый") membershipType = "Разовый";
        else if (membershipType == "месячный") membershipType = "Месячный";
        else if (membershipType == "годовой") membershipType = "Годовой";
        const QStringList values = {QString::number(i + 1), member.fullName, member.phone, membershipType,
            member.validUntil.toString("dd.MM.yyyy"), member.status, member.email};
        for (int column = 0; column < values.size(); ++column) {
            auto* item = new QTableWidgetItem(values.at(column));
            if (column == 0) item->setData(Qt::UserRole, member.id);
            if (column == 5 && member.status != "Активен") item->setForeground(QColor("#d97706"));
            table->setItem(i, column, item);
        }
    }
    countLabel->setText("Записей: " + QString::number(members.size()));
}

qint64 MainWindow::selectedId() const {
    const int row = table->currentRow();
    if (row < 0 || !table->item(row, 0)) return 0;
    return table->item(row, 0)->data(Qt::UserRole).toLongLong();
}

void MainWindow::showError(const QString& message) {
    QMessageBox::warning(this, "BioPass", message);
}

void MainWindow::addMember() {
    MemberDialog dialog(this);
    if (dialog.exec() != QDialog::Accepted) return;
    QString error;
    if (!repository.add(dialog.member(), error)) { showError(error); return; }
    refresh();
}

void MainWindow::editMember() {
    const qint64 id = selectedId();
    if (!id) { showError("Выберите посетителя."); return; }
    Member selected;
    for (const Member& member : repository.all()) if (member.id == id) selected = member;
    MemberDialog dialog(this);
    dialog.setMember(selected);
    if (dialog.exec() != QDialog::Accepted) return;
    QString error;
    if (!repository.update(dialog.member(), error)) { showError(error); return; }
    refresh();
}

void MainWindow::removeMember() {
    const qint64 id = selectedId();
    if (!id) { showError("Выберите посетителя."); return; }
    QMessageBox confirm(this);
    confirm.setWindowTitle("Подтверждение удаления");
    confirm.setText("Удалить выбранную запись?");
    confirm.setIcon(QMessageBox::Question);
    confirm.setStandardButtons(QMessageBox::Yes | QMessageBox::No);
    confirm.setDefaultButton(QMessageBox::No);
    confirm.setMinimumSize(520, 190);
    confirm.setStyleSheet("QMessageBox { background: #f4f6fb; } QLabel { min-width: 360px; min-height: 45px; color: #172033; } QPushButton { min-width: 100px; padding: 8px 14px; }");
    if (confirm.exec() != QMessageBox::Yes) return;
    QString error;
    if (!repository.remove(id, error)) { showError(error); return; }
    refresh();
}

void MainWindow::verifyMember() {
    const qint64 id = selectedId();
    if (!id) { showError("Выберите посетителя."); return; }
    Member selected;
    for (const Member& member : repository.all()) if (member.id == id) selected = member;
    QInputDialog sampleDialog(this);
    sampleDialog.setWindowTitle("Биометрическая проверка");
    sampleDialog.setInputMode(QInputDialog::TextInput);
    sampleDialog.setLabelText("Введите демо-образец биометрии:");
    sampleDialog.setTextEchoMode(QLineEdit::Password);
    sampleDialog.resize(580, 200);
    sampleDialog.setStyleSheet("QDialog { background: #f4f6fb; } QLabel { color: #172033; } QLineEdit { background: #ffffff; color: #172033; border: 1px solid #cbd5e1; padding: 9px; min-width: 380px; } QPushButton { min-width: 100px; padding: 8px 14px; }");
    if (sampleDialog.exec() != QDialog::Accepted) return;
    const QString sample = sampleDialog.textValue();
    const bool match = BiometricService::verifyDemoTemplate(selected, sample);
    const bool valid = selected.status == "Активен" && selected.validUntil >= QDate::currentDate();
    const bool allowed = match && valid;
    QString error;
    repository.logAccess(id, allowed ? "Разрешён" : "Отклонён", match ? (valid ? "Совпадение образца" : "Абонемент недействителен") : "Образец не совпал", error);
    QMessageBox::information(this, allowed ? "Доступ разрешён" : "Доступ отклонён",
        allowed ? "Биометрический образец совпал. Пропуск действителен." : "Проверка не пройдена. Доступ запрещён.");
}


void MainWindow::showAccessLog() {
    QDialog dialog(this);
    dialog.setWindowTitle("Журнал доступа");
    dialog.resize(850, 480);
    auto* layout = new QVBoxLayout(&dialog);
    auto* logTable = new QTableWidget;
    logTable->setColumnCount(4);
    logTable->setHorizontalHeaderLabels({"Дата и время", "Посетитель", "Результат", "Подробности"});
    logTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
    logTable->setColumnWidth(0, 180);
    logTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    logTable->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Stretch);
    logTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    logTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    logTable->setAlternatingRowColors(false);
    logTable->setStyleSheet("QTableWidget { background-color: #ffffff; color: #202938; alternate-background-color: #ffffff; gridline-color: #d9e0e8; } QTableWidget::item { background-color: #ffffff; color: #202938; } QTableWidget::item:selected { background-color: #dbeafe; color: #172554; }");
    const QList<QStringList> logs = repository.accessLogs();
    logTable->setRowCount(logs.size());
    for (int row = 0; row < logs.size(); ++row) {
        for (int column = 0; column < logs.at(row).size(); ++column) {
            logTable->setItem(row, column, new QTableWidgetItem(logs.at(row).at(column)));
        }
    }
    layout->addWidget(logTable);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Close);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    layout->addWidget(buttons);
    dialog.exec();
}

void MainWindow::exportJson() {
    const QString path = QFileDialog::getSaveFileName(this, "Экспорт данных", "biopass_export.json", "JSON (*.json)");
    if (path.isEmpty()) return;
    QString error;
    if (!JsonService::exportMembers(repository.all(), path, error)) { showError(error); return; }
    QMessageBox::information(this, "Экспорт", "Данные успешно сохранены в JSON.");
}

void MainWindow::importJson() {
    const QString path = QFileDialog::getOpenFileName(this, "Импорт данных", QString(), "JSON (*.json)");
    if (path.isEmpty()) return;
    QList<Member> members;
    QString error;
    if (!JsonService::importMembers(path, members, error)) { showError(error); return; }
    if (QMessageBox::question(this, "Импорт", "Добавить " + QString::number(members.size()) + " записей из файла?") != QMessageBox::Yes) return;
    if (!repository.importMembers(members, error)) { showError(error); return; }
    refresh();
    QMessageBox::information(this, "Импорт", "Импорт завершён.");
}
