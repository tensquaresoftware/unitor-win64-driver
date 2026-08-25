#include "CompanionSnapshot.h"

#include "CompanionBridgeProcess.h"
#include "CompanionMidiEnum.h"
#include "CompanionUsbProbe.h"

CompanionLiveSnapshot collectCompanionLiveSnapshot()
{
    CompanionLiveSnapshot live;
    live.probe.bridgeProcessRunning = siblingBridgeIsRunning();
    fillSnapshotFromBoundedMidiEnum(live.probe);
    live.probe.bridgeProcessRunning = siblingBridgeIsRunning();
    live.usb = probeUsbViaSiblingBridge(live.probe.bridgeProcessRunning);
    live.facts = classifyCompanionStatus(live.probe);
    return live;
}
