/*
 * phase_tracker.c
 *
 *  Created on: Dec 9, 2026
 *      Author: funkg
 */

#include <math.h>
#include "phase_tracker.h"

#define PI_F 3.14159265359f
#define RADAR_WAVELENGTH_MM 12.4f
#define MIN_IQ_MAG_SQUARED 0.0001f

void PhaseTracker_init(PhaseTracker *tracker,
		float i_offset,
		float q_offset) // clears all values to reset state, saves calibration values
{
	tracker->i_offset = i_offset;
	tracker->q_offset = q_offset; //store calibration offsets

	tracker->previous_i = 0.0f;
	tracker->previous_q = 0.0f; //clears previous IQ values

	tracker->unwrapped_phase_rad = 0.0f; //clears accumulated phase
	tracker->displacement_mm = 0.0f; //clears displacement

	tracker->initialized = false; //sets 'initialized' to false
}

void PhaseTracker_reset(PhaseTracker *tracker) // clears all values to reset state
{
	tracker->previous_i = 0.0f;
	tracker->previous_q = 0.0f; //clears previous IQ values

	tracker->unwrapped_phase_rad = 0.0f; //clears accumulated phase
	tracker->displacement_mm = 0.0f; //clears displacement

	tracker->initialized = false; //sets 'initialized' to false
}

float PhaseTracker_process(PhaseTracker *tracker, float current_i, float current_q)
//calculates displacement in mm using IQ values
{
	current_i -= tracker->i_offset;
	current_q -= tracker->q_offset;
	//set IQ values equal to current IQ minus IQ offsets

	float magnitude_squared = current_i * current_i + current_q * current_q;
	//calculate IQ magnitude squared

	if (magnitude_squared < MIN_IQ_MAG_SQUARED){
		return tracker->displacement_mm;
	}

	if (!tracker->initialized) {
		tracker->previous_i = current_i;
		tracker->previous_q = current_q;
		tracker->initialized = true;

		return tracker->displacement_mm;
	}

	float cross =
		tracker->previous_i * current_q - tracker->previous_q * current_i;
		//calculate cross product between past and current IQ vectors
		//sign will tell us direction of rotation:
		// + is CCW
		// - is CW
		// 0 is no rotation
	float dot =
		tracker->previous_i * current_i + tracker->previous_q * current_q;
		//calculate dot product of between past and current IQ vectors
		//sign tells us how aligned past and current vectors are:
		// + is under pi/2 difference (roughly aligned)
		// - is over pi/2 difference (roughly opposite)
		// 0 is perpendicular (pi/2 difference)
	float phase_change_rad = atan2f(cross, dot);
	//calculates angle between past and current vectors, which will eventually tell us displacement

	tracker->unwrapped_phase_rad += phase_change_rad;

	tracker->displacement_mm = (RADAR_WAVELENGTH_MM / (4.0f * PI_F)) * tracker->unwrapped_phase_rad;
	//calculate displacement using unwrapped phase

	tracker->previous_i = current_i;
	tracker->previous_q = current_q;
	//set current IQ values as previous

	return tracker->displacement_mm;
}

