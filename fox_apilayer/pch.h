// pch.h - Precompiled header for fox_apilayer
#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>
#include <unknwn.h>
#include <string>
#include <vector>
#include <map>
#include <mutex>
#include <memory>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <cstdio>
#include <cstdarg>
#include <ctime>

// OpenXR headers
#define XR_USE_PLATFORM_WIN32
#include <openxr/openxr.h>
#include <openxr/openxr_platform.h>

// Loader interfaces
#include <loader_interfaces.h>
