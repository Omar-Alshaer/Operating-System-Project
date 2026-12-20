#include <stdio.h>
#include "race.h"

char *colors[MAX_CARS] = {"\033[31m", "\033[34m", "\033[32m", "\033[33m", "\033[35m", "\033[36m"};

char *status_name(int s) {
    if (s == RUNNING)
        return "RUNNING";
    if (s == FINISHED)
        return "FINISHED";
    if (s == BLOCKED)
        return "BLOCKED";
    return "WAITING";
}

void print_config() {
    printf("=========== Round Robin Racing Game ===========\n");
    printf("Finish line    : %d units\n", FINISH_LINE);
    printf("Time quantum   : %d steps (1 step = %d ms)\n", quantum, STEP_TIME / 1000);
    printf("Number of cars : %d\n", num_cars);
    if (bonus)
        printf("Weather and obstacles : ON\n");
    else
        printf("Weather and obstacles : OFF (simple race)\n");
    printf("\n  ID   Car      Speed   Position\n");
    for (int i = 0; i < num_cars; i++)
        printf("  %d    %-8s %d       %d\n", cars[i].id, cars[i].name, cars[i].speed, cars[i].position);
    printf("===============================================\n\n");
}

// track is 50 chars, every char is 2 units
void print_track() {
    if (bonus)
        printf("   Weather: %s   (+ is a boost zone)\n", weather_name(weather));

    printf("            |");
    for (int i = 0; i < 50; i++) {
        int pos = i * 2;
        if (bonus && ((pos >= 30 && pos < 40) || (pos >= 65 && pos < 75)))
            printf("+");
        else
            printf(".");
    }
    printf("| FINISH\n");

    for (int i = 0; i < num_cars; i++) {
        int cell = cars[i].position / 2;
        if (cell > 49)
            cell = 49;

        printf("%s   %-8s |", colors[i], cars[i].name);
        for (int j = 0; j < 50; j++) {
            if (j < cell)
                printf("=");
            else if (j == cell)
                printf("%c", cars[i].name[0]);
            else
                printf(" ");
        }
        printf("| %3d  %s\033[0m\n", cars[i].position, status_name(cars[i].status));
    }
    printf("\n");
}

void print_results() {
    printf("================ Final Results ================\n");
    printf("  Place   Car      Position   Turns\n");
    for (int p = 1; p <= num_cars; p++) {
        for (int i = 0; i < num_cars; i++) {
            if (cars[i].place == p)
                printf("  %d       %-8s %-10d %d\n", p, cars[i].name, cars[i].position, cars[i].turns);
        }
    }
    for (int i = 0; i < num_cars; i++) {
        if (cars[i].place == 0)
            printf("  DNF     %-8s %-10d %d\n", cars[i].name, cars[i].position, cars[i].turns);
    }
    printf("===============================================\n");
}



// Omar Reda Elshaer - 24100592
