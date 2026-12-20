# Operating-System-Project

Round Robin Racing Game for CSE233

Name: Omar Reda Elshaer

ID: 24100592

## Description

A race game written in C where every car is a thread and the main thread is a
Round Robin scheduler. The scheduler gives every car a turn in the same order,
the car moves for one time quantum and then gives the turn back. Cars that
finish are skipped, and the race continues until all cars reach the finish line.

The shared race data is protected with a mutex, and the start and end of every
turn are signaled with semaphores, so the cars sleep while they wait for their
turn.

The bonus part has random obstacles, boost zones, breakdowns, short boosts,
weather (CLEAR, RAIN, FOG) with its own weather thread, and a colored track in
the terminal.

The full explanation is in [REPORT.pdf](REPORT.pdf) (also [REPORT.md](REPORT.md)).

## Files

| File | What it has |
|---|---|
| `main.c` | input, creating the threads, the Round Robin scheduler, results |
| `car.c` | the car thread and the movement rule |
| `weather.c` | the weather thread |
| `display.c` | printing the configuration, the track and the results |
| `race.h` | the car struct and the shared variables |
| `Makefile` | build, run and test |
| `tests.sh` | runs the 6 test cases |
| `tests/` | output of the test cases |
| `screenshots/` | screenshots of the program |

## Installation

You need `gcc` and `make` on Linux. On Ubuntu:

```bash
sudo apt install gcc make
```

Clone the repository and build:

```bash
git clone https://github.com/Omar-Alshaer/Operating-System-Project.git
cd Operating-System-Project
make
```

## Usage

Run the program and enter the input:

```bash
./race
```

```
Enter time quantum (steps per turn, 1 to 10): 3
Enter number of cars (3 to 6): 4
```

Or give the input as arguments:

```bash
./race <quantum> <cars>
./race 3 4
```

The weather, obstacles, boosts and breakdowns are part of the race, so they are
always on. For a simple race without them add 0 at the end, the tests use this to
show the plain Round Robin order:

```bash
./race 3 4 0
```

The quantum is measured in steps. In one step the car moves its speed one time
and waits 100 ms. The finish line is 100 units and the speeds are Red 5,
Blue 3, Green 4, Yellow 2, Purple 3 and Cyan 4.

![Start of the race](screenshots/start.png)

![Race with the bonus features](screenshots/race.png)

![Final results](screenshots/results.png)

## Testing

```bash
make test
```

This runs `tests.sh` and saves the output of every test in the `tests` folder.

| Test | Command | Output file |
|---|---|---|
| 1. Normal race | `./race 2 3 0` | `test1.txt` |
| 2. Different quantum | `./race 1 3 0` and `./race 5 3 0` | `test2_q1.txt`, `test2_q5.txt` |
| 3. Car finishes early | `./race 3 4 0` | `test3.txt` |
| 4. Simultaneous access | `./race 2 6 1` | `test4.txt` |
| 5. Race termination | `./race 3 4 1` | `test5.txt` |
| 6. Thread cleanup | same run as test 5 | `test5.txt` |

Test 4 also runs helgrind if valgrind is installed (`sudo apt install valgrind`)
and saves its output in `test4_helgrind.txt`.

![Test cases](screenshots/tests.png)

To delete the program:

```bash
make clean
```
