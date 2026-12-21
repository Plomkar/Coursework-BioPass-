#include "authservice.h"
#include <QFile>
#include <QDir>
#include <QDataStream>
#include <QStandardPaths>
#include <QRandomGenerator>
#include <openssl/evp.h>

static QString usersFile() {
    const QString dir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(dir);
    return dir + "/users.dat";
}

QByteArray AuthService::makeSalt() const {
    QByteArray salt(16, '\0');
    for (int i=0;i<salt.size();++i) salt[i]=static_cast<char>(QRandomGenerator::system()->generate() & 0xff);
    return salt.toHex();
}

QByteArray AuthService::makeHash(const QString& password, const QByteArray& salt) const {
    QByteArray result(32, '\0'); const QByteArray pass=password.toUtf8(); const QByteArray rawSalt=QByteArray::fromHex(salt);
    PKCS5_PBKDF2_HMAC(pass.constData(), pass.size(), reinterpret_cast<const unsigned char*>(rawSalt.constData()), rawSalt.size(), 150000, EVP_sha256(), result.size(), reinterpret_cast<unsigned char*>(result.data()));
    return result.toHex();
}

bool AuthService::hasUsers() const {
    QFile file(usersFile()); if (!file.exists() || !file.open(QIODevice::ReadOnly)) return false;
    QDataStream in(&file); QString login; QByteArray salt, hash; in >> login >> salt >> hash; return in.status()==QDataStream::Ok;
}

bool AuthService::registerUser(const QString& login, const QString& password, QString& error) const {
    QFile file(usersFile()); if (!file.open(QIODevice::WriteOnly)) { error="Не удалось сохранить учётную запись: "+file.errorString(); return false; }
    const QByteArray salt=makeSalt(); QDataStream out(&file); out << login.trimmed() << salt << makeHash(password,salt);
    if (out.status()!=QDataStream::Ok) { error="Ошибка записи учётной записи."; return false; } return true;
}

bool AuthService::login(const QString& login, const QString& password) const {
    QFile file(usersFile()); if (!file.open(QIODevice::ReadOnly)) return false;
    QDataStream in(&file); QString savedLogin; QByteArray salt, hash; in >> savedLogin >> salt >> hash;
    return in.status()==QDataStream::Ok && savedLogin==login.trimmed() && makeHash(password,salt)==hash;
}
