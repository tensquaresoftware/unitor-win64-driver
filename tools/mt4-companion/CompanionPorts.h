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
