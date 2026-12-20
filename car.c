#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "race.h"

int is_boost_zone(int pos) {
    if (pos >= 30 && pos < 40)
        return 1;
    if (pos >= 65 && pos < 75)
        return 1;
    return 0;
}

// how many units the car moves in one step
int get_move(struct Car *car) {
    int move = car->speed;

    if (bonus == 0)
        return move;

    if (weather == RAIN)
        move = move - 1;
    if (weather == FOG)
        move = move - 2;

    if (car->boost > 0) {
        move = move + 2;
        car->boost--;
    }

    // random obstacle
    if (rand() % 100 < 10) {
        move = move / 2;
        printf("   %s hit an obstacle and slowed down\n", car->name);
    }

    if (move < 1)
        move = 1;
    return move;
}

void *car_thread(void *arg) {
    struct Car *car = (struct Car *) arg;

    while (1) {
        // sleep here until the scheduler gives us the turn
        sem_wait(&car->my_turn);

        pthread_mutex_lock(&lock);
        if (race_over) {
            pthread_mutex_unlock(&lock);
            break;
        }
        car->turns++;
        int skip = 0;

        if (bonus) {
            if (car->last_weather != weather) {
                car->last_weather = weather;
                printf("   %s knows the weather is now %s\n", car->name, weather_name(weather));
            }

            if (car->broken) {
                car->broken = 0;
                skip = 1;
                printf("   %s is broken and loses this turn\n", car->name);
            } else {
                int r = rand() % 100;
                if (r < 8) {
                    car->broken = 1;
                    printf("   %s had a breakdown, it will lose the next turn\n", car->name);
                } else if (r < 16) {
                    car->boost = 2;
                    printf("   %s got a short boost\n", car->name);
                }
            }
        }
        pthread_mutex_unlock(&lock);

        // move for one quantum (quantum = number of steps)
        for (int step = 0; step < quantum && skip == 0; step++) {
            pthread_mutex_lock(&lock);

            // only the car that has the turn can move
            if (current_car != car->id) {
                wrong_moves++;
                pthread_mutex_unlock(&lock);
                break;
            }

            int old = car->position;
            car->position = car->position + get_move(car);

            if (bonus && !is_boost_zone(old) && is_boost_zone(car->position)) {
                car->boost = 3;
                printf("   %s entered a boost zone\n", car->name);
            }

            if (car->position >= FINISH_LINE) {
                car->position = FINISH_LINE;
                car->status = FINISHED;
                finished++;
                car->place = finished;
                if (finished == 1)
                    printf("\n   *** %s is the WINNER! ***\n\n", car->name);
                else
                    printf("   %s finished in place %d\n", car->name, car->place);
                pthread_mutex_unlock(&lock);
                break;
            }
            pthread_mutex_unlock(&lock);

            usleep(STEP_TIME);
        }

        pthread_mutex_lock(&lock);
        if (car->status == RUNNING) {
            if (car->broken)
                car->status = BLOCKED;
            else
                car->status = WAITING;
        }
        int done = (car->status == FINISHED);
        pthread_mutex_unlock(&lock);

        // give the turn back to the scheduler
        sem_post(&turn_done);

        if (done)
            break;
    }
    return NULL;
}



// Omar Reda Elshaer - 24100592
