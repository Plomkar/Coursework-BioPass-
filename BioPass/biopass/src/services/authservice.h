#pragma once

#include <QString>

class AuthService {
public:
    bool hasUsers() const;
    bool registerUser(const QString& login, const QString& password, QString& error) const;
    bool login(const QString& login, const QString& password) const;
private:
    QByteArray makeSalt() const;
    QByteArray makeHash(const QString& password, const QByteArray& salt) const;
};
