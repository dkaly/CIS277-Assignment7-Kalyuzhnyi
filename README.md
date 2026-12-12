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

