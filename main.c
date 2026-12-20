#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "race.h"

// shared data
struct Car cars[MAX_CARS];
int num_cars;
int quantum;
int bonus = 1;   // weather, obstacles and boosts (0 = simple race)
int current_car = -1;
int race_over = 0;
int finished = 0;
int weather = CLEAR;
int wrong_moves = 0;

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
sem_t turn_done;

char *names[MAX_CARS] = {"Red", "Blue", "Green", "Yellow", "Purple", "Cyan"};
int speeds[MAX_CARS] = {5, 3, 4, 2, 3, 4};

int main(int argc, char *argv[]) {
    pthread_t threads[MAX_CARS];
    pthread_t weather_tid;

    srand(time(NULL));

    // input: ./race <quantum> <cars> [0]  or ask the user
    if (argc == 3 || argc == 4) {
        quantum = atoi(argv[1]);
        num_cars = atoi(argv[2]);
        if (argc == 4)
            bonus = atoi(argv[3]);
    } else {
        printf("Enter time quantum (steps per turn, 1 to 10): ");
        scanf("%d", &quantum);
        printf("Enter number of cars (3 to 6): ");
        scanf("%d", &num_cars);
        printf("\n");
    }

    if (quantum < 1 || quantum > 10 || num_cars < 3 || num_cars > MAX_CARS) {
        printf("Wrong input. Quantum must be 1 to 10 and cars must be 3 to 6\n");
        printf("Usage: ./race <quantum> <cars> [0 = simple race]\n");
        return 1;
    }

    // set up the cars
    for (int i = 0; i < num_cars; i++) {
        cars[i].id = i;
        strcpy(cars[i].name, names[i]);
        cars[i].speed = speeds[i];
        cars[i].position = 0;
        cars[i].status = WAITING;
        cars[i].turns = 0;
        cars[i].place = 0;
        cars[i].boost = 0;
        cars[i].broken = 0;
        cars[i].last_weather = CLEAR;
        sem_init(&cars[i].my_turn, 0, 0);
    }
    sem_init(&turn_done, 0, 0);

    print_config();

    // one thread for every car
    for (int i = 0; i < num_cars; i++)
        pthread_create(&threads[i], NULL, car_thread, &cars[i]);
    if (bonus)
        pthread_create(&weather_tid, NULL, weather_thread, NULL);

    // main thread = Round Robin scheduler
    int cycle = 1;
    int next = 0;
    while (finished < num_cars && cycle <= MAX_CYCLES) {
        if (next == 0)
            printf("================== Cycle %d ==================\n", cycle);

        pthread_mutex_lock(&lock);
        if (cars[next].status == FINISHED) {
            printf("Scheduler: %s already finished, skip it\n", cars[next].name);
            pthread_mutex_unlock(&lock);
        } else {
            current_car = next;
            cars[next].status = RUNNING;
            printf("Scheduler: turn of %s (quantum = %d steps)\n", cars[next].name, quantum);
            pthread_mutex_unlock(&lock);

            sem_post(&cars[next].my_turn);   // start the turn
            sem_wait(&turn_done);            // wait for the car to finish its turn

            pthread_mutex_lock(&lock);
            current_car = -1;
            print_track();
            pthread_mutex_unlock(&lock);
        }

        next = (next + 1) % num_cars;
        if (next == 0)
            cycle++;
    }

    // the race can end in the middle of a cycle, count that cycle too
    if (next != 0)
        cycle++;

    pthread_mutex_lock(&lock);
    race_over = 1;
    pthread_mutex_unlock(&lock);

    if (finished == num_cars)
        printf("All cars finished. Race over after %d cycles\n", cycle - 1);
    else
        printf("Race stopped after %d cycles\n", MAX_CYCLES);

    // wake up the cars that did not finish so they can exit
    for (int i = 0; i < num_cars; i++) {
        if (cars[i].status != FINISHED)
            sem_post(&cars[i].my_turn);
    }

    for (int i = 0; i < num_cars; i++) {
        pthread_join(threads[i], NULL);
        printf("%s thread joined\n", cars[i].name);
    }
    if (bonus) {
        pthread_join(weather_tid, NULL);
        printf("Weather thread joined\n");
    }

    printf("\n");
    print_results();
    printf("Moves outside the car's own turn: %d\n", wrong_moves);

    for (int i = 0; i < num_cars; i++)
        sem_destroy(&cars[i].my_turn);
    sem_destroy(&turn_done);
    pthread_mutex_destroy(&lock);
    printf("All threads joined and everything is cleaned up\n");

    return 0;
}



// Omar Reda Elshaer - 24100592
