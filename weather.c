#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "race.h"

char *weather_name(int w) {
    if (w == RAIN)
        return "RAIN";
    if (w == FOG)
        return "FOG";
    return "CLEAR";
}

// changes the weather every 2 seconds
void *weather_thread(void *arg) {
    while (1) {
        sleep(2);

        pthread_mutex_lock(&lock);
        if (race_over) {
            pthread_mutex_unlock(&lock);
            break;
        }
        int w = rand() % 3;
        if (w != weather) {
            weather = w;
            printf("\n   [Weather] the weather changed to %s\n\n", weather_name(weather));
        }
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}



// Omar Reda Elshaer - 24100592
