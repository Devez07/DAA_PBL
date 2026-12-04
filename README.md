[README.md](https://github.com/user-attachments/files/35868724/README.md)
# DAA_PBL# Smart Exam Timetable Scheduler

A Design and Analysis of Algorithms (DAA) mini-project in C that builds a clash-free exam timetable using greedy graph colouring.

## How it works
- Each subject is a vertex; subjects sharing a student are joined by an edge.
- Conflicts are stored in an adjacency matrix.
- Subjects are ordered by decreasing degree (Welsh-Powell ordering).
- Each subject gets the earliest slot not used by a conflicting subject.
- The final timetable is verified.

## Requirements
A C compiler such as GCC. Only the standard library is used.

## Build and run
Save the source code as `scheduler.c`, then:

```bash
gcc -Wall scheduler.c -o scheduler
./scheduler        # Windows: scheduler.exe
```

## Input
1. Number of subjects (1-20)
2. For each subject: code (no spaces, up to 19 characters), name, number of students (0-50) and their integer IDs

## Example
Paste this as input:

```
5
A
Data Structures
2
1 2
B
Mathematics
3
1 3 4
C
Operating Systems
3
2 3 5
D
Networks
1
4
