# Programming Assignment 1

**Algorithms and Complexity** · C++ · 2026–2027

| Exercise | Technique | Time | Space |
| --- | --- | --- | --- |
| 1. [Electric Scooter](#electric-scooter) | Prefix sums and sparse table | `O(N log N + Q)` total | `O(N log N)` |
| 2. [Christmas Bonus](#christmas-bonus) | Longest increasing subsequence and binary search | `O(N log N)` | `O(N)` |

[Build and run](#build-and-run) · [All programming assignments](../README.md)

The problems below are restated in English from the first programming assignment for *Algorithms and Complexity* at the National Technical University of Athens. The limits and sample cases come from the original assignment sheet.

## Electric Scooter

[View the C++ solution](electric-scooter/main.cpp)

### Problem

There are `N` stations on a line. Station `i` contributes a score of `g[i]`, which may be positive, negative or zero. A ride visits every station from its starting point `s` to its destination `t`, including both endpoints.

For each query `(t, a, b)`, choose a starting station so that the ride visits at least `a` and at most `b` stations. Return the largest possible total score. Each ride must include at least one station, so the best score can be negative.

### Input and output

- The first line contains `N` and `Q`, the number of stations and the number of queries.
- The second line contains the `N` scores in station order.
- Each of the next `Q` lines contains `t a b`. Stations are numbered from 1.
- Print one maximum score per line, in query order.

### Constraints

- `1 ≤ N ≤ 200,000` and `1 ≤ Q ≤ 50,000`
- `1 ≤ a ≤ t ≤ N` and `a ≤ b ≤ N` for every query
- `−10⁹ ≤ g[i] ≤ 10⁹`
- Time limit of 1 second and memory limit of 64 MB

### Example 1

**Input**

```text
10 3
-22 0 78 -48 94 68 -7 -73 8 62
7 7 7
5 5 6
9 2 5
```

**Output**

```text
163
102
90
```

For the last query, a ride ending at station 9 may start at stations 5 through 8. Starting at station 5 gives the highest score, `94 + 68 − 7 − 73 + 8 = 90`.

### Example 2

**Input**

```text
8 4
-1 100 -2 5 3 -5 2 2
2 1 2
5 1 7
7 2 6
8 7 7
```

**Output**

```text
100
106
103
105
```

### Algorithm and correctness

Let `P[0] = 0` and let `P[i]` be the sum of the first `i` scores. A ride from `s` to `t` scores `P[t] − P[s − 1]`. For a fixed destination, maximizing the score means minimizing the prefix sum just before the ride starts.

The length constraint `a ≤ t − s + 1 ≤ b` gives the following inclusive range for the prefix index `j = s − 1`.

```text
L = max(0, t − b)
R = t − a
answer = P[t] − min(P[L], …, P[R])
```

Clamping `L` to zero handles queries where `b > t`. Every index in this range corresponds to exactly one valid start, so the minimum covers all feasible rides.

The program builds a **sparse table** over the prefix sums. Each entry stores the minimum over a block of length `2^k`. To answer a query, it looks up the largest power of two that fits in the range and takes the smaller of the two block minima at the left and right ends. These blocks cover the range, and overlapping values do not change a minimum.

Prefix sums and answers use 64-bit integers because the absolute sum can reach `2 × 10¹⁴`.

### Complexity

Building the sparse table takes `O(N log N)` time and space. A precomputed logarithm table makes each query `O(1)`, giving **`O(N log N + Q)` total time**.

## Christmas Bonus

[View the C++ solution](christmas-bonus/main.cpp)

### Problem

Given `N` annual bonus amounts and a nonnegative bound `K`, choose one contiguous interval `[l, r]` and add the same value `x` to every amount in it, where `−K ≤ x ≤ K`. All other amounts stay unchanged. Choosing `x = 0` leaves the sequence unchanged.

Find the largest possible length of a **strictly increasing subsequence** (LIS) after this operation. The chosen subsequence must preserve the order of the years, but it may skip years.

### Input and output

- The first line contains `N` and `K`.
- The second line contains the `N` bonus amounts `p[1], …, p[N]` in chronological order.
- Print a single integer, the maximum achievable LIS length.

### Constraints

- `3 ≤ N ≤ 200,000`
- `0 ≤ K ≤ 10⁹` and `0 ≤ p[i] ≤ 10⁹`
- Time limit of 1 second and memory limit of 64 MB

### Example

**Input**

```text
8 10
7 3 5 12 2 7 3 4
```

**Output**

```text
5
```

Adding 10 to the last two values gives `7, 3, 5, 12, 2, 7, 13, 14`. The values at positions 2, 3, 4, 7 and 8 form the subsequence `3, 5, 12, 13, 14`.

### Algorithm and correctness

#### Why shifting a suffix is enough

Any increasing subsequence obtained by shifting an interval can also be preserved by adding `K` to a suitable suffix.

- If `x ≥ 0`, extend the interval to the end of the sequence and increase the shift to `K`. Comparisons entering the interval can only improve. Extending the shift removes the downward step at its right boundary.
- If `x < 0`, first extend the interval to the beginning of the sequence. Lowering the earlier values preserves every increasing comparison. Now add `−x` to the entire sequence, which leaves all comparisons unchanged. The result is a positive shift of `−x` after position `r`, which can be increased to `K`. If `r = N`, shifting the whole sequence by `K` preserves the same order.

Every such suffix shift is a legal operation. It therefore suffices to find the best split between an unchanged prefix and a suffix shifted by `K`.

#### Two passes with binary search

Both passes use the patience sorting technique for LIS. A sorted array called `tails` tracks the smallest possible last value for each subsequence length.

1. **Right to left.** Compute `R[i]`, the length of the longest strictly increasing subsequence starting at position `i`. Scanning the negated values in reverse order turns this into the standard LIS problem ending at the current position. A uniform shift preserves the order within the suffix, so these lengths remain valid after the shift.
2. **Left to right.** Clear `tails` and rebuild it using the original values. Before inserting `p[i]`, use `std::lower_bound` to find the first entry at least as large as `p[i] + K`. The number of entries before it, called `before`, is the longest length attainable using earlier positions and ending strictly below the first shifted value. Record `before + R[i]`, then update `tails` with the original `p[i]`.

Each candidate joins two increasing subsequences with a strict increase at the split. Conversely, in any optimal solution that uses shifted elements, let `i` be the first selected shifted position. The first part has length at most `before`, and the rest has length at most `R[i]`. Trying every `i` therefore covers an optimum. An unmodified LIS is also attainable by shifting the whole sequence.

Using `lower_bound` keeps equal values from extending a strictly increasing subsequence. When `K = 0`, the result is the ordinary LIS length.

### Complexity

Each pass performs a constant number of binary searches per position. The total running time is **`O(N log N)`**, and the input, `R` and `tails` arrays use **`O(N)` space**.

## Build and run

From the folder containing this README, compile each program separately with a C++17 compiler.

```sh
g++ -std=c++17 -O2 -Wall -Wextra electric-scooter/main.cpp -o scooter
g++ -std=c++17 -O2 -Wall -Wextra christmas-bonus/main.cpp -o bonus
```

Run the first Electric Scooter example and the Christmas Bonus example directly in a terminal.

```sh
printf '10 3\n-22 0 78 -48 94 68 -7 -73 8 62\n7 7 7\n5 5 6\n9 2 5\n' | ./scooter
printf '8 10\n7 3 5 12 2 7 3 4\n' | ./bonus
```

For your own data, save a single input case in `input.txt` and run `./scooter < input.txt` or `./bonus < input.txt`.
