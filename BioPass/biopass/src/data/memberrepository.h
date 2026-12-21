#pragma once
#include "../models/member.h"
#include <QList>
#include <QStringList>

class MemberRepository {
public:
    QList<Member> all(const QString& filter = QString(), const QString& order = "full_name") const;
    bool add(const Member& member, QString& error) const;
    bool update(const Member& member, QString& error) const;
    bool remove(qint64 id, QString& error) const;
    bool logAccess(qint64 memberId, const QString& result, const QString& details, QString& error) const;
    QList<QStringList> accessLogs() const;
    bool importMembers(const QList<Member>& members, QString& error) const;
    bool createExpiredFile(QString& error) const;
    QList<Member> readExpiredFile(QString& error) const;
private:
    QString dataPath(const QString& name) const;
    QList<Member> readMembers(QString& error) const;
    bool writeMembers(const QList<Member>& members, QString& error) const;
};
