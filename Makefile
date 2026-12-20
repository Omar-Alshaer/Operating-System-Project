GCC = gcc
GCFLAGS = -Wall -pthread

all: race

race: main.c car.c weather.c display.c race.h
	$(GCC) $(GCFLAGS) main.c car.c weather.c display.c -o race

run: all
	./race

test: all
	./tests.sh

clean:
	rm -f race

.PHONY: all run test clean





# Omar Reda Elshaer - 24100592
