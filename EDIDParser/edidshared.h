/*===========================================================================
; edidshared.h
;----------------------------------------------------------------------------
; Copyright (C) 2021 Intel Corporation
; SPDX-License-Identifier: MIT
;--------------------------------------------------------------------------*/

#ifndef __EDID_SHARED_H__
#define __EDID_SHARED_H__

#define OUTPUT_MODELIST_SIZE 32
#define OUTPUT_MODE_INDEX_INVALID ((unsigned int)-1)

#define DISPLAY_MIN_WIDTH 640
#define DISPLAY_MIN_HEIGHT 480
#define DISPLAY_MAX_WIDTH 3840
#define DISPLAY_MAX_HEIGHT 2160

static inline unsigned int clamp_display_width(unsigned int width)
{
	return width < DISPLAY_MIN_WIDTH ? DISPLAY_MIN_WIDTH :
		(width > DISPLAY_MAX_WIDTH ? DISPLAY_MAX_WIDTH : width);
}

static inline unsigned int clamp_display_height(unsigned int height)
{
	return height < DISPLAY_MIN_HEIGHT ? DISPLAY_MIN_HEIGHT :
		(height > DISPLAY_MAX_HEIGHT ? DISPLAY_MAX_HEIGHT : height);
}

struct edid_qemu_modes
{
	unsigned int width;
	unsigned int height;
	double refresh_rate;
};

struct output_modelist
{
	struct edid_qemu_modes modelist[OUTPUT_MODELIST_SIZE];
	unsigned int modelist_size;
	unsigned int preferred_mode_index;
};

static inline void clamp_preferred_display_mode(struct output_modelist *modes)
{
	unsigned int preferred = modes->preferred_mode_index;
	if (preferred < modes->modelist_size && preferred < OUTPUT_MODELIST_SIZE) {
		modes->modelist[preferred].width = clamp_display_width(modes->modelist[preferred].width);
		modes->modelist[preferred].height = clamp_display_height(modes->modelist[preferred].height);
	}
}

#ifdef __cplusplus
extern "C" {
#endif
int parse_edid_data(unsigned char *, struct output_modelist *);
#ifdef __cplusplus
}
#endif

#endif //__EDID_SHARED_H__
