#include "memberrepository.h"
#include <QDataStream>
#include <QFile>
#include <QSaveFile>
#include <QDir>
#include <QStandardPaths>
#include <QDateTime>
#include <algorithm>

QString MemberRepository::dataPath(const QString& name) const {
    const QString dir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(dir);
    return dir + "/" + name;
}

QList<Member> MemberRepository::readMembers(QString& error) const {
    QList<Member> members;
    QFile file(dataPath("members.dat"));
    if (!file.exists()) return members;
    if (!file.open(QIODevice::ReadOnly)) { error = "Не удалось открыть файл записей: " + file.errorString(); return {}; }
    QDataStream in(&file);
    in.setVersion(QDataStream::Qt_6_0);
    quint32 count = 0;
    in >> count;
    if (count > 100000) { error = "Файл записей имеет неверный формат."; return {}; }
    for (quint32 i = 0; i < count; ++i) {
        Member m;
        in >> m.id >> m.fullName >> m.phone >> m.email >> m.membershipType >> m.validUntil >> m.status >> m.biometricSalt >> m.biometricHash;
        if (in.status() != QDataStream::Ok) { error = "Ошибка чтения файла записей."; return {}; }
        members.append(m);
    }
    return members;
}

bool MemberRepository::writeMembers(const QList<Member>& members, QString& error) const {
    QSaveFile file(dataPath("members.dat"));
    if (!file.open(QIODevice::WriteOnly)) { error = "Не удалось сохранить записи: " + file.errorString(); return false; }
    QDataStream out(&file);
    out.setVersion(QDataStream::Qt_6_0);
    out << quint32(members.size());
    for (const Member& m : members)
        out << m.id << m.fullName << m.phone << m.email << m.membershipType << m.validUntil << m.status << m.biometricSalt << m.biometricHash;
    if (out.status() != QDataStream::Ok || !file.commit()) { error = "Ошибка записи файла данных."; return false; }
    return true;
}

QList<Member> MemberRepository::all(const QString& filter, const QString& order) const {
    QString error;
    QList<Member> members = readMembers(error);
    if (!filter.isEmpty()) {
        QList<Member> filtered;
        for (const Member& m : members)
            if (m.fullName.contains(filter, Qt::CaseInsensitive) || m.phone.contains(filter, Qt::CaseInsensitive)) filtered.append(m);
        members = filtered;
    }
    if (order == "valid_until") std::sort(members.begin(), members.end(), [](const Member& a, const Member& b){ return a.validUntil < b.validUntil; });
    else if (order == "status") std::sort(members.begin(), members.end(), [](const Member& a, const Member& b){ return a.status < b.status; });
    else if (order == "membership_type") std::sort(members.begin(), members.end(), [](const Member& a, const Member& b){ return a.membershipType < b.membershipType; });
    else std::sort(members.begin(), members.end(), [](const Member& a, const Member& b){ return a.fullName.toLower() < b.fullName.toLower(); });
    return members;
}

bool MemberRepository::add(const Member& member, QString& error) const {
    QList<Member> members = readMembers(error); if (!error.isEmpty()) return false;
    Member copy = member; qint64 nextId = 1;
    for (const Member& m : members) nextId = qMax(nextId, m.id + 1);
    copy.id = nextId; members.append(copy); return writeMembers(members, error);
}

bool MemberRepository::update(const Member& member, QString& error) const {
    QList<Member> members = readMembers(error); if (!error.isEmpty()) return false;
    for (Member& m : members) if (m.id == member.id) { m = member; return writeMembers(members, error); }
    error = "Запись не найдена."; return false;
}

bool MemberRepository::remove(qint64 id, QString& error) const {
    QList<Member> members = readMembers(error); if (!error.isEmpty()) return false;
    for (int i = 0; i < members.size(); ++i) if (members[i].id == id) { members.removeAt(i); return writeMembers(members, error); }
    error = "Запись не найдена."; return false;
}

bool MemberRepository::logAccess(qint64 memberId, const QString& result, const QString& details, QString& error) const {
    QFile file(dataPath("access.dat"));
    if (!file.open(QIODevice::Append)) { error = "Не удалось открыть журнал: " + file.errorString(); return false; }
    QDataStream out(&file); out.setVersion(QDataStream::Qt_6_0);
    out << QDateTime::currentDateTime() << memberId << result << details;
    if (out.status() != QDataStream::Ok) { error = "Не удалось записать событие журнала."; return false; }
    return true;
}

QList<QStringList> MemberRepository::accessLogs() const {
    QList<QStringList> rows; QFile file(dataPath("access.dat"));
    if (!file.exists() || !file.open(QIODevice::ReadOnly)) return rows;
    QDataStream in(&file); in.setVersion(QDataStream::Qt_6_0);
    while (!in.atEnd()) {
        QDateTime time; qint64 id; QString result, details; in >> time >> id >> result >> details;
        if (in.status() != QDataStream::Ok) break;
        QString name = "Посетитель удалён";
        for (const Member& m : all()) if (m.id == id) { name = m.fullName; break; }
        rows.prepend({time.toString("dd.MM.yyyy HH:mm:ss"), name, result, details});
    }
    return rows;
}

bool MemberRepository::importMembers(const QList<Member>& imported, QString& error) const {
    QList<Member> members = readMembers(error); if (!error.isEmpty()) return false;
    qint64 nextId = 1; for (const Member& m : members) nextId = qMax(nextId, m.id + 1);
    for (Member m : imported) { m.id = nextId++; members.append(m); }
    return writeMembers(members, error);
}

bool MemberRepository::createExpiredFile(QString& error) const {
    QList<Member> expired;
    for (const Member& m : all()) if (m.validUntil < QDate::currentDate()) expired.append(m);
    QSaveFile file(dataPath("expired_members.dat"));
    if (!file.open(QIODevice::WriteOnly)) { error = "Не удалось создать второй файл: " + file.errorString(); return false; }
    QDataStream out(&file); out.setVersion(QDataStream::Qt_6_0); out << quint32(expired.size());
    for (const Member& m : expired) out << m.id << m.fullName << m.phone << m.email << m.membershipType << m.validUntil << m.status << m.biometricSalt << m.biometricHash;
    if (out.status() != QDataStream::Ok || !file.commit()) { error = "Ошибка записи второго файла."; return false; }
    return true;
}

QList<Member> MemberRepository::readExpiredFile(QString& error) const {
    QList<Member> members; QFile file(dataPath("expired_members.dat"));
    if (!file.exists()) { error = "Сначала сформируйте файл просроченных абонементов."; return members; }
    if (!file.open(QIODevice::ReadOnly)) { error = "Не удалось открыть второй файл."; return members; }
    QDataStream in(&file); in.setVersion(QDataStream::Qt_6_0); quint32 count; in >> count;
    if (count > 100000) { error = "Второй файл имеет неверный формат."; return {}; }
    for (quint32 i=0; i<count; ++i) { Member m; in >> m.id >> m.fullName >> m.phone >> m.email >> m.membershipType >> m.validUntil >> m.status >> m.biometricSalt >> m.biometricHash; if (in.status()!=QDataStream::Ok) { error="Ошибка чтения второго файла."; return {}; } members.append(m); }
    return members;
}
