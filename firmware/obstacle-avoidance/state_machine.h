#ifndef STATE_MACHINE_H
#define STATE_MACHINE_H

#include "obstacle_detector.h"
#include <stdint.h>
#include <stdbool.h>

/**
 * @file state_machine.h
 * @brief Autonomous Dustbin State Machine
 *
 * Implements a finite state machine for the dustbin's autonomous
 * operation, handling transitions between different states based on
 * obstacle detection and movement status.
 */

typedef enum {
    STATE_IDLE,           // Waiting for commands
    STATE_MOVING,         // Moving forward
    STATE_AVOIDING,       // Avoiding obstacle
    STATE_TURNING,        // Turning to new direction
    STATE_REVERSING,      // Moving backward
    STATE_ERROR,          // System error
    STATE_STOPPED         // Emergency stop
} SystemState;

typedef enum {
    EVENT_START,
    EVENT_OBSTACLE_DETECTED,
    EVENT_OBSTACLE_CLEAR,
    EVENT_GOAL_REACHED,
    EVENT_EMERGENCY_STOP,
    EVENT_SENSOR_ERROR,
    EVENT_RESUME
} SystemEvent;

typedef struct {
    SystemState current_state;
    SystemState previous_state;
    ObstacleAvoidanceSystem* obstacle_system;
    uint32_t state_entry_time_ms;
    uint32_t state_duration_ms;
    bool is_active;
    uint8_t error_count;
    uint32_t last_event_ms;
} StateMachine;

/**
 * Initialize state machine
 * @param machine: Pointer to state machine structure
 * @param obstacle_system: Pointer to obstacle avoidance system
 */
void state_machine_init(StateMachine* machine, ObstacleAvoidanceSystem* obstacle_system);

/**
 * Process state machine with current event
 * @param machine: Pointer to state machine
 * @param event: Event to process
 */
void state_machine_process_event(StateMachine* machine, SystemEvent event);

/**
 * Update state machine (call regularly, e.g., every 50ms)
 * @param machine: Pointer to state machine
 */
void state_machine_update(StateMachine* machine);

/**
 * Get current state
 * @param machine: Pointer to state machine
 * @return Current system state
 */
SystemState state_machine_get_state(StateMachine* machine);

/**
 * Get previous state
 * @param machine: Pointer to state machine
 * @return Previous system state
 */
SystemState state_machine_get_previous_state(StateMachine* machine);

/**
 * Start autonomous movement
 * @param machine: Pointer to state machine
 */
void state_machine_start(StateMachine* machine);

/**
 * Stop autonomous movement
 * @param machine: Pointer to state machine
 */
void state_machine_stop(StateMachine* machine);

/**
 * Check if system is actively moving
 * @param machine: Pointer to state machine
 * @return true if system is in moving state
 */
bool state_machine_is_moving(StateMachine* machine);

/**
 * Get time spent in current state (milliseconds)
 * @param machine: Pointer to state machine
 * @return Time in current state
 */
uint32_t state_machine_get_state_duration(StateMachine* machine);

/**
 * Get string representation of state (for debugging)
 * @param state: State to convert
 * @return String representation
 */
const char* state_machine_get_state_name(SystemState state);

/**
 * Get string representation of event (for debugging)
 * @param event: Event to convert
 * @return String representation
 */
const char* state_machine_get_event_name(SystemEvent event);

/**
 * Reset state machine to initial state
 * @param machine: Pointer to state machine
 */
void state_machine_reset(StateMachine* machine);

#endif // STATE_MACHINE_H
