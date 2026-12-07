// Prefix header for the vw-mcp plug-in (precompiled).
// The Vectorworks SDK requires exactly one of DEV_BLD / RELEASE_BLD; Config/vw-mcp.xcconfig and
// plugin/win/vw-mcp.vcxproj define RELEASE_BLD for every configuration.
#pragma once

#if defined(_WINDOWS)
// Windows headers first, in this order: winsock2.h must come before windows.h (cpp-httplib needs
// winsock2, and windows.h would otherwise pull in the old winsock.h). NOMINMAX keeps std::min/max usable.
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00     // Windows 10: cpp-httplib refuses anything older
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#endif

#include "VectorworksSDK.h"

#include <string>
#include <vector>
