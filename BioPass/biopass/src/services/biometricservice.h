#pragma once

#include <QString>
#include "../models/member.h"

class BiometricService {
public:
    static void createDemoTemplate(Member& member, const QString& sample);
    static bool verifyDemoTemplate(const Member& member, const QString& sample);
};
