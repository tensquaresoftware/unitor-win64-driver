#pragma once

#include "CompanionPorts.h"
#include "CompanionStatus.h"

int runEnumMidiNamesCommand();
void fillSnapshotFromBoundedMidiEnum(CompanionProbeSnapshot& snapshot);
