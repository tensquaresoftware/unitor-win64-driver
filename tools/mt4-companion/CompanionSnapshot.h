#pragma once

#include "CompanionRecovery.h"
#include "CompanionStatus.h"

struct CompanionLiveSnapshot
{
    CompanionProbeSnapshot probe;
    CompanionUsbFact usb;
    CompanionStatusFacts facts;
};

CompanionLiveSnapshot collectCompanionLiveSnapshot();
