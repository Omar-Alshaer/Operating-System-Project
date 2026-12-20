#ifndef RACE_H
#define RACE_H

#include <pthread.h>
#include <semaphore.h>

#define MAX_CARS 6
#define FINISH_LINE 100
#define MAX_CYCLES 200     // stop the race if it takes too long
#define STEP_TIME 100000   // 100 ms for every step

// car status
#define WAITING 0
#define RUNNING 1
#define FINISHED 2
#define BLOCKED 3

// weather
#define CLEAR 0
#define RAIN 1
#define FOG 2

struct Car {
    int id;
    char name[10];
    int speed;         // units the car moves in one step
    int position;
    int status;
    int turns;         // number of turns the car got
    int place;         // finishing place (0 = not finished)
    int boost;         // steps left with boost
    int broken;        // 1 = car loses its next turn
    int last_weather;  // last weather the car knows about
    sem_t my_turn;     // scheduler posts it to start the car's turn
};

// shared data (in main.c)
extern struct Car cars[MAX_CARS];
extern int num_cars;
extern int quantum;
extern int bonus;
extern int current_car;
extern int race_over;
extern int finished;
extern int weather;
extern int wrong_moves;

extern pthread_mutex_t lock;
extern sem_t turn_done;

void *car_thread(void *arg);
void *weather_thread(void *arg);
char *weather_name(int w);
char *status_name(int s);
void print_config();
void print_track();
void print_results();

#endif



// Omar Reda Elshaer - 24100592
