# IPL Points Table Using Arrays and Sorting

Advanced Data Structures (ADS) — Project Based Learning, Batch B3.

A menu-driven C console application for maintaining the standings of ten IPL teams from manually entered match scores. This is an academic simulation based on the PBL report, not a live or official IPL standings service.

## Features

- Enter match results and update both teams' played, won, lost, tied and points totals.
- Calculate cumulative net run rate (NRR) using balls faced and bowled.
- Rank teams by points, then NRR, using stable bubble sort on an index array.
- Rank teams by wins, then points, using selection sort.
- Find teams by partial name using linear search and show the current top four.

## Compile and run

With GCC installed:

```sh
gcc -std=c11 -Wall -Wextra -pedantic ipl_points_table.c -o ipl_points_table
./ipl_points_table
```

On Windows (MinGW), run `ipl_points_table.exe` after compiling with `-o ipl_points_table.exe`.

Choose option 1 to enter a match, select two different teams and enter each score as `runs overs`, e.g. `176 20` or `151 17.2`. The digit following the decimal point represents balls: `17.2` means 104 legal balls. Choose 2 to see the ranked table.

## Data structures and complexity

Parallel arrays hold team statistics. The separate `rankOrder[]` array stores team indices, so sorting never moves the team records. A win awards 2 points, a tie 1 point to each team, and a loss 0 points.

`NRR = 6 × runsFor / ballsFaced − 6 × runsAgainst / ballsBowled`

| Operation | Time complexity |
| --- | --- |
| Update match | O(1) |
| Bubble sort | O(n²) worst case, O(n) best case |
| Selection sort | O(n²) |
| Linear search | O(n) after ranking |
| Search including re-ranking | O(n²) worst case |

The statistics and rank arrays use O(n) storage; sorting uses O(1) auxiliary space.

## Demo

`tests/demo_input.txt` contains illustrative match results followed by options to display the standings, wins order, search, and show the current top four. Run:

```sh
./ipl_points_table < tests/demo_input.txt
```

## Limitations

Data is stored in memory and resets when the program exits. This simplified model uses actual overs faced and does not implement official all-out, abandoned-match, DLS, super-over or playoff rules. The top four are current leaders, not guaranteed playoff qualifiers. No live scores are retrieved.
