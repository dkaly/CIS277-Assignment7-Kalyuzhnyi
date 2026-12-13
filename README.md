## Student

Dimitri Kalyuzhnyi
CIS 277 Assignment 7 - sort the room directory snapshot with merge sort


## Plan

Initial plan (written before any code):

**Algorithm:** merge sort.

The directory gives a snapshot of records (room ID + location name). I will sort that vector in place. Merge sort splits the vector in half, sorts each half, then merges the two sorted halves. The merge is where two records get compared.

**How two records are compared:**

1. Compare the location names first, using `std::string` order (`<`). That is ascending and case-sensitive. Use the original strings, including spaces and capitalization. Do not trim or change case.
2. If the names are equal then sort by numeric room ID with smallest first.

**Predicted order for the sample**

Input:

24 Computer Lab
31 Library
17 Tutoring
10 Library
11 Cafeteria

Name order (case-sensitive `std::string`):

Cafeteria > Computer Lab > Library > Tutoring

Cafeteria vs Computer Lab: both start with C, then `a` vs `o`, and `a` comes first.
The two Library rows have the same name, so ID 10 goes before ID 31.

Predicted IDs: 11, 24, 10, 31, 17
Predicted locations: Cafeteria, Computer Lab, Library, Library, Tutoring


## Build and run

From the repository root:

```
g++ -std=c++23 -Wall -Wextra -pedantic main.cpp CampusSort.cpp -o directory_demo
./directory_demo
```

```
g++ -std=c++23 -Wall -Wextra -pedantic -I. tests/student_tests.cpp CampusSort.cpp -o student_tests
./student_tests
```

```
python validate.py
```

If `python` is not found, use `python3 validate.py` instead.


## Results

`main.cpp` five-record demo.

Expected after sort: 11 Cafeteria, 24 Computer Lab, 10 Library, 31 Library, 17 Tutoring.

Actual:

```
before
24 Computer Lab
31 Library
17 Tutoring
10 Library
11 Cafeteria
after
11 Cafeteria
24 Computer Lab
10 Library
31 Library
17 Tutoring
```

Student tests (`tests/student_tests.cpp`). Results:

```
PASS  example
PASS  empty
PASS  one room
PASS  already sorted
PASS  reverse sorted
PASS  empty name and ID zero
```

The example and the empty-name case both have repeated names.

Public validator (`python3 validate.py`), run separately. Results:

```
PASS  empty
PASS  singleton
PASS  two out of order
PASS  campus directory
PASS  same location, numeric IDs
PASS  case, prefixes, and an empty location
PASS  already sorted
PASS  reverse sorted
```


## Trace one step

Last merge of the example. Two already-sorted runs:

Left: 24 Computer Lab, 31 Library
Right: 11 Cafeteria, 10 Library, 17 Tutoring

Choices between the front records:

1. Computer Lab vs Cafeteria -> take 11 Cafeteria
2. Computer Lab vs Library -> take 24 Computer Lab
3. Library 31 vs Library 10 -> take 10 Library (smaller ID)
4. Library 31 vs Tutoring -> take 31 Library
5. right run still has Tutoring, so copy the leftover: 17 Tutoring

Merged run: 11 Cafeteria, 24 Computer Lab, 10 Library, 31 Library, 17 Tutoring

This keeps the ordering rule because each step takes the smaller front record by location, then ID. The leftover run is already sorted, so appending it is safe.


## Explain the tie

If the visitor asked for location only, and the two Library records arrived as 31 then 10, a stable sort would keep that arrival order: 31 first, then 10.

Merge sort would also keep 31 then 10 with a location-only comparison. Equal names take the left record, and 31 is on the left.

The submitted program uses two keys. After the names match, it compares IDs, and 10 is smaller than 31, so ID 10 is first.


## Account for the cost

For n records, worst-case record comparisons are about n log2 n.

`mergeRuns` compares two front records in its first while loop. A merge of k records does at most k-1 comparisons. `mergeSort` always splits in half, so there are about log2 n levels, and every record is merged at each level.

Extra storage: one scratch vector of n records. Recursion uses about log2 n stack frames because each call splits the range in half.


## Connect to Assignment 6

A front desk can look up one room ID in a hash table and get that record right away.

A directory printed in hash-bucket order is not sorted by location, so a visitor browsing by name would have to jump around the list.


## AI disclosure

Cursor was used to write `tests/student_tests.cpp`. I described the cases to cover (the sample, empty, one room, already sorted, reverse sorted, empty name with ID zero, and repeated names), and Cursor drafted the executable checks that compare full output records to the expected records.

I also used Cursor on `CampusSort.cpp`. A common merge-sort mistake is to take the right record when the two fronts compare equal, or to skip copying a run that still has records left. That drops stability and can lose leftover records. Cursor caught that in the merge: equal keys take the left record, and the leftover-copy loops drain whichever run is not empty.
