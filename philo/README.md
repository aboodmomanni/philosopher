*This project has been created as part of the 42 curriculum by aalmoman.*

# philo

## Description

A simulation of the **Dining Philosophers Problem** using POSIX threads and mutexes. Philosophers sit at a table, alternating between thinking, eating, and sleeping. The goal is to prevent deadlock and starvation using thread synchronization.

## Instructions

```bash
make
./philo <num_philos> <time_to_die> <time_to_eat> <time_to_sleep> [num_times_to_eat]
```

All arguments are positive integers in milliseconds. Example:

```bash
./philo 5 800 200 200
```

## Resources

- [Dining Philosophers — Wikipedia](https://en.wikipedia.org/wiki/Dining_philosophers_problem)
- [POSIX Threads Guide — LLNL](https://hpc-tutorials.llnl.gov/posix/)
- [pthread man pages](https://man7.org/linux/man-pages/man7/pthreads.7.html)

**AI usage:** was used for debugging mutex logic. All core code was written manually.
