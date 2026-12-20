# Round Robin Racing Game

**CSE233 Operating Systems Project**

**Name:** Omar Reda Elshaer

**ID:** 24100592

**Alamein International University**

## 1. Introduction

In this project I made a race game in C where every car is a thread. The main
thread works as a Round Robin scheduler. It gives the turn to the cars one by
one in the same order every cycle, each car moves for one time quantum, then it
gives the turn back to the scheduler.

This is an individual project, so there are no other team members.

## 2. How the Program Works

When the program starts, the user enters the time quantum (1 to 10) and the number
of cars (3 to 6). They can also be given as arguments, for example `./race 3 4`.

The finish line is 100 units for all cars. All cars start at position 0 and
every car has a base speed: Red 5, Blue 3, Green 4, Yellow 2, Purple 3 and
Cyan 4. The program prints this configuration before the race starts.

The time quantum is measured in steps. In one step the car moves its speed one
time and then sleeps 100 ms so we can watch the race. So if Red has speed 5 and
the quantum is 3, Red moves 15 units in one turn.

When a car reaches 100 it becomes FINISHED and it does not get any more turns.
The first car that finishes is the winner. After that the race continues until
all cars finish, so at the end we have the full finishing order.

The code is in 4 files and 1 header:

1. `race.h` has the car struct, the constants and the shared variables.
2. `main.c` reads the input, creates the threads and runs the scheduler.
3. `car.c` has the car thread and the movement rule.
4. `weather.c` has the weather thread (bonus).
5. `display.c` prints the configuration, the track and the results.

Each car is saved in a struct like the PCB we used in Lab 7. It has the id,
name, speed, position, status (WAITING, RUNNING, FINISHED or BLOCKED), number of
turns, finishing place and its own semaphore `my_turn`.

## 3. Threads

**Main thread (scheduler):** sets up the race, creates the car threads and the
weather thread, chooses which car runs next, waits until its turn ends and
prints the track. At the end it joins all the threads and prints the results.

**Car threads (one for every car):** each car waits until the scheduler gives it
the turn, moves for one quantum, updates its position and status, then tells
the scheduler that its turn is over. When the car finishes, its thread ends.

**Weather thread (bonus):** every 2 seconds it chooses a random weather (CLEAR,
RAIN or FOG) and saves it in the shared variable `weather`.

## 4. Round Robin Scheduling

The scheduler uses a variable `next` and goes around the cars in a circle with
`next = (next + 1) % num_cars`, the same idea as the Round Robin function in
Lab 7. For every car:

1. If the car is FINISHED, the scheduler prints that it skips it.
2. If not, it sets `current_car` to this car and its status to RUNNING.
3. It calls `sem_post` on the car's semaphore to start its turn.
4. It calls `sem_wait` on `turn_done` and waits until the car ends its turn.
5. It prints the track and goes to the next car.

When `next` goes back to 0 a new cycle starts and the cycle number is printed,
so we can see the order of the turns in the output. The loop stops when all
cars finish. I also added a limit of 200 cycles just in case, if it is reached
the race stops and the cars that did not finish are shown as DNF.

## 5. Shared Variables and Synchronization

These are the shared variables and how each one is protected:

| Variable | Who uses it | Protection |
|---|---|---|
| `cars[i].position` and `cars[i].status` | car thread and scheduler | mutex `lock` |
| `current_car` | scheduler writes it, car checks it | mutex `lock` |
| `finished` and `cars[i].place` | car threads | mutex `lock` |
| `race_over` | scheduler, cars and weather thread | mutex `lock` |
| `weather` | weather thread writes it, cars read it | mutex `lock` |
| `wrong_moves` | car threads | mutex `lock` |

I used one mutex called `lock` like the counter example in Lab 8 and 9. Any
thread that reads or changes the shared data locks it first. The car locks it in
every step before it moves. I also call `rand()` and `printf()` only while
holding the lock, so the output lines do not get mixed.

To signal the start and the end of a turn I used semaphores:

1. Every car has a semaphore `my_turn` that starts at 0. The car thread calls
   `sem_wait` on it, so it sleeps until the scheduler calls `sem_post`.
2. There is one semaphore `turn_done` that starts at 0. The car calls
   `sem_post` on it when the quantum is over, and the scheduler is waiting on it
   with `sem_wait`.

Because of this there is no busy waiting. A car that is not running is blocked
in `sem_wait` and does not use the CPU.

To make sure only the car that has the turn can move, the car checks
`current_car == car->id` before every step. If it is not its turn it does not
move and `wrong_moves` goes up by one. The program prints this number at the end
and it was always 0.

At the end of the race the scheduler sets `race_over = 1`, wakes up any car that
did not finish so it can exit, joins all the car threads and the weather thread,
and then destroys the semaphores and the mutex.

## 6. Bonus Features

The weather, obstacles, boosts and breakdowns are part of the race, so they are
always on. A third argument of 0, like `./race 3 4 0`, gives a simple race without
them, and I used it in the tests to show the plain Round Robin order.

These are the features:

1. **Obstacles:** in every step there is a 10% chance the car hits an obstacle
   and its move is cut in half.
2. **Breakdown:** at the start of a turn there is an 8% chance of a breakdown.
   The car becomes BLOCKED and loses its next turn.
3. **Short boost:** at the start of a turn there is an 8% chance the car gets +2
   for 2 steps.
4. **Boost zones:** from 30 to 39 and from 65 to 74 (shown as `+` on the track).
   A car that enters a zone gets +2 for 3 steps.
5. **Weather:** CLEAR has no effect, RAIN is 1 less per step and FOG is 2 less
   per step. A car always moves at least 1.
6. **Weather thread:** a separate thread changes the weather every 2 seconds.
   When a car gets its next turn it prints that it knows about the new weather.
7. **Terminal UI:** every car has a color and the track is printed after every
   turn with the position and status of each car.

These features only change how much a car moves or make it lose a turn. The
Round Robin order stays the same.

## 7. Testing

I wrote `tests.sh` to run all the test cases (`make test`). The output of each
test is saved in the `tests` folder.

**Test 1, normal race** (`./race 2 3 0`): the turns go Red, Blue, Green, Red,
Blue, Green and so on, in the same order every cycle. Output in `test1.txt`.

**Test 2, different quantum** (`./race 1 3 0` and `./race 5 3 0`): after its
first turn Red is at 5 with quantum 1 and at 25 with quantum 5. The race took 34
cycles with quantum 1 and only 7 cycles with quantum 5. Output in `test2_q1.txt`
and `test2_q5.txt`.

**Test 3, car finishes early** (`./race 3 4 0`): Red finishes first and after
that the scheduler prints "Red already finished, skip it" in every cycle and
never gives it a turn again. Output in `test3.txt`.

**Test 4, simultaneous access** (`./race 2 6 1`): 6 car threads and the weather
thread run together and "Moves outside the car's own turn" is 0. Output in
`test4.txt`.

**Test 5, race termination** (`./race 3 4 1`): after all cars finish the program
prints "All cars finished. Race over" and no more turns are given. Output in
`test5.txt`.

**Test 6, thread cleanup** (same run as test 5): every car thread and the
weather thread print that they joined, then the program prints "All threads
joined and everything is cleaned up".

The screenshots of the race are in the `screenshots` folder.

## 8. Conclusion

This project helped me understand how Round Robin works in practice, how the
quantum changes the progress of each car, and why we need a mutex and
semaphores when many threads share the same data.
