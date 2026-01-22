// Template, 2024 IGAD Edition
// Get the latest version from: https://github.com/jbikker/tmpl8
// IGAD/NHTV/BUAS/UU - Jacco Bikker - 2006-2024

// common.h is to be included in host and device code and stores
// global settings and defines.

#pragma once

// default screen resolution
#define SCRWIDTH	1024
#define SCRHEIGHT	920

//#define FULLSCREEN // Enable full screen

// constants
#define PI			3.14159265358979323846264f
#define INVPI		0.31830988618379067153777f
#define INV2PI		0.15915494309189533576888f
#define TWOPI		6.28318530717958647692528f
#define SQRT_PI_INV	0.56418958355f
#define LARGE_FLOAT	1e34f

// game constants
#define TOTAL_LEVELS 5
#define TILEMAP_SIZE 30
#define TILE_SIZE 8
#define UPSCALE 3
#define MAX_AIS 16

// debug macro
#ifdef _DEBUG
#define DEBUG_CALL(x) x	// Define with x function call if Debug
#else
#define DEBUG_CALL(x)	// Define with nothing if Release
#endif