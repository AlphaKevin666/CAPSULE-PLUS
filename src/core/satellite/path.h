// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The RadioFoundry Authors
// Copyright (c) 2026 Capsule+ (W5ADH) (changes)
#ifndef SATELLITE_PATH_H
#define SATELLITE_PATH_H

#include <stdbool.h>
#include <stdint.h>

#define SATELLITE_PASS_PATH_POINTS 16u

typedef struct {
	uint16_t points[SATELLITE_PASS_PATH_POINTS];
	uint16_t azimuth_deg;
	uint8_t count;
} satellite_path_view_t;

static inline uint16_t satellite_path_pack(uint16_t azimuth_deg, uint8_t elevation_deg)
{
	return (uint16_t)((azimuth_deg << 7) | elevation_deg);
}

static inline uint16_t satellite_path_azimuth(uint16_t point)
{
	return point >> 7;
}

static inline uint8_t satellite_path_elevation(uint16_t point)
{
	return (uint8_t)(point & 0x7fu);
}

// Capsule+: the satellite's ground track (tenths of a degree), SATELLITE_GROUND_STEP_S apart with the present in the
// middle (now); the point under the satellite, its height, and the observer
#define SATELLITE_GROUND_POINTS 31u
#define SATELLITE_GROUND_STEP_S 180
typedef struct {
	int16_t lat[SATELLITE_GROUND_POINTS], lon[SATELLITE_GROUND_POINTS];
	uint8_t count, now;
	int16_t sat_lat, sat_lon;
	uint32_t alt_m;
	int32_t obs_lat_e7, obs_lon_e7;
	bool valid;
} satellite_ground_view_t;

#endif