*This project has been created as part of the 42 curriculum by erirajoe.*

# Codexion

## Description

Codexion is a concurrency simulation written in C with POSIX threads. Coders sit around a table and share USB dongles: there is one dongle between each pair of neighbours, and a coder needs **both** adjacent dongles to compile.

Each coder is a thread that repeats this cycle: **take two dongles → compile → release → debug → refactor**. A coder who does not start a new compile within `time_to_burnout` burns out, which ends the simulation. The simulation also ends once every coder has completed the required number of cycles.

The goal is to synchronize the threads so that there are no data races, no deadlocks, fair access to the dongles, and accurate burnout reporting.

## Instructions

### Requirements

- A Unix-like system with POSIX threads
- `cc` and `make`

### Compilation

```bash
make          # build ./codexion
make clean    # remove object files
make fclean   # remove object files and the executable
make re       # rebuild from scratch
```

### Execution

```bash
./codexion number_of_coders time_to_burnout time_to_compile time_to_debug \
           time_to_refactor number_of_compiles_required dongle_cooldown scheduler
```

| Argument | Meaning | Constraint |
|---|---|---|
| `number_of_coders` | Number of coders and of dongles | at least 1 |
| `time_to_burnout` | Maximum delay (ms) between two compile starts | at least 1 |
| `time_to_compile` | Compile duration (ms), both dongles held | at least 1 |
| `time_to_debug` | Debug duration (ms) | 0 or more |
| `time_to_refactor` | Refactor duration (ms) | 0 or more |
| `number_of_compiles_required` | Cycles each coder must complete | at least 1 |
| `dongle_cooldown` | Delay (ms) before a released dongle can be reused | 0 or more |
| `scheduler` | Arbitration policy | `fifo` or `edf` |

Numeric values must be integers no larger than `INT_MAX`. A leading `+` is accepted.

### Examples

```bash
./codexion 5 800 200 200 200 3 0 edf    # every coder completes 3 cycles
./codexion 4 310 200 100 100 3 0 fifo   # a coder burns out
./codexion 1 800 200 200 200 3 0 fifo   # one dongle only: burnout at about 800 ms
```

Each log line contains the time in milliseconds since the start, the coder number and the event: `has taken a dongle`, `is compiling`, `is debugging`, `is refactoring` or `burned out`.

## Example output

Timestamps can differ by a few milliseconds from one run to another.

### All coders finish

Both coders complete 2 cycles, so the simulation stops without any burnout.

```console
$ ./codexion 2 800 200 200 200 2 0 fifo
0 1 has taken a dongle
0 1 has taken a dongle
0     1   is compiling
200 2 has taken a dongle
200 2 has taken a dongle
200   2   is compiling
200   1   is debugging
400   1   is refactoring
400   2   is debugging
600   2   is refactoring
600 1 has taken a dongle
600 1 has taken a dongle
600   1   is compiling
800   1   is debugging
800 2 has taken a dongle
800 2 has taken a dongle
800   2   is compiling
1000  2   is debugging
1000  1   is refactoring
1200  2   is refactoring
```

### Burnout

A single coder has only one dongle, can never compile and burns out after about 800 ms.

```console
$ ./codexion 1 800 200 200 200 3 0 fifo
0     1   has taken a dongle
800 1 burned out
```

## Scheduling

Every dongle owns a priority queue (binary min-heap) of waiting coders. A coder takes its dongles only when both are free, their cooldown has expired, and it is at the head of both queues.

- **`fifo`**: the priority is the arrival ticket of the request.
- **`edf`** (Earliest Deadline First): the priority is `last_compile_start + time_to_burnout`. Ties are broken by the lowest coder number.

The **first** request of each coder uses a fixed order instead, based on its position at the table, so that the simulation starts in a predictable and efficient pattern under both policies.

## Blocking cases handled

### Deadlock prevention (Coffman's conditions)

A deadlock requires four conditions at once. Mutual exclusion and no preemption are inherent to the dongles; the other two are prevented.

| Condition | Status in this project |
|---|---|
| Mutual exclusion | Present: a dongle has a single holder |
| No preemption | Present: a dongle is never taken away from a coder |
| Hold and wait | **Broken**: both dongles are taken in one critical section under `sched_mutex`, or neither is |
| Circular wait | **Prevented**: a waiting coder holds nothing, and its two queue entries are added atomically, giving a consistent priority order |

### Starvation prevention

- A waiting coder cannot be overtaken on a dongle by a coder with a lower priority in that dongle's queue.
- Under `fifo`, requests are served in arrival order.
- Under `edf`, the coder closest to burning out goes first.
- When timings are tight, with at least 4 coders, the *quiet zone* rule (`quiet_zone`) restricts some coders during the first round, so that they do not break the alternation between neighbours.

No scheduler can prevent burnout if the parameters make it unavoidable, for example when `time_to_burnout` is shorter than the time needed for the neighbours to compile.

### Single coder

With one coder there is only one dongle. The coder takes it, waits, and burns out; it never tries to lock the same dongle twice.

### Cooldown handling

On release, each dongle records `available_at = now + dongle_cooldown`. A coder cannot take it before that time.

### Simultaneous start

A start barrier (`barrier_wait`) holds the first requests until every coder has joined the queues, so thread creation order does not decide who goes first.

### Precise burnout detection

A dedicated monitor thread checks every coder about once per millisecond. A coder burns out if it has not completed its required cycles and `now - last_compile_start >= time_to_burnout`.

### Log serialization

All output goes through `log_mutex`, so lines never interleave. The stop flag is checked while that mutex is held, and the burnout message sets the flag before releasing it. Nothing is printed after `burned out`.

### Clean shutdown

`set_stop` sets the flag and wakes every thread waiting on the condition variable. Timed actions (`wait_ms`) check the flag about every 0.5 ms. All threads are joined before mutexes are destroyed and memory is freed. If a thread cannot be created, the simulation stops and joins those already started.

## Thread synchronization mechanisms

### Primitives

| Primitive | Protects or signals |
|---|---|
| `state_mutex` | `stop`, `last_compile_start`, `nb_compiles` |
| `sched_mutex` | Dongle state, waiting queues, `entered`, `started`, `compiling`, `first` |
| `sched_cond` | Changes in the scheduling state: request added, dongles taken or released, simulation stopped |
| `log_mutex` | Standard output |

A dongle is not a mutex: it is a state (`taken`, `available_at`, `queue`) protected by `sched_mutex`. No custom event type is implemented.

### Waiting

- A coder blocked by another coder sleeps on `pthread_cond_wait(&sched_cond, &sched_mutex)`, which releases the mutex while it sleeps. It rechecks its condition in a loop after waking up, which handles spurious wakeups.
- A coder waiting only for a cooldown releases the mutex, sleeps 0.5 ms and checks again.

### Race condition examples

**Two neighbours want the same dongle.** Checking availability and marking the dongle as taken happen in the same `sched_mutex` critical section:

```c
pthread_mutex_lock(&data->sched_mutex);
/* enqueue, then wait until both dongles are ready */
grab(coder);
pthread_mutex_unlock(&data->sched_mutex);
```

**The monitor reads while a coder writes.** Both sides use `state_mutex`:

```c
pthread_mutex_lock(&data->state_mutex);
coder->last_compile_start = current_time_ms();
pthread_mutex_unlock(&data->state_mutex);
```

### Communication between coders and the monitor

Coders publish their progress (`last_compile_start`, `nb_compiles`) under `state_mutex`. The monitor reads it and, on burnout or completion, calls `set_stop`, which broadcasts on `sched_cond` so that sleeping coders leave.

### Lock ordering

Nested locks follow `log_mutex → sched_mutex → state_mutex` (some paths skip a level). No path takes them in the reverse order, so the mutexes cannot deadlock each other.

## Project structure

| File | Role |
|---|---|
| `include/codexion.h` | Structures and prototypes |
| `src/main.c` | Entry point |
| `src/parsing.c`, `src/parsing_valid_and_set.c` | Argument validation |
| `src/init.c`, `src/cleanup.c` | Allocation and destruction |
| `src/simulation.c` | Thread creation and joining |
| `src/process_coder.c` | Coder life cycle |
| `src/dongle.c` | Taking and releasing dongles |
| `src/scheduler.c`, `src/priority.c` | Queueing and priority rules |
| `src/heap.c`, `src/heap_utils.c` | Binary min-heap |
| `src/monitor.c` | Burnout and completion detection |
| `src/stop.c`, `src/log.c`, `src/times.c` | Stop flag, logging, timing |

## Resources

### References

- *The Little Book of Semaphores*, Allen B. Downey: https://greenteapress.com/wp/semaphores/
- *Operating Systems: Three Easy Pieces*, concurrency chapters: https://pages.cs.wisc.edu/~remzi/OSTEP/
- POSIX Threads Programming, LLNL: https://hpc-tutorials.llnl.gov/posix/
- Dining philosophers problem: https://en.wikipedia.org/wiki/Dining_philosophers_problem
- Earliest deadline first scheduling: https://en.wikipedia.org/wiki/Earliest_deadline_first_scheduling
- Manual pages: `pthread_create(3)`, `pthread_mutex_lock(3p)`, `pthread_cond_wait(3p)`, `gettimeofday(2)`

### Use of AI

An AI assistant (Claude, by Anthropic) was used to write this README from an analysis of the source code.