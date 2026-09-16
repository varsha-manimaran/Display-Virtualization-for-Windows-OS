// pch.h: This is a precompiled header file.
// Files listed below are compiled only once, improving build performance for future builds.
// This also affects IntelliSense performance, including code completion and many code browsing features.
// However, files listed here are ALL re-compiled if any one of them is updated between builds.
// Do not add files here that you will be updating frequently as this negates the performance advantage.

#ifndef PCH_H
#define PCH_H

// add headers that you want to pre-compile here
#include "framework.h"
#include <vector>

/* INTELVIRTDISPLAYENABLER Error Codes */
#define INTELVIRTDISPLAYENABLER_SUCCESS 0
#define INTELVIRTDISPLAYENABLER_FAILURE -1

#define HOTPLUG_EVENT L"Global\\HOTPLUG_EVENT"
#define DVE_EVENT L"Global\\DVE_EVENT"
#define DISP_INFO L"Global\\DISP_INFO"
#define DISP_INFO_MUTEX L"Global\\DISP_INFO_MUTEX"
#define DELAY_TIME 50

// Must match IntelVirtDisplayKMD\Public.h and IntelVirtDisplayUMD\IntelVirtDisplay\Driver.h exactly.
#define MAX_SCAN_OUT 4

int intelvirtdisplayenabler_init();

// target resolution the UMD wants applied as the active Windows mode
// for a given connector. Layout must exactly match disp_info in Driver.h.
struct disp_target_resolution
{
	UINT32 width;
	UINT32 height;
	DWORD refresh_rate;
	BOOL enabled;
	BOOL pending;
};

struct disp_info
{
	int disp_count;
	disp_target_resolution target_resolution[MAX_SCAN_OUT];
};

int GetDisplayCount(disp_info *pdinfo);
int IsSystemLocked();
UINT ApplyTargetResolutions(const disp_info *pdinfo, std::vector<DISPLAYCONFIG_PATH_INFO> &path_list,
							std::vector<DISPLAYCONFIG_MODE_INFO> &mode_list);
int ClearPendingResolutions(UINT updated_connector_mask);
#endif // PCH_H