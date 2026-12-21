#pragma once

#include "../models/member.h"
#include <QList>
#include <QString>

class JsonService {
public:
    static bool exportMembers(const QList<Member>& members, const QString& path, QString& error);
    static bool importMembers(const QString& path, QList<Member>& members, QString& error);
};
