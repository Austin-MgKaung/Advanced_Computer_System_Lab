// watchdog_sim_demo.c
// Simulate a watchdog timer that must be "kicked" regularly.
//
// Compile:
//   gcc watchdog_sim_demo.c -o watchdog_sim_demo
// Run:
//   ./watchdog_sim_demo

#include <stdio.h>
#include <stdint.h>

#define WDT_RELOAD 5  // how many ticks until watchdog expires

static uint32_t g_tick = 0;
static int      g_system_reset_count = 0;
static int      g_watchdog_counter   = WDT_RELOAD;

// "Kick" the watchdog (like feeding the dog)
void watchdog_kick(void)
{
    g_watchdog_counter = WDT_RELOAD;
}

// Simulate watchdog tick
void watchdog_tick(void)
{
    if (g_watchdog_counter > 0) {
        g_watchdog_counter--;
    } else {
        // Watchdog expired → system reset
        g_system_reset_count++;
        printf("[tick %2u] WATCHDOG RESET! (total resets: %d)\n",
               g_tick, g_system_reset_count);
        // Re-initialise system
        g_watchdog_counter = WDT_RELOAD;
    }
}

// "Application task" that sometimes forgets to kick the watchdog
void application_step(int phase)
{
    if (phase == 0) {
        // Good behaviour: kicks regularly
        printf("[tick %2u] app: running, kicking watchdog\n", g_tick);
        watchdog_kick();
    } else {
        // Bad behaviour: gets stuck and doesn't kick
        printf("[tick %2u] app: STUCK (not kicking watchdog)\n", g_tick);
    }
}

int main(void)
{
    printf("Watchdog simulation...\n\n");

    // Phase 0: good for 15 ticks
    for (g_tick = 0; g_tick < 15; g_tick++) {
        application_step(0);
        watchdog_tick();
    }

    printf("\n--- Now app becomes stuck and stops kicking watchdog ---\n\n");

    // Phase 1: stuck for 15 ticks
    for (; g_tick < 30; g_tick++) {
        application_step(1);
        watchdog_tick();
    }

    printf("\nSimulation finished. Total watchdog resets: %d\n",
           g_system_reset_count);

    return 0;
}
