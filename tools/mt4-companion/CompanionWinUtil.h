#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <string>

inline constexpr int kMidiEnumTimeoutMs = 20000;
inline constexpr int kUsbProbeTimeoutMs = 20000;
inline constexpr int kBridgeStopGraceMs = 4000;
inline constexpr int kBridgeStopTermMs = 3000;
inline constexpr wchar_t kCompanionEnumFlag[] = L"--enum-midi-names";
inline constexpr wchar_t kCompanionRepairFlag[] = L"--repair-midisrv";
inline constexpr wchar_t kBridgeProbeUsbFlag[] = L"--probe-usb";

std::string wideToUtf8(const std::wstring& wide);
std::wstring utf8ToWide(const std::string& utf8);
bool commandHasFlag(const wchar_t* commandLine, const wchar_t* flag);
bool resolveSelfDirectory(std::wstring& directoryOut, std::string& errorOut);
bool resolveSiblingBridgePath(std::wstring& pathOut, std::string& errorOut);
bool resolveSelfExecutablePath(std::wstring& pathOut, std::string& errorOut);
bool pathsEqualIgnoreCase(const std::wstring& left, const std::wstring& right);
void joinDirectoryFile(const std::wstring& directory, const wchar_t* file, std::wstring& pathOut);
