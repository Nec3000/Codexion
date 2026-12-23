*This project ha been created as part of the 42 curriculum by niesteba.*

# Codexion

## Description

**Codexion** is a project focused in learning about concurrency, that simulates a situation inspired by the clasical phylosopher, where we have a table with coders that take two dongle one in each side and use them to program, the key of this is that the dongle are shared between coders and we are limited, so we have to control the access to them.

Key aspects of the project:
- Each coder is represented by a **thread** (`pthread in C`).
- Each dongle is protected with a **mutex** to avoid data races.
- We protect the **stdout** access (`printf`) with a mutex to avoid data races.
- We have a **monitor** thread that detects the end of the simulation (`burnout` or `compiles required`) and notify all threads
- We have a scheduling system (`fifo` or `edf`) to control dongle turns

## Instructions

Here are the `Makefile` commands, run them from the folder `coders`:
```bash
# Compilation
make

# Remove the .o files
make clean

# Remove the .o files and the executable
make fclean

# Clean all and compile
make re
```

To un the executable `codexion`, this are the parameters:


| Name | Description |
|---|---|
| number_of_coders | How many coders will be in the simulation |
| time_to_burnout | Time in miliseconds that takes a coder to burnout |
| time_to_compile | Time in miliseconds that takes a coder to compile |
| time_to_debug | Time in miliseconds that takes a coder to debug |
| time_to_refactor | Time in miliseconds that takes a coder to refactor |
| number_of_compiles_required | When all the coders have done at least this amount of compiles, the simulation ends |
| dongle_cooldown | Time in miliseconds until a dongle can be used again |
| scheduler | Type of structure for scheduling, can be `fifo` or `edf` |


```bash
./codexion number_of_coders time_to_burnout time_to_compile time_to_debug time_to_refactor number_of_compiles_required dongle_cooldown scheduler
``` 
A valid example:
```bash
./codexion 6 800 200 200 200 5 20 edf
```
## Blocking cases handled

Here are some of the problems that this project presents:

- Serialization of logs: Because all of the coders want to constantly print their logs, they all access **stdout** simultaneously, if two coders want to print at the same time, we have a data race, to prevent this, we use a mutex to protect the logs, only one coder can print at a time

- Prevention of deadlocks: A deadlock is when a resource is being used while waiting for another resource, so the first resource is unused but blocked, for example if a coder takes a dongle, keeps the mutex locked, goes for the other, but that one is blocked the coder stops and the first dongle remains blocked so the other coder that wants it can't have it, to prevent this, our dongles have a status taken or not taken and we dont block it for all the compiling also when have one taken and the other isn't available we drop the first one.

- Starvation: This is a classical problem in concurrency where a thread never gets their turn to access a resource, to prevent this, we implement a scheduler that handles who has been waiting longer (`fifo`) or who needs the dongle more (`edf`), fifo doesn't always guarantee avoiding burnout, because they might be someone older in the queue that has more time left than someone more recent, edf grants it because it puts the closer to burnout first.

- Busy waiting: This happens for example when a coder is waiting for the dongle it shouldn't be checking it nonstop, this consumes unnecessary CPU, to prevent this, when they see they cannot take it (because of the cooldown or because it's not their turn) they wait in a **condition**, the thread stops until they are awaken by someone else, because whenever a dongle is freed, we awake everyone sleeping and they take it or go back to sleep, this minimizes the time checking if they can use it.

- Burnout detection: This is the monitor task, what it does is in a loop it checks that all the coders compiled the required times, and then checks every coder and see if they have burned out, if someone does, it sets a flag to tell everyone that it finished and logs the id of the burned out, also awakes everyone in the condition so they can finish too, it does this loop with a bit delay to avoid excessive checks because the subject allows a little delay.

## Thread synchronization mechanisms



## Resources