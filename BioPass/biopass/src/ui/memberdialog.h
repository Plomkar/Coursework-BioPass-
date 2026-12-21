#pragma once

#include <QDialog>
#include "../models/member.h"

class QLineEdit;
class QComboBox;
class QDateEdit;

class MemberDialog : public QDialog {
    Q_OBJECT
public:
    explicit MemberDialog(QWidget* parent = nullptr);
    void setMember(const Member& member);
    Member member() const;
private:
    QLineEdit* nameEdit;
    QLineEdit* phoneEdit;
    QLineEdit* emailEdit;
    QLineEdit* biometricEdit;
    QComboBox* typeBox;
    QComboBox* statusBox;
    QDateEdit* dateEdit;
    Member current;
};
