// button_debounce_demo.c
// Simulate a noisy button and debounce it using a simple state machine.
//
// We generate a fake "raw button" signal with bounces and pass it
// into debounce logic to get a clean pressed/released event.

#include <stdio.h>
#include <stdint.h>

typedef enum {
    BTN_STATE_RELEASED = 0,
    BTN_STATE_BOUNCING,
    BTN_STATE_PRESSED
} ButtonState;

typedef struct {
    ButtonState state;
    uint8_t     stable_level;   // last stable physical level (0 or 1)
    uint8_t     counter;        // debounce counter
    uint8_t     threshold;      // how many consecutive samples to confirm
} Debounce;

void debounce_init(Debounce *d, uint8_t initial_level, uint8_t threshold)
{
    d->state         = initial_level ? BTN_STATE_PRESSED : BTN_STATE_RELEASED;
    d->stable_level  = initial_level;
    d->counter       = 0;
    d->threshold     = threshold;
}

// Returns 1 when a "clean" rising edge (press) is detected, else 0
int debounce_update(Debounce *d, uint8_t raw_level)
{
    int event_press = 0;

    if (raw_level == d->stable_level) {
        // Same as last stable, reset counter
        d->counter = 0;
        if (raw_level == 0) {
            d->state = BTN_STATE_RELEASED;
        } else {
            d->state = BTN_STATE_PRESSED;
        }
    } else {
        // Different from stable, maybe bouncing, count samples
        d->counter++;
        d->state = BTN_STATE_BOUNCING;

        if (d->counter >= d->threshold) {
            // Accept new stable level
            d->stable_level = raw_level;
            d->counter = 0;

            if (raw_level == 1) {
                // detected stable press
                event_press = 1;
            }
        }
    }

    return event_press;
}

int main(void)
{
    // 0 = not pressed, 1 = pressed
    // Simulated noisy signal: bounce up and down around the actual press
    uint8_t raw_signal[] = {
        // idle
        0,0,0,0,
        // press with bounce
        1,0,1,1,0,1,1,1,
        // hold pressed
        1,1,1,1,1,1,
        // release with bounce
        0,1,0,0,1,0,0,0,
        // idle
        0,0,0
    };
    size_t n = sizeof(raw_signal) / sizeof(raw_signal[0]);

    Debounce db;
    debounce_init(&db, 0, 3);  // need 3 consecutive samples to switch

    printf("idx  raw  state          stable  event\n");
    printf("----------------------------------------\n");

    for (size_t i = 0; i < n; i++) {
        uint8_t raw = raw_signal[i];
        int event = debounce_update(&db, raw);

        const char *state_str = "";
        switch (db.state) {
            case BTN_STATE_RELEASED: state_str = "RELEASED"; break;
            case BTN_STATE_BOUNCING: state_str = "BOUNCING"; break;
            case BTN_STATE_PRESSED:  state_str = "PRESSED "; break;
        }

        printf("%3zu   %u    %-9s    %u       %s\n",
               i, raw, state_str, db.stable_level,
               event ? "<PRESS>" : "");

    }

    return 0;
}
