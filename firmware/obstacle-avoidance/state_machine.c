#include "state_machine.h"
#include <string.h>

#ifdef ARDUINO
#include <Arduino.h>
#define GET_TIME_MS() millis()
#else
#include <time.h>
#define GET_TIME_MS() (clock() * 1000 / CLOCKS_PER_SEC)
#endif

/**
 * State Transition Logic:
 *
 * IDLE --[START]--> MOVING
 * MOVING --[OBSTACLE_DETECTED]--> AVOIDING
 * AVOIDING --[OBSTACLE_CLEAR]--> MOVING
 * MOVING --[EMERGENCY_STOP]--> STOPPED
 * STOPPED --[RESUME]--> MOVING
 * ANY --[SENSOR_ERROR]--> ERROR
 * ERROR --[RESUME]--> IDLE
 */

static void state_machine_change_state(StateMachine* machine, SystemState new_state) {
    if (!machine || machine->current_state == new_state) return;

    machine->previous_state = machine->current_state;
    machine->current_state = new_state;
    machine->state_entry_time_ms = GET_TIME_MS();
    machine->error_count = 0;
}

static void state_machine_on_idle_enter(StateMachine* machine) {
    if (!machine || !machine->obstacle_system) return;
    if (machine->obstacle_system->motor_controller) {
        motor_stop(machine->obstacle_system->motor_controller);
    }
}

static void state_machine_on_moving_enter(StateMachine* machine) {
    if (!machine || !machine->obstacle_system) return;
    if (machine->obstacle_system->motor_controller) {
        motor_move(machine->obstacle_system->motor_controller,
                  MOTOR_FORWARD,
                  machine->obstacle_system->movement_speed);
    }
}

static void state_machine_on_avoiding_enter(StateMachine* machine) {
    if (!machine || !machine->obstacle_system) return;
    obstacle_system_avoid(machine->obstacle_system);
}

static void state_machine_on_stopped_enter(StateMachine* machine) {
    if (!machine || !machine->obstacle_system) return;
    if (machine->obstacle_system->motor_controller) {
        motor_stop(machine->obstacle_system->motor_controller);
    }
}

static void state_machine_on_error_enter(StateMachine* machine) {
    if (!machine || !machine->obstacle_system) return;
    if (machine->obstacle_system->motor_controller) {
        motor_stop(machine->obstacle_system->motor_controller);
    }
}

void state_machine_init(StateMachine* machine, ObstacleAvoidanceSystem* obstacle_system) {
    if (!machine) return;

    machine->current_state = STATE_IDLE;
    machine->previous_state = STATE_IDLE;
    machine->obstacle_system = obstacle_system;
    machine->state_entry_time_ms = GET_TIME_MS();
    machine->state_duration_ms = 0;
    machine->is_active = false;
    machine->error_count = 0;
    machine->last_event_ms = GET_TIME_MS();

    state_machine_on_idle_enter(machine);
}

void state_machine_process_event(StateMachine* machine, SystemEvent event) {
    if (!machine) return;

    machine->last_event_ms = GET_TIME_MS();

    switch (machine->current_state) {
        case STATE_IDLE:
            if (event == EVENT_START) {
                state_machine_change_state(machine, STATE_MOVING);
                state_machine_on_moving_enter(machine);
                machine->is_active = true;
            }
            break;

        case STATE_MOVING:
            if (event == EVENT_OBSTACLE_DETECTED) {
                state_machine_change_state(machine, STATE_AVOIDING);
                state_machine_on_avoiding_enter(machine);
            } else if (event == EVENT_EMERGENCY_STOP) {
                state_machine_change_state(machine, STATE_STOPPED);
                state_machine_on_stopped_enter(machine);
            } else if (event == EVENT_SENSOR_ERROR) {
                state_machine_change_state(machine, STATE_ERROR);
                state_machine_on_error_enter(machine);
                machine->error_count++;
            }
            break;

        case STATE_AVOIDING:
            if (event == EVENT_OBSTACLE_CLEAR) {
                state_machine_change_state(machine, STATE_MOVING);
                state_machine_on_moving_enter(machine);
            } else if (event == EVENT_EMERGENCY_STOP) {
                state_machine_change_state(machine, STATE_STOPPED);
                state_machine_on_stopped_enter(machine);
            } else if (event == EVENT_SENSOR_ERROR) {
                state_machine_change_state(machine, STATE_ERROR);
                state_machine_on_error_enter(machine);
                machine->error_count++;
            }
            break;

        case STATE_REVERSING:
            if (event == EVENT_OBSTACLE_CLEAR) {
                state_machine_change_state(machine, STATE_MOVING);
                state_machine_on_moving_enter(machine);
            } else if (event == EVENT_EMERGENCY_STOP) {
                state_machine_change_state(machine, STATE_STOPPED);
                state_machine_on_stopped_enter(machine);
            }
            break;

        case STATE_STOPPED:
            if (event == EVENT_RESUME) {
                state_machine_change_state(machine, STATE_MOVING);
                state_machine_on_moving_enter(machine);
            } else if (event == EVENT_START) {
                state_machine_change_state(machine, STATE_MOVING);
                state_machine_on_moving_enter(machine);
                machine->is_active = true;
            }
            break;

        case STATE_ERROR:
            if (event == EVENT_RESUME) {
                state_machine_change_state(machine, STATE_IDLE);
                state_machine_on_idle_enter(machine);
                machine->is_active = false;
            }
            break;

        case STATE_TURNING:
            if (event == EVENT_OBSTACLE_CLEAR) {
                state_machine_change_state(machine, STATE_MOVING);
                state_machine_on_moving_enter(machine);
            }
            break;

        default:
            break;
    }
}

void state_machine_update(StateMachine* machine) {
    if (!machine || !machine->obstacle_system) return;

    uint32_t current_time = GET_TIME_MS();
    machine->state_duration_ms = current_time - machine->state_entry_time_ms;

    // Update sensor readings
    obstacle_system_update(machine->obstacle_system);

    // State-specific logic
    switch (machine->current_state) {
        case STATE_IDLE:
            // In idle, do nothing
            break;

        case STATE_MOVING:
            // Check for obstacles while moving
            if (machine->obstacle_system->obstacle_data.detected_obstacle != OBSTACLE_NONE) {
                state_machine_process_event(machine, EVENT_OBSTACLE_DETECTED);
            }
            break;

        case STATE_AVOIDING:
            // Re-evaluate path while avoiding
            obstacle_system_avoid(machine->obstacle_system);

            // Check if obstacle is cleared
            if (obstacle_system_is_path_safe(machine->obstacle_system)) {
                state_machine_process_event(machine, EVENT_OBSTACLE_CLEAR);
            }

            // Timeout protection: exit avoidance after 5 seconds
            if (machine->state_duration_ms > 5000) {
                state_machine_process_event(machine, EVENT_OBSTACLE_CLEAR);
            }
            break;

        case STATE_STOPPED:
            // Emergency stop - wait for resume signal
            break;

        case STATE_ERROR:
            // In error state - wait for reset
            // Could implement automatic recovery here
            if (machine->state_duration_ms > 3000) {
                // Auto-recovery after 3 seconds
                state_machine_process_event(machine, EVENT_RESUME);
            }
            break;

        case STATE_REVERSING:
            // Time-limited reverse movement (handled in motor control)
            break;

        case STATE_TURNING:
            // Time-limited turning (handled in motor control)
            break;

        default:
            break;
    }
}

SystemState state_machine_get_state(StateMachine* machine) {
    if (!machine) return STATE_IDLE;
    return machine->current_state;
}

SystemState state_machine_get_previous_state(StateMachine* machine) {
    if (!machine) return STATE_IDLE;
    return machine->previous_state;
}

void state_machine_start(StateMachine* machine) {
    if (!machine) return;
    state_machine_process_event(machine, EVENT_START);
}

void state_machine_stop(StateMachine* machine) {
    if (!machine) return;
    state_machine_process_event(machine, EVENT_EMERGENCY_STOP);
}

bool state_machine_is_moving(StateMachine* machine) {
    if (!machine) return false;
    return (machine->current_state == STATE_MOVING ||
            machine->current_state == STATE_AVOIDING);
}

uint32_t state_machine_get_state_duration(StateMachine* machine) {
    if (!machine) return 0;
    return machine->state_duration_ms;
}

const char* state_machine_get_state_name(SystemState state) {
    switch (state) {
        case STATE_IDLE:      return "IDLE";
        case STATE_MOVING:    return "MOVING";
        case STATE_AVOIDING:  return "AVOIDING";
        case STATE_TURNING:   return "TURNING";
        case STATE_REVERSING: return "REVERSING";
        case STATE_ERROR:     return "ERROR";
        case STATE_STOPPED:   return "STOPPED";
        default:              return "UNKNOWN";
    }
}

const char* state_machine_get_event_name(SystemEvent event) {
    switch (event) {
        case EVENT_START:              return "START";
        case EVENT_OBSTACLE_DETECTED:  return "OBSTACLE_DETECTED";
        case EVENT_OBSTACLE_CLEAR:     return "OBSTACLE_CLEAR";
        case EVENT_GOAL_REACHED:       return "GOAL_REACHED";
        case EVENT_EMERGENCY_STOP:     return "EMERGENCY_STOP";
        case EVENT_SENSOR_ERROR:       return "SENSOR_ERROR";
        case EVENT_RESUME:             return "RESUME";
        default:                       return "UNKNOWN";
    }
}

void state_machine_reset(StateMachine* machine) {
    if (!machine) return;

    machine->current_state = STATE_IDLE;
    machine->previous_state = STATE_IDLE;
    machine->state_entry_time_ms = GET_TIME_MS();
    machine->state_duration_ms = 0;
    machine->is_active = false;
    machine->error_count = 0;

    if (machine->obstacle_system) {
        obstacle_system_reset(machine->obstacle_system);
    }

    state_machine_on_idle_enter(machine);
}
