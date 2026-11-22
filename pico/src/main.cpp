#include "advent_port/advent_pico.h"

#ifdef DO_SOLVE_DAY1
#define SOLVE_DAY1()   \
    void solve_day1(); \
    solve_day1();
#else
#define SOLVE_DAY1()
#endif

#ifdef DO_SOLVE_DAY2
#define SOLVE_DAY2()   \
    void solve_day2(); \
    solve_day2();
#else
#define SOLVE_DAY2()
#endif

#ifdef DO_SOLVE_DAY3
#define SOLVE_DAY3()   \
    void solve_day3(); \
    solve_day3();
#else
#define SOLVE_DAY3()
#endif

#ifdef DO_SOLVE_DAY4
#define SOLVE_DAY4()   \
    void solve_day4(); \
    solve_day4();
#else
#define SOLVE_DAY4()
#endif

#ifdef DO_SOLVE_DAY5
#define SOLVE_DAY5()   \
    void solve_day5(); \
    solve_day5();
#else
#define SOLVE_DAY5()
#endif

#ifdef DO_SOLVE_DAY6
#define SOLVE_DAY6()   \
    void solve_day6(); \
    solve_day6();
#else
#define SOLVE_DAY6()
#endif

#ifdef DO_SOLVE_DAY7
#define SOLVE_DAY7()   \
    void solve_day7(); \
    solve_day7();
#else
#define SOLVE_DAY7()
#endif

#ifdef DO_SOLVE_DAY8
#define SOLVE_DAY8()   \
    void solve_day8(); \
    solve_day8();
#else
#define SOLVE_DAY8()
#endif

#ifdef DO_SOLVE_DAY9
#define SOLVE_DAY9()   \
    void solve_day9(); \
    solve_day9();
#else
#define SOLVE_DAY9()
#endif

#ifdef DO_SOLVE_DAY10
#define SOLVE_DAY10()   \
    void solve_day10(); \
    solve_day10();
#else
#define SOLVE_DAY10()
#endif

#ifdef DO_SOLVE_DAY11
#define SOLVE_DAY11()   \
    void solve_day11(); \
    solve_day11();
#else
#define SOLVE_DAY11()
#endif

#ifdef DO_SOLVE_DAY12
#define SOLVE_DAY12()   \
    void solve_day12(); \
    solve_day12();
#else
#define SOLVE_DAY12()
#endif

int main()
{
    pico_advent_init();

    SOLVE_DAY1();
    SOLVE_DAY2();
    SOLVE_DAY3();
    SOLVE_DAY4();
    SOLVE_DAY5();
    SOLVE_DAY6();
    SOLVE_DAY7();
    SOLVE_DAY8();
    SOLVE_DAY9();
    SOLVE_DAY10();
    SOLVE_DAY11();
    SOLVE_DAY12();

    pico_advent_finish();
}
