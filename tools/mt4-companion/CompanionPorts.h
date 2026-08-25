#pragma once

#include "CompanionStatus.h"

#include <string>
#include <vector>

bool nameHasMt4InNeedle(const std::string& name);
bool nameHasMt4OutNeedle(const std::string& name);

void applyPortNamesToSnapshot(
    const std::vector<std::string>& names,
    CompanionProbeSnapshot& snapshot);

std::vector<std::string> splitPortNameLines(const std::string& text);

void applyMidiEnumOutcome(
    bool timedOut,
    const std::vector<std::string>& names,
    CompanionProbeSnapshot& snapshot);

void applyMidiEnumFailed(CompanionProbeSnapshot& snapshot);

struct CompanionMidiEnumChildOutcome
{
    bool spawned = false;
    bool timedOut = false;
    unsigned exitCode = 1;
    std::string stdoutText;
};

void applyBoundedMidiEnumChildResult(
    const CompanionMidiEnumChildOutcome& child,
    CompanionProbeSnapshot& snapshot);

void applyMidiEnumRunResult(
    bool runOk,
    const CompanionMidiEnumChildOutcome& child,
    CompanionProbeSnapshot& snapshot);
