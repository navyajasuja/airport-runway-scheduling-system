# Testing: Airport Runway Scheduling System

## Method

12 scripted runs of the final program, with the output of each checked by eye. This covered about 34 individual checks. These were manual checks, not automated tests.

## Scenarios checked

### Input validation (7)
1. Duplicate flight number
2. Invalid flight type
3. Invalid time: 2575
4. Invalid time: 960
5. Invalid priority
6. Letters entered at a number prompt
7. Invalid menu number

### Emergency (3)
1. Emergency declared successfully
2. Flight already an emergency
3. Flight not found

### Simulation (5)
1. Runway assignment in priority order
2. All runways busy
3. Aging raises a waiting flight's priority
4. Runways become free after 2 steps
5. Assignment with an empty waiting list

### Undo (6)
1. Undo with an empty stack
2. Undo an emergency
3. Undo a runway assignment
4. Undo a finished flight (refused)
5. Undo an add (wrong flight number)
6. Full undo chain

### Reports and search (6)
1. to 4. Each of the four sort modes
5. Invalid sort option
6. Search for a flight that exists and one that does not

### Other (7)
1. Flight number containing a space
2. Ctrl+D at a prompt
3. Hashing comparison
4. Performance test
5. Undo an add after the flight reached a runway
6. Undo an assignment
7. Undo the add that came before that assignment

## Hashing comparison (menu option 10)

Table size 1009 slots. No random values are used.

| Flights | Load | Chaining (avg steps) | Linear probing (avg steps) |
|--------:|-----:|---------------------:|---------------------------:|
| 250 | 0.25 | 1.01 | 1.01 |
| 500 | 0.50 | 1.08 | 1.11 |
| 900 | 0.89 | 1.22 | 3.20 |

At 900 flights there were 181 collisions with chaining and 233 with linear probing. The longest chain was 3.

## Limits of this testing

- The test runs are not saved as automated tests.
- Heap correctness was checked only by reading the printed heap array.
- Large inputs were tested only through the performance test.
