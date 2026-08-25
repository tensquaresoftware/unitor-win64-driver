#pragma once

#include "CompanionWinUtil.h"

#include <string>

struct CompanionHiddenChild
{
    std::wstring exe;
    std::wstring arguments;
    DWORD timeoutMs = 20000;
};

struct CompanionHiddenChildResult
{
    bool timedOut = false;
    bool spawned = false;
    DWORD exitCode = 1;
    std::string stdoutText;
    std::string error;
};

bool runHiddenChild(const CompanionHiddenChild& child, CompanionHiddenChildResult& resultOut);
