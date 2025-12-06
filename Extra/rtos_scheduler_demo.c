// rtos_scheduler_demo.c
// Simple cooperative "RTOS-style" scheduler using periodic tasks.
//
// Compile:
//   gcc rtos_scheduler_demo.c -o rtos_scheduler_demo
// Run:
//   ./rtos_scheduler_demo

#include <stdio.h>
#include <stdint.h>

typedef void (*TaskFunc)(void);

typedef struct {
    const char *name;
    TaskFunc    func;
    uint32_t    period_ticks;  // how often to run (in ticks)
    uint32_t    next_run_tick; // next tick when task should run
} Task;

#define NUM_TASKS 3

static uint32_t g_tick = 0;

// Example tasks
void task_heartbeat(void)
{
    printf("[tick %2u] HEARTBEAT\n", g_tick);
}

void task_read_sensors(void)
{
    printf("[tick %2u] READ_SENSORS\n", g_tick);
}

void task_comm(void)
{
    printf("[tick %2u] COMM_TX_RX\n", g_tick);
}

int main(void)
{
    Task tasks[NUM_TASKS] = {
        { "heartbeat",    task_heartbeat,   5, 0 },  // every 5 ticks
        { "read_sensors", task_read_sensors,7, 0 },  // every 7 ticks
        { "comm",         task_comm,        3, 0 },  // every 3 ticks
    };

    printf("Starting simple RTOS-style scheduler simulation...\n\n");

    // Simulate 30 ticks
    for (g_tick = 0; g_tick < 30; g_tick++) {

        // "Scheduler loop": check each task
        for (int i = 0; i < NUM_TASKS; i++) {
            Task *t = &tasks[i];

            if (g_tick >= t->next_run_tick) {
                t->func();  // run task
                t->next_run_tick += t->period_ticks;
            }
        }

        // In a real RTOS this might block until a hardware tick interrupt
        // Here we just loop, no delay.
    }

    return 0;
}
