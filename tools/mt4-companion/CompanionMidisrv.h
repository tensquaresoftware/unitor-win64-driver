#pragma once

#include <string>

int runElevatedMidisrvReset();
bool requestMidisrvResetWithUac(std::string& errorOut, bool& cancelledOut);
