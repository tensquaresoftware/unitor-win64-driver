#include "CompanionUsbProbe.h"

#include "CompanionHiddenChild.h"

CompanionUsbFact probeUsbViaSiblingBridge(bool bridgeRunning)
{
    CompanionUsbFact usb;
    if (bridgeRunning)
    {
        usb.present = true;
        usb.probed = false;
        return usb;
    }
    std::wstring bridge;
    std::string error;
    if (!resolveSiblingBridgePath(bridge, error))
    {
        usb.present = false;
        usb.probed = true;
        return usb;
    }
    CompanionHiddenChild child;
    child.exe = bridge;
    child.arguments = kBridgeProbeUsbFlag;
    child.timeoutMs = kUsbProbeTimeoutMs;
    CompanionHiddenChildResult result;
    if (!runHiddenChild(child, result) || !result.spawned || result.timedOut)
    {
        usb.present = false;
        usb.probed = false;
        return usb;
    }
    usb.probed = true;
    usb.present = result.exitCode == 0;
    return usb;
}
