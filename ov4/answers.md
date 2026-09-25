
## B

when using fsanitize=thread

```
==================
WARNING: ThreadSanitizer: data race (pid=1177)
  Write of size 8 at 0x0055956334e0 by thread T1:
    #0 thread_increment /home/student/group07/ov4/main.c:20:18 (concurrency+0xfafe8) (BuildId: 892d5d353b696259334342568c90095fc286956f)

  Previous write of size 8 at 0x0055956334e0 by thread T2:
    #0 thread_increment /home/student/group07/ov4/main.c:20:18 (concurrency+0xfafe8) (BuildId: 892d5d353b696259334342568c90095fc286956f)

  Location is global 'global_c' of size 8 at 0x0055956334e0 (concurrency+0x15834e0)

  Thread T1 (tid=1179, running) created by main thread at:
    #0 pthread_create <null> (concurrency+0x6b450) (BuildId: 892d5d353b696259334342568c90095fc286956f)
    #1 main /home/student/group07/ov4/main.c:38:9 (concurrency+0xfb0c4) (BuildId: 892d5d353b696259334342568c90095fc286956f)

  Thread T2 (tid=1180, running) created by main thread at:
    #0 pthread_create <null> (concurrency+0x6b450) (BuildId: 892d5d353b696259334342568c90095fc286956f)
    #1 main /home/student/group07/ov4/main.c:39:9 (concurrency+0xfb0dc) (BuildId: 892d5d353b696259334342568c90095fc286956f)

SUMMARY: ThreadSanitizer: data race /home/student/group07/ov4/main.c:20:18 in thread_increment
==================
1072249
```

Error is a data race.

## C

with protection takes 
real	0m3.227s
user	0m2.273s
sys	0m2.877s

without protection
real	0m0.188s
user	0m0.076s
sys	0m0.061s

since two threads run in parralell, the amount of time processed increases faster than real time.


## D

b:1 L0: low priority waiting for sync
 
b:2 M0: med priority waiting for sync
 
b:3 H0: high priority waiting for sync
 
-------------------Start test-------------------
b:3 H1: high usleep
 
b:2 M1: med usleep
 
b:1 L1: low priority thread waits lock
 
b:1 L2: low priority thread has lock
 
b:1 L3: low priority thread runs with lock
 
b:2 M2: med priority thread runs
 
b:3 H3: high priority thread waits lock
 
b:2 M3: med priority thread runs
 
b:2 M4: med priority thread runs
 
b:2 M5: med priority thread runs
 
b:2 M6: med priority thread runs
 
b:1 L4: low priority thread runs with lock
 
b:1 L5: low priority thread runs with lock
 
b:1 L6: low priority thread return lock
 
b:3 H4: high priority thread has lock
 
b:3 H5: high priority thread runs with lock
 
b:3 H6: high priority thread runs with lock
 
b:3 H7: high priority thread return lock
 
-------------------End test-------------------
Finished


## D

-------------------Start test-------------------
b:3 H1: high usleep
 
b:2 M1: med usleep
 
b:1 L1: low priority thread waits lock
 
b:1 L2: low priority thread has lock
 
b:1 L3: low priority thread runs with lock
 
b:2 M2: med priority thread runs
 
b:3 H3: high priority thread waits lock
 
b:1 L4: low priority thread runs with lock
 
b:1 L5: low priority thread runs with lock
 
b:1 L6: low priority thread return lock
 
b:3 H4: high priority thread has lock
 
b:3 H5: high priority thread runs with lock
 
b:3 H6: high priority thread runs with lock
 
b:3 H7: high priority thread return lock
 
b:2 M3: med priority thread runs
 
b:2 M4: med priority thread runs
 
b:2 M5: med priority thread runs
 
b:2 M6: med priority thread runs
 
-------------------End test-------------------

## F

Initializing singleton...
Got singleton 0x7f98000f80:{1 22 0 0}
Got singleton 0x7f98000f80:{1 22 333 0}
Got singleton 0x7f98000f80:{1 22 333 0}
Got singleton 0x7f98000f80:{1 22 333 0}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
Got singleton 0x7f98000f80:{1 22 333 4444}
