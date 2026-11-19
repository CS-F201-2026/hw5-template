# HW5 — Maze Collection Analyzer

CS F201, Fall 2026. **Solo assignment.** Released Wednesday, November 18; due **Thursday, December 3, 2026**. Expected effort: about 5–8 hours, an estimate rather than a measured completion time.

Solve several small mazes using recursion, then rank their results using your own **insertion sort**. Reuse structures, arrays, file I/O, pointers, helper functions, testing, Make, and Git. No graph library, shortest-path algorithm, recursive sorting, or linked-list implementation is required.

## Get your own repository

Use **Use this template → Create a new repository**, under your own GitHub account, with **Private** visibility. Do not fork: a private copy from the template is the intended workflow. Invite **acmattson3** as a collaborator. Clone your repository, implement and test locally, and push your commits. GitHub authentication works as practiced in class; a public clone alone does not authenticate pushes.

Work individually. Make substantive commits as you progress; keep the template import separate from your own implementation. Fill in CONTRIBUTORS.md despite working solo. Each student submits the repository URL, GitHub username, and **full final commit hash** separately in Canvas. The submitted pushed commit, not a later moving branch, is graded. Check that the instructor has access. Template copies do not automatically receive corrections; course announcements will identify any updates.

## Build and run

Use a C compiler, Make, and Git on Linux/macOS, or native Windows GCC/Make (see Windows setup below). No Python is required.

```sh
make
./maze_rank examples/blocked.maze examples/turn.maze examples/short.maze
make test
make sanitize
```

The incomplete starter builds, but `make test` intentionally fails until the required behavior is implemented. Commit sources/tests, not executable files or object files. The supplied behavioral checker is intended as a thorough pre-submission check; it does not assess style, Git authorship, or prove that the required algorithms were used.

## Maze files (parser supplied)

Pass 1–20 file paths as separate command-line arguments. Quote paths containing spaces. Each file is a rectangular grid, 1–20 rows and 1–20 columns, with exactly one `S` and one `E`:

| Character | Meaning |
|---|---|
| `#` | Wall |
| `.` | Open cell |
| `S` | Start |
| `E` | Exit |

Movement is orthogonal, not diagonal. Borders need not be walls. Every row must have the same nonzero width. No dimensions, labels, blank lines, or spaces appear in a maze file. LF and CRLF endings and a missing final newline are accepted. Invalid characters, missing/duplicate endpoints, excessive dimensions, empty or nonrectangular files, and unreadable paths are rejected by supplied `load_maze`. Do not replace that parser unless needed for a documented correction.

The bounded structures in maze.h eliminate dynamic-allocation boilerplate. `Result.name` borrows its argv string; do not free it. Moving an entire Result also moves its maze, path marks, name, original-order number, and counts together.

## Required implementation

### 1. Recursive solver — solver.c (30 points)

Implement `solve_maze` and at least one helper that **calls itself** to explore the grid. An iterative DFS or breadth-first search does not satisfy this requirement. A small loop over the four directions inside the recursive helper is appropriate.

Use this exact DFS order: **up, right, down, left**. At each call:

1. Reject an out-of-bounds, wall, or already-visited cell before dereferencing outside the grid.
2. Mark the accepted cell visited **before** exploring neighbors, preventing cycles.
3. At the exit, report success with zero remaining moves.
4. Otherwise try neighbors in the stated order. Stop at the first success and combine its returned move count with the current step.
5. If all neighbors fail, report failure.

Create fresh visited state for each solve. Do not unmark visited cells while backtracking; the search asks for one path, not enumeration of every path. Mark a `.` cell as lowercase `o` **only when it belongs to the successful returned path**, not merely because it was visited. Preserve `S`, `E`, and all walls. A successful solve returns 1 and writes the number of **moves/edges**, so adjacent `SE` has length 1. An unsuccessful solve returns 0, sets `*moves = -1`, and leaves maze cells unchanged. The input is a fresh valid maze; repeated calls on an already path-marked maze are not required. The helper performs no I/O.

**This finds the first DFS path, not necessarily the shortest path.** A longer path is correct if it is the first one produced by the required neighbor order. Ranking uses that discovered path’s length. The visited array and recursive arguments make the subproblem/state explicit; do not use mutable global variables.

### 2. Insertion sort — ranking.c (15 points)

Implement `sort_results` with insertion sort, not qsort or a library/container sort. Sort complete structures using these keys:

1. Solved mazes before unsolved mazes.
2. Among solved mazes, fewer discovered-path moves first.
3. For equal solved lengths, smaller original `order` first.
4. Among unsolved mazes, smaller original `order` first.

`order` is the zero-based command-line position assigned before sorting and remains unchanged. Duplicate file arguments are allowed and count as separate input entries. Do not sort by filename, maze area, or unsolved `moves=-1`. Empty helper ranges and one-element ranges are valid even though the CLI requires at least one maze. Preserve every record and all its associated fields.

### 3. Report — report.c (10 points)

Implement `write_report`. For each sorted result, print a summary, then its grid rows, then **one blank line**. Positions start at 1. Summary formats:

```text
1 SOLVED moves=2 file=examples/short.maze
2 NO-SOLUTION file=examples/blocked.maze
```

Substitute the actual rank, move count, and exact command-line filename. Print the path-marked maze for solved entries and original maze for unsolved entries. Write to the supplied FILE pointer, not always stdout. Return 1 on success or 0 if output fails; never close the borrowed stream. No extra banners/prompts. Do not change results while printing.

### 4. Integration — main.c (10 points)

Validate the argument count, load and solve each maze into a Result, sort the collection, and write the report. Call your helpers rather than duplicating their logic. Store state locally. Read and validate every file before producing stdout, so a later invalid file produces no partial report.

On invalid argument count or any unreadable/invalid maze: print a meaningful diagnostic to stderr, return 1, and leave stdout empty. Exact diagnostic wording is not graded. An output error also returns 1; after reporting, check fflush(stdout) so buffered write failures are detected. A valid unsolvable maze is an ordinary result, not a program failure. Successful reporting returns 0, even if all mazes are unsolvable. Reject the whole batch on an invalid file; do not silently skip it. No interactive stdin is used.

## Complete example

```sh
./maze_rank examples/blocked.maze examples/turn.maze examples/short.maze
```

```text
1 SOLVED moves=2 file=examples/short.maze
SoE

2 SOLVED moves=4 file=examples/turn.maze
So#
#o#
#oE

3 NO-SOLUTION file=examples/blocked.maze
S#E

```

## Suggested development order

Read the contracts; sketch the DFS state and two base/failure paths. First solve `SE`, then a short corridor and an unsolvable maze. Add visited handling before testing cycles. Implement ranking on hand-constructed Result records independently of the solver. Test reporting to a temporary stream. Finally connect the helpers in main and compare the complete example. Commit at each useful milestone. Do not start by writing a large main with all behavior inside it.

## Your tests and Git work

Add **at least three original C tests** in tests/student_tests.c, each labeled with the bug it targets. Tests must contain meaningful assertions and not merely repeat the supplied cases. Good choices: a dead-end branch, a cycle, an open border, duplicate path lengths, an all-unsolvable batch, or invalid input integration. You may add fixture files and additional helpers in the test file. `make test` runs both supplied and student helper tests; also run the CLI example manually. The same supplied behavioral checks run in Actions. Passing them is useful correctness evidence, not a style grade or proof for every possible input.

Make at least two distinct substantive authored commits: one implementing required C functionality and another implementing/correcting C functionality or adding meaningful tests. Template imports, names-only edits, whitespace-only edits, and empty commits do not qualify. Explain your work and list original tests/representative hashes in CONTRIBUTORS.md. Quality and actual diffs matter, not raw line count or commit count.

## Rubric (100 points)

| Category | Points |
|---|---:|
| Recursive DFS: termination, bounds/visited state, correct path and moves | 30 |
| Insertion sort and complete-record preservation | 15 |
| Report formatting, stream use, error handling | 10 |
| Main integration and invalid-input behavior | 10 |
| Build and module organization | 5 |
| Three original meaningful tests | 5 |
| Substantive Git history and completed contribution record | 5 |
| Style and design | 20 |

Style: meaningful names 4, consistent layout/braces 4, decomposition/no mutable globals 6, accurate helper contracts/state/ownership comments 6. No Preconditions comment is required for main. Correct documented extensions are accepted when required behavior and interfaces remain available. Additional functionality is not required. A failed practice test is not an automatic zero; grading includes independent tests and source review, with partial credit by category. No credit for unchanged starter work. AI assistance must be disclosed under the course’s existing A0–A5 policy.

The workshop attendance bonus announced in class applies to **HW4**, not HW5.

<!-- A4: AI-assisted instructor assignment and scaffolding. -->

## Pre-submission behavioral checker

Run `make test` from the project root. The supplied C checker runs **85 checks**: direct solver cases, ranking/whole-record tests, report stream checks, complete CLI cases, and your own tests as one group. It covers empty/single helper ranges, duplicate/tied results, solved/unsolved batches, cycles, dead ends, open borders, 20-by-20 grids, missing/faulty input, argument limits, line endings, output formatting and output errors where the platform supports `/dev/full`.

Each check prints PASS or FAIL. The checker continues after failures, prints expected/actual CLI output and exit status where relevant, then exits nonzero if any check fails. A crash or eight-second per-case timeout is a failure. A solver defect can cause many downstream report failures; start with the direct solver checks. Infrastructure is supplied platform-specific C; students do not implement process/timeout APIs.

After behavioral checks pass, run `make sanitize` for memory/undefined-behavior checks, review the README/style rubric, inspect your original tests and Git history, then submit the final pushed hash. Do not change supplied checks to make a failure disappear. Passing every provided case is strong evidence about tested behavior, not a mathematical guarantee or the full homework grade.

If you already copied the earlier template, it will not update automatically. The safe update command is:

```sh
git remote add starter https://github.com/CS-F201-2026/hw5-template.git
# If starter already exists, verify its URL with git remote -v instead.
git fetch starter
git restore --source=starter/main -- Makefile tests/check.c tests/cases.h tests/fixtures
make test
```

Commit your work before updating. This replaces supplied testing/build files but preserves your implementation files and `tests/student_tests.c`. If you customized the Makefile or supplied test files, inspect and save those changes before restoring them.

## Native Windows support

**Linux/WSL is not required.** The supplied checker supports native Windows GCC (MinGW-w64/UCRT64) and GNU Make, in addition to Linux/macOS. `sys/wait.h` is no longer a Windows dependency. Windows builds use `.exe` files, Windows process creation and eight-second timeouts, and normalize console line endings. Linux-only `/dev/full` checks are skipped on Windows; the other checks run normally.

If GCC and Make already work, keep using them. From PowerShell or Command Prompt in the project directory:

```text
make clean
make test
.\maze_rank.exe examples\short.maze
```

If your GNU Make command is named `mingw32-make`, substitute that name for `make`. Git Bash can also invoke Make. The native Windows Makefile uses cmd.exe for its recipes and cleanup. Microsoft's MSVC compiler is not the supported compiler for this Makefile.

For a fresh toolchain, MSYS2 UCRT64 is a supported option (a Windows toolchain, not a Linux installation). In its UCRT64 terminal install:

```sh
pacman -S --needed mingw-w64-ucrt-x86_64-gcc make git
```

Then use `make test` in that terminal. Sanitizers are optional on Windows: `make sanitize` explains this instead of trying unsupported flags. Use the Linux memory-check job in GitHub Actions for sanitizer feedback; the workflow now also has a native Windows test job.

If you already copied the template, commit your work, fetch `starter/main` as described above, then update only the supplied files:

```sh
git restore --source=starter/main -- Makefile tests/check.c tests/process.h tests/cases.h tests/fixtures .github/workflows/check.yml .gitignore
```

This preserves `solver.c`, `ranking.c`, `report.c`, `main.c`, and `tests/student_tests.c`. Save any custom changes to supplied files before restoring them. Do not copy missing system headers into your project.
