// SPDX-FileCopyrightText: 2026 Reion Wong <reionwong@gmail.com>
// SPDX-License-Identifier: BSD-3-Clause

// The daemon under test never touches a VT or logind: every VT is taken at
// once and every switch succeeds.

#include "daemon/terminal.h"

#include <vector>

namespace dm {

int graphicsModeRequests = 0;
std::vector<int> restoredTextVts;
std::vector<std::string> activatedSessions;
bool activateSessionResult = true;
bool sessionActiveResult = true;
bool controlledResult = true;

void resetTerminalStub()
{
    graphicsModeRequests = 0;
    restoredTextVts.clear();
    activatedSessions.clear();
    activateSessionResult = true;
    sessionActiveResult = true;
    controlledResult = true;
}

bool setGraphicsMode(int)
{
    ++graphicsModeRequests;
    return true;
}

void restoreTextMode(int vt)
{
    restoredTextVts.push_back(vt);
}

bool isControlled(int)
{
    return controlledResult;
}

int activeVt()
{
    return 0;
}

bool activateSession(const std::string &sessionId)
{
    activatedSessions.push_back(sessionId);
    return activateSessionResult;
}

bool isSessionActive(const std::string &)
{
    return sessionActiveResult;
}

} // namespace dm
