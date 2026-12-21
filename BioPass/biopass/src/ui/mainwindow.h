#pragma once

#include <QMainWindow>
#include "../data/memberrepository.h"

class QTableWidget;
class QLineEdit;
class QLabel;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(const QString& login, QWidget* parent = nullptr);
private slots:
    void refresh();
    void addMember();
    void editMember();
    void removeMember();
    void verifyMember();
    void exportJson();
    void importJson();
    void showAccessLog();
private:
    qint64 selectedId() const;
    void showError(const QString& message);
    MemberRepository repository;
    QTableWidget* table;
    QLineEdit* searchEdit;
    QLabel* countLabel;
    QString currentLogin;
};
