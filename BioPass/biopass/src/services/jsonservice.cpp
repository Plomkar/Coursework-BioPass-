#include "jsonservice.h"
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

bool JsonService::exportMembers(const QList<Member>& members, const QString& path, QString& error) {
    QJsonArray array;
    for (const Member& member : members) {
        QJsonObject object;
        object["full_name"] = member.fullName;
        object["phone"] = member.phone;
        object["email"] = member.email;
        object["membership_type"] = member.membershipType;
        object["valid_until"] = member.validUntil.toString(Qt::ISODate);
        object["status"] = member.status;
        object["biometric_salt"] = member.biometricSalt;
        object["biometric_hash"] = member.biometricHash;
        array.append(object);
    }
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) { error = file.errorString(); return false; }
    file.write(QJsonDocument(array).toJson(QJsonDocument::Indented));
    file.close();
    return true;
}

bool JsonService::importMembers(const QString& path, QList<Member>& members, QString& error) {
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) { error = file.errorString(); return false; }
    QJsonParseError parseError;
    const QJsonDocument document = QJsonDocument::fromJson(file.readAll(), &parseError);
    file.close();
    if (parseError.error != QJsonParseError::NoError || !document.isArray()) {
        error = "Файл JSON имеет неверный формат";
        return false;
    }
    for (const QJsonValue& value : document.array()) {
        if (!value.isObject()) { error = "Запись JSON имеет неверный формат"; return false; }
        const QJsonObject object = value.toObject();
        Member member;
        member.fullName = object.value("full_name").toString().trimmed();
        member.phone = object.value("phone").toString().trimmed();
        member.email = object.value("email").toString().trimmed();
        member.membershipType = object.value("membership_type").toString().trimmed();
        member.validUntil = QDate::fromString(object.value("valid_until").toString(), Qt::ISODate);
        member.status = object.value("status").toString("Активен");
        member.biometricSalt = object.value("biometric_salt").toString();
        member.biometricHash = object.value("biometric_hash").toString();
        if (member.fullName.isEmpty() || member.phone.isEmpty() || !member.validUntil.isValid() || member.biometricSalt.isEmpty() || member.biometricHash.isEmpty()) {
            error = "В JSON обнаружена неполная или некорректная запись";
            return false;
        }
        members.append(member);
    }
    return true;
}
