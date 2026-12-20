#!/bin/bash
# runs the 6 test cases and saves the output in the tests folder

make
mkdir -p tests

# remove the colors from the output
nocolor() {
    sed 's/\x1b\[[0-9;]*m//g'
}

echo "Test 1: normal race (quantum 2, 3 cars, simple race)"
./race 2 3 0 | nocolor > tests/test1.txt
grep "Scheduler" tests/test1.txt | head -6
echo

echo "Test 2: different quantum (1 and 5)"
./race 1 3 0 | nocolor > tests/test2_q1.txt
./race 5 3 0 | nocolor > tests/test2_q5.txt
echo "Red after its first turn with quantum 1:"
grep -m1 "Red      |" tests/test2_q1.txt
echo "Red after its first turn with quantum 5:"
grep -m1 "Red      |" tests/test2_q5.txt
echo "Cycles with quantum 1: $(grep -c Cycle tests/test2_q1.txt)"
echo "Cycles with quantum 5: $(grep -c Cycle tests/test2_q5.txt)"
echo

echo "Test 3: car finishes early (quantum 3, 4 cars, simple race)"
./race 3 4 0 | nocolor > tests/test3.txt
grep "WINNER" tests/test3.txt
grep -m2 "skip" tests/test3.txt
echo

echo "Test 4: simultaneous access (6 cars and weather thread)"
./race 2 6 1 | nocolor > tests/test4.txt
grep "outside" tests/test4.txt
if command -v valgrind > /dev/null; then
    valgrind --tool=helgrind ./race 4 3 1 > /dev/null 2> tests/test4_helgrind.txt
    grep "ERROR SUMMARY" tests/test4_helgrind.txt
fi
echo

echo "Test 5: race termination (quantum 3, 4 cars, weather and obstacles)"
./race 3 4 1 | nocolor > tests/test5.txt
grep "Race over\|Race stopped" tests/test5.txt
echo

echo "Test 6: thread cleanup"
grep "joined\|cleaned" tests/test5.txt
