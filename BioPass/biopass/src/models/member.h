#pragma once

#include <QString>
#include <QDate>

struct Member {
    qint64 id = 0;
    QString fullName;
    QString phone;
    QString email;
    QString membershipType;
    QDate validUntil;
    QString status;
    QString biometricSalt;
    QString biometricHash;
};
