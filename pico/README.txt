New Project
Select options
 - Board type: Pico
 - Console over USB
 - Generate C++ code

input files are modified to have 1 SUB byte at the end of them

Serial configuration is setup in putty before hand.
COM4 and 115200 baud
Saved as pi_pico

The project builds specified days.  To set the day to build run the following CMake command.  X is the day number or "" for all days.
cd build
cmake -DDAY=X ..

Run the embedded program so that it is waiting on stdio

plink pi_pico < data/day1/input.txt