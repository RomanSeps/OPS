## Task 1.1 
Jobs run in order: A, B, C. <br>
B and C wait 290ms for job A. <br>

## Task 1.2
### Averages:
- 0 - 373 ms
- 100 - 296 ms
- 20 - 306 ms

### Gains:
- 0 
- 100 - A
- 20 - A, B

### Why A finishes last?
A finishes last due to taking much longer, when round robin is set.

## Task 2.1
### Average after priority change:
- 0 - 213 ms

### Why is it better?
Having different priorities is better as it allows the short jobs to work first, not having to be delayed by the long jobs

### Why can real systems rarely schedule like this?
Starvation. Short jobs can keep on arriving, which can block the long jobs from ever running. Responsivness can worsen.

## Task 2.2
### When does A get the CPU?
A gets the CPU once the lower priority tasks get completed.

### How long does it take to finish 100 ms of work?
In this case it took 300 ms, but if short jobs never stopped arriving, it would increase the time it took to accomplish, also possibly blocking the task from ever actually running.

## Task 3.1
When H arrives (at 100 ms) it interrupts / pauses A and proceeds to run H instead, once H finishes, A continues.

## Task 3.2
### When does H start now?
Once A finishes up.

### Would you use a cooperative thread for a long computation?
No.

### Where can it be useful?
In short critical work with no locks, work that can be easily predictable.
