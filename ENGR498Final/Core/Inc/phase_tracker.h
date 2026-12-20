/*
 * phase_tracker.h
 *
 *  Created on: Dec 9, 2026
 *      Author: funkg
 */

#ifndef INC_PHASE_TRACKER_H_
#define INC_PHASE_TRACKER_H_

#include <stdbool.h>

typedef struct
{
	float i_offset;
	float q_offset; // DC offset of phase

	float previous_i;
	float previous_q; // store previous phase to measure difference from current

	float unwrapped_phase_rad; // store accumulated phase change
	float displacement_mm; // store calculated displacement in mm

	bool initialized;

} PhaseTracker;

void PhaseTracker_init(PhaseTracker *tracker,
		float i_offset,
		float q_offset); // init function

void PhaseTracker_reset(PhaseTracker *tracker); // reset function

float PhaseTracker_process(PhaseTracker *tracker,
		float current_i,
		float current_q);

#endif /* INC_PHASE_TRACKER_H_ */
