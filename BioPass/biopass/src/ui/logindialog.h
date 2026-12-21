#pragma once

#include <QDialog>
#include "../services/authservice.h"

class QLineEdit;
class QLabel;
class QPushButton;

class LoginDialog : public QDialog {
    Q_OBJECT
public:
    explicit LoginDialog(QWidget* parent = nullptr);
    QString currentLogin() const;
private slots:
    void submit();
private:
    AuthService auth;
    QLineEdit* loginEdit;
    QLineEdit* passwordEdit;
    QLineEdit* repeatEdit;
    QLabel* infoLabel;
    QPushButton* actionButton;
    bool firstSetup;
};
