#include "logindialog.h"
#include <QVBoxLayout>
#include <QFormLayout>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include <QMessageBox>

LoginDialog::LoginDialog(QWidget* parent) : QDialog(parent), firstSetup(false) {
    setWindowTitle("BioPass — вход в систему");
    setFixedWidth(420);
    firstSetup = !auth.hasUsers();

    auto* layout = new QVBoxLayout(this);
    auto* title = new QLabel("BioPass");
    title->setObjectName("loginTitle");
    auto* subtitle = new QLabel(firstSetup ? "Создание учётной записи администратора" : "Система контроля биометрических пропусков");
    subtitle->setObjectName("muted");
    layout->addWidget(title);
    layout->addWidget(subtitle);

    auto* form = new QFormLayout;
    loginEdit = new QLineEdit;
    loginEdit->setPlaceholderText("Например, admin");
    passwordEdit = new QLineEdit;
    passwordEdit->setEchoMode(QLineEdit::Password);
    passwordEdit->setPlaceholderText("Введите пароль");
    repeatEdit = new QLineEdit;
    repeatEdit->setEchoMode(QLineEdit::Password);
    repeatEdit->setPlaceholderText("Повторите пароль");
    form->addRow("Логин", loginEdit);
    form->addRow("Пароль", passwordEdit);
    if (firstSetup) form->addRow("Повтор пароля", repeatEdit);
    layout->addLayout(form);

    infoLabel = new QLabel;
    infoLabel->setObjectName("muted");
    infoLabel->setWordWrap(true);
    layout->addWidget(infoLabel);
    actionButton = new QPushButton(firstSetup ? "Создать администратора" : "Войти");
    actionButton->setObjectName("primaryButton");
    layout->addWidget(actionButton);
    connect(actionButton, &QPushButton::clicked, this, &LoginDialog::submit);
    connect(passwordEdit, &QLineEdit::returnPressed, this, &LoginDialog::submit);
}

QString LoginDialog::currentLogin() const {
    return loginEdit->text().trimmed();
}

void LoginDialog::submit() {
    const QString login = loginEdit->text().trimmed();
    const QString password = passwordEdit->text();
    if (login.isEmpty()) {
        infoLabel->setText("Укажите имя пользователя.");
        return;
    }
    if (firstSetup && password.size() < 8) {
        infoLabel->setText("Пароль должен содержать не менее 8 символов.");
        return;
    }
    if (!firstSetup && password.isEmpty()) {
        infoLabel->setText("Введите пароль.");
        return;
    }
    if (firstSetup) {
        if (password != repeatEdit->text()) {
            infoLabel->setText("Пароли не совпадают.");
            return;
        }
        QString error;
        if (!auth.registerUser(login, password, error)) {
            QMessageBox::warning(this, "Ошибка", error);
            return;
        }
        accept();
        return;
    }
    if (!auth.login(login, password)) {
        infoLabel->setText("Неверный логин или пароль.");
        return;
    }
    accept();
}
