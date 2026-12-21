#include "biometricservice.h"
#include <QCryptographicHash>
#include <QRandomGenerator>

static QString makeSalt() {
    QByteArray salt(16, '\0');
    for (int i = 0; i < salt.size(); ++i) salt[i] = static_cast<char>(QRandomGenerator::system()->generate() & 0xff);
    return QString::fromLatin1(salt.toHex());
}

void BiometricService::createDemoTemplate(Member& member, const QString& sample) {
    member.biometricSalt = makeSalt();
    const QByteArray value = member.biometricSalt.toUtf8() + sample.trimmed().toUtf8();
    member.biometricHash = QString::fromLatin1(QCryptographicHash::hash(value, QCryptographicHash::Sha256).toHex());
}

bool BiometricService::verifyDemoTemplate(const Member& member, const QString& sample) {
    const QByteArray value = member.biometricSalt.toUtf8() + sample.trimmed().toUtf8();
    const QString hash = QString::fromLatin1(QCryptographicHash::hash(value, QCryptographicHash::Sha256).toHex());
    return !sample.trimmed().isEmpty() && hash == member.biometricHash;
}
